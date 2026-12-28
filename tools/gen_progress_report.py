#!/usr/bin/env python3
"""
Progress report for ByteMatch (bytematch.dev), in objdiff's report format (version 2).

ByteMatch reads each `report.json` from the `progress` branch, which Crow CI's publish
workflow writes (.crow/; `reports.json` there names each version's report). Its map
draws one tile per unit, grouped in folders by the unit names, sized by code
bytes and coloured by how much of the unit is matched.

The code units follow the source tree, one per candidate function:
  - boot/<symbol>: the candidate boot code intervals without their zero
    alignment padding (config/boot/zero_padding.tsv) and linker residue
    (config/boot/linker_residue.tsv). An accepted C function
    counts its body bytes. Accepted functions inside a labeled interval get
    their own tiles. Remaining bytes after each accepted body use
    boot/<symbol>.unlabeled_tail.
  - levels/<module directory>/<MODULE_OFFSET> and levels/shared/<MODULE_OFFSET>:
    the rows of config/levels/shape_units.tsv (tools/level_accepted_shapes.py),
    one per relocation-masked shape of candidate code (candidate functions and
    fragments of the function before them) at its largest multiplicity in one
    module, in the directory where src/levels keeps such a source: shared/ for a
    shape found in several modules. Each module's few unbounded bytes are one
    more unit; zero alignment padding and linker residue (the last words of
    functions that the linker removed) are not code and are left out.
The initialised data of progress/data.tsv is in the totals and the categories, and has no unit of its own.
The headline measures are the sums of the units, so the map, the categories and
the totals agree: the boot .text without its zero alignment padding and linker
residue plus the code of the 20 retained level modules
(FRONTEND.REL included; LEVEL_21.REL repeats LEVEL_15.REL), every masked shape
counted once at its largest per-module multiplicity. A piece counts as matched
when accepted C reproduces all of its bytes at its own placement. These are
candidate functions, not a reviewed function catalogue.

Original assembly (config/handwritten_asm.tsv) counts as finished too, as in
OpenRAC/rac1-decomp, rac2-decomp and rac3-decomp. It is not C: its units name that
table as their source and form the category "original_assembly", and the exact C
alone is the headline less that category. This tool prints both.

Accepted C with a FAKEMATCH mark (config/fakematch.tsv) matches retail but is probably
not what the authors wrote. It counts as exact C, as in those projects. Its units also
form the category "fakematch", and every line of this tool with a percentage of C names
their number and bytes.

Usage:
  python3 tools/gen_progress_report.py            # write progress/report.json and progress/pal/report.json
  python3 tools/gen_progress_report.py --check    # CI: fail if the committed reports are out of date

The report holds names, addresses, sizes and percentages -- no retail bytes.
"""

from __future__ import annotations

import argparse
from bisect import bisect_left
import csv
import hashlib
import json
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import boot_trial_gate  # noqa: E402
import data_in_c  # noqa: E402
import versions  # noqa: E402
from boot_c_campaign import accepted_replacements, source_path  # noqa: E402
from boot_zero_padding import interior_alignment  # noqa: E402
from boot_zero_padding import read as boot_zero_padding  # noqa: E402
from fakematch import marked_sources, read_usa_table as read_fakematch  # noqa: E402
from handwritten_asm import TABLE as ASSEMBLY_TABLE  # noqa: E402
from handwritten_asm import finished_units  # noqa: E402
from level_accepted_shapes import UNCOUNTED, read_callback_labels, read_units  # noqa: E402
from level_function_names import folder  # noqa: E402
from level_names import LEVEL_NAMES  # noqa: E402
from level_source_layout import (COPIES, MODULE_DIRS, SHARED,  # noqa: E402
                                 defined_function, definition_start)
from linker_residue import Residue, boot_residue, boot_residue_bytes, overlap  # noqa: E402

STATUS = ROOT / "progress/status.json"
SHAPE = ROOT / "config/levels/shape_scenario_summary.json"
BODY_PLACEMENTS = ROOT / "config/levels/bodies.tsv"
BODY_SOURCES = ROOT / "config/levels/body_sources.tsv"
BOOT_INTERVALS = ROOT / "config/boot/code_intervals.tsv"
ACCEPTED_SHAPES = ROOT / "config/levels/accepted_shape_summary.json"
SHAPE_UNITS = ROOT / "config/levels/shape_units.tsv"
REPORTS = {"us": ROOT / "progress/report.json", "pal": ROOT / "progress/pal/report.json"}

BOOT_CODE = {"us": 498900, "pal": 499156}
BOOT_REMAINDER = "_unlabeled_code"
BOOT_TAIL = ".unlabeled_tail"
ASSEMBLY = "original_assembly"      # category of the finished code that is not C
FAKEMATCH = "fakematch"             # category of the C that has a FAKEMATCH mark, a part of the C
TABLE_PATH = ASSEMBLY_TABLE.relative_to(ROOT).as_posix()
# Fields that stay zero in every unit (no unit is linked from source yet).
UNIT_ZERO_FIELDS = ("complete_code", "complete_code_percent", "total_units", "complete_units")


def read_tsv(path: Path) -> list[dict[str, str]]:
    if not path.is_file():
        return []
    with path.open(encoding="utf-8", newline="") as f:
        return list(csv.DictReader((line for line in f if not line.startswith("#")), delimiter="\t"))


def accepted_us_level_bodies(status: dict) -> tuple[dict[str, int], int, int]:
    """Measure placed bytes per module and distinct C bytes from the accepted tables."""
    placements = read_tsv(BODY_PLACEMENTS)
    source_rows = read_tsv(BODY_SOURCES)
    sources = {row["source"] for row in source_rows}
    if len(sources) != len(source_rows):
        raise ValueError("duplicate accepted level body source")

    by_module: dict[str, int] = {}
    by_source: dict[str, int] = {}
    for row in placements:
        module, source, size = row["module"], row["source"], int(row["size"])
        if module not in LEVEL_NAMES or source not in sources or size <= 0 or size % 4:
            raise ValueError("invalid accepted level body placement")
        if source in by_source and by_source[source] != size:
            raise ValueError(f"inconsistent accepted body size: {source}")
        by_source[source] = size
        by_module[module] = by_module.get(module, 0) + size

    level = status["levels"]
    if (set(by_source) != sources
            or len(placements) != level["accepted_level_body_placements"]
            or len(by_source) != level["accepted_level_body_unique_sources"]
            or sum(by_source.values()) != level["accepted_level_body_unique_source_bytes"]
            or sum(by_module.values()) != level["accepted_level_body_placement_bytes"]):
        raise ValueError("accepted level body tables disagree with the scoped snapshot")
    return by_module, sum(by_source.values()), len(by_source)


def make_measures(total: int, matched: int, functions: int = 0,
                  matched_functions: int = 0, units: int = 0) -> dict[str, object]:
    """uint64 fields are strings, as in protobuf JSON."""
    if not (0 <= matched <= total and 0 <= matched_functions <= functions):
        raise ValueError("matched code or functions exceed their totals")
    percent = 100.0 * matched / total if total else 0.0
    return {
        "fuzzy_match_percent": percent,
        "total_code": str(total),
        "matched_code": str(matched),
        "matched_code_percent": percent,
        "total_functions": functions,
        "matched_functions": matched_functions,
        "matched_functions_percent": (100.0 * matched_functions / functions
                                      if functions else 0.0),
        "complete_code": "0",
        "complete_code_percent": 0.0,
        "total_units": units,
        "complete_units": 0,
    }


def unit(name: str, total: int, matched: int, functions: int, matched_functions: int,
         categories: list[str], source: str = "",
         function: dict[str, object] | None = None) -> dict[str, object]:
    measures = make_measures(total, matched, functions, matched_functions)
    for field in UNIT_ZERO_FIELDS:
        del measures[field]
    item: dict[str, object] = {"name": name, "measures": measures}
    if function is not None:
        item["functions"] = [function]
    metadata: dict[str, object] = {"progress_categories": categories}
    if source:
        metadata["source_path"] = source
    item["metadata"] = metadata
    return item


def assembly_units(units: list[dict[str, object]], names: set[str]) -> list[dict[str, object]]:
    """UNITS with those in NAMES finished as original assembly: whole units without accepted C."""
    out, left = [], set(names)
    for item in units:
        if item["name"] in left:
            left.remove(item["name"])
            total, functions = int(item["measures"]["total_code"]), item["measures"]["total_functions"]
            if int(item["measures"]["matched_code"]):
                raise ValueError(f"accepted C lies in the original assembly {item['name']}")
            function = {"name": str(item["name"]).rsplit("/", 1)[1], "size": str(total),
                        "fuzzy_match_percent": 100.0}
            item = unit(item["name"], total, total, functions, functions,
                        [*item["metadata"]["progress_categories"], ASSEMBLY], TABLE_PATH,
                        function if functions else None)
        out.append(item)
    if left:
        raise ValueError(f"original assembly without a report unit: {sorted(left)}")
    return out


def boot_interval_spans(label: str, start: int, end: int, bodies: list[tuple[int, str, dict]],
                        residue: tuple[Residue, ...] = ()
                        ) -> list[tuple[str, int, int, int, dict | None]]:
    """Partition one labeled interval around independently accepted bodies.

    Each span is (unit name, address, code bytes, candidate functions, accepted match or None).
    The linker residue in the gaps is not code: it earns no span, and a gap that begins with it
    starts at the code behind it.
    """
    spans: list[tuple[str, int, int, int, dict | None]] = []

    def gap(name: str, left: int, right: int, functions: int) -> None:
        size = right - left - overlap(residue, left, right)
        for item in residue:
            if item.start <= left < item.end:
                left = item.end
        if size:
            spans.append((name, left, size, functions, None))

    gap_name, gap_functions = f"boot/{label}", 1
    for address, owner, match in bodies:
        size = int(match["body_bytes"])
        next_address = address + size + int(match.get("interior_alignment", 0))
        if not start <= address < address + size <= next_address <= end:
            raise ValueError(f"accepted boot C overlaps or exceeds its code interval: {owner}")
        gap(gap_name, start, address, gap_functions)
        symbol = match["symbol"]
        spans.append((f"boot/{symbol}", address, size, 1, match))
        start = next_address
        gap_name, gap_functions = f"boot/{symbol}{BOOT_TAIL}", 0
    gap(gap_name, start, end, gap_functions)
    return spans


def boot_span_unit(span: tuple[str, int, int, int, dict | None]) -> dict[str, object]:
    name, _address, size, functions, match = span
    if match is None:
        return unit(name, size, 0, functions, 0, ["boot"])
    mark = [FAKEMATCH] if match["source_path"] in marked_sources() else []
    return unit(name, size, size, functions, functions, ["boot", *mark], match["source_path"],
                {"name": match["symbol"], "size": str(size), "fuzzy_match_percent": 100.0})


def boot_interval_units(label: str, start: int, end: int, bodies: list[tuple[int, str, dict]],
                        residue: tuple[Residue, ...] = ()) -> list[dict[str, object]]:
    return [boot_span_unit(span)
            for span in boot_interval_spans(label, start, end, bodies, residue)]


def boot_spans() -> list[tuple[str, int, int, int, dict | None]]:
    """Every unit of the USA boot code intervals with its address."""
    matches = {
        match["owner"]: {**match, "source_path": source_path(match["owner"]).relative_to(ROOT).as_posix()}
        for match in boot_trial_gate.accepted_matches()
    }
    owners = {owner.start: owner for owner in accepted_replacements()}
    starts = sorted(owners)
    padding = boot_zero_padding()
    interior = interior_alignment(padding)
    residue = tuple(boot_residue())
    spans, first = [], 0
    for row in read_tsv(BOOT_INTERVALS):
        start = int(row["start"], 16)
        end = start + int(row["max_bytes"]) - padding.get(start, 0)
        stop = bisect_left(starts, end, first)
        bodies = [(address, owners[address].name, {**matches[owners[address].name],
                                                   "interior_alignment": interior.get(address, 0)})
                  for address in starts[first:stop]]
        spans.extend(boot_interval_spans(row["symbols"].split("|")[-1].strip(), start, end, bodies,
                                         residue))
        first = stop
    if first != len(owners) or first != len(matches):
        raise ValueError("accepted boot C does not fill the catalogued boot intervals")
    return spans


def boot_units(v: versions.Version) -> list[dict[str, object]]:
    total = BOOT_CODE[v.key]
    if v.key != "us":
        # Preserve the published baseline until a PAL snapshot has passed review.
        return [unit("boot/executable", total, 0, 0, 0, ["boot"])]
    # Zero alignment words are not code: they leave the boot total and each
    # interval (config/boot/zero_padding.tsv). So does the residue of the functions
    # that the linker removed (config/boot/linker_residue.tsv).
    padding = boot_zero_padding()
    total -= (sum(padding.values()) + sum(interior_alignment(padding).values())
              + boot_residue_bytes())
    spans = boot_spans()
    used = sum(size for _name, _address, size, _functions, _match in spans)
    if used > total:
        raise ValueError("accepted boot C does not fill the catalogued boot intervals")
    units = assembly_units([boot_span_unit(span) for span in spans], finished_units()[0])
    if total > used:
        units.append(unit(f"boot/{BOOT_REMAINDER}", total - used, 0, 0, 0, ["boot"]))
    return units


def module_categories() -> dict[str, tuple[str, str]]:
    """Directory -> (category id, category name) for each retained module."""
    out = {}
    for module, directory in MODULE_DIRS.items():
        slug, title = LEVEL_NAMES[module]
        modules = [module] + sorted(copy for copy, owner in COPIES.items() if owner == module)
        name = title if module in title else f"{title} ({', '.join(modules)})"
        out[directory] = (slug, name)
    return out


def level_unit_names(table: list[dict[str, object]],
                     callback_labels: dict[str, str] | None = None) -> list[str]:
    """Report name of each map row that counts as code.

    levels/<home>/<original file without extension>/<label>: the folder appears
    when the row's placements cite one original source file, and the label is
    the boot twin symbol when there is one, a proved callback role followed by
    its module and offset, or just the module and offset.
    A label used twice in one folder keeps the row name as a suffix.
    """
    paths = []
    for row in table:
        if row["kind"] in UNCOUNTED:
            continue
        group = folder(row["file"]) if row["file"] else ""
        base = f"levels/{row['home']}/" + (f"{group}/" if group else "")
        name = row["name"]
        role = callback_labels.get(name) if callback_labels is not None else None
        label = row["symbol"] or (f"{role}.{name}" if role else name)
        paths.append((base, label, name))
    counts = Counter(base + label for base, label, _name in paths)
    names = [base + (label if counts[base + label] == 1 else f"{label}.{name}")
             for base, label, name in paths]
    folders = {name.rsplit("/", depth)[0] for name in names
               for depth in range(1, name.count("/"))}
    if len(set(names)) != len(names) or folders & set(names):
        raise ValueError("level unit names are not unique leaves")
    return names


def level_units(v: versions.Version) -> list[dict[str, object]]:
    summary = json.loads(ACCEPTED_SHAPES.read_text(encoding="utf-8"))
    if (hashlib.sha256(SHAPE_UNITS.read_bytes()).hexdigest() != summary["shape_units_sha256"]
            or hashlib.sha256(BODY_PLACEMENTS.read_bytes()).hexdigest()
            != summary["bodies_table_sha256"]):
        raise ValueError("config/levels/shape_units.tsv is stale; run "
                         "tools/level_accepted_shapes.py --write with the pinned disc")
    categories = module_categories()
    table = read_units(SHAPE_UNITS)
    if v.key != "us":
        # An unpublished PAL snapshot cannot claim USA progress.
        sizes: dict[str, int] = defaultdict(int)
        for row in table:
            if row["kind"] not in UNCOUNTED:
                sizes[row["home"]] += row["size"] * row["copies"]
        return [unit(f"levels/{home}", total, 0, 0, 0, ["levels"])
                for home, total in sizes.items()]
    units = []
    assembly: set[str] = set()
    shapes = finished_units()[1]
    names: dict[str, str] = {}
    unit_names = iter(level_unit_names(table, read_callback_labels(table)))
    for row in table:
        if row["kind"] in UNCOUNTED:
            continue
        home = row["home"]
        category = SHARED if home == SHARED else categories[home][0]
        function = None
        if row["source"] and row["kind"] == "function":
            if row["source"] not in names:
                names[row["source"]] = defined_function(row["source"])
            function = {"name": names[row["source"]], "size": str(row["size"]),
                        "fuzzy_match_percent": 100.0}
        mark = [FAKEMATCH] if row["fakematch_copies"] else []
        units.append(unit(next(unit_names), row["size"] * row["copies"],
                          row["size"] * row["matched_copies"], row["functions"],
                          row["matched_functions"], [category, "levels", *mark],
                          row["source"], function))
        if row["name"] in shapes:
            assembly.add(units[-1]["name"])
    return assembly_units(units, assembly)


def category(category_id: str, name: str, units: list[dict[str, object]]) -> dict[str, object]:
    return {"id": category_id, "name": name, "measures": totals(units)}


def totals(units: list[dict[str, object]]) -> dict[str, object]:
    def total(field: str) -> int:
        return sum(int(item["measures"].get(field, 0)) for item in units)
    result = make_measures(total("total_code"), total("matched_code"), total("total_functions"),
                           total("matched_functions"), len(code_units(units)))
    if size := total("total_data"):
        result.update(data_in_c.measures(size, total("matched_data")))
    return result


def data_units(programs, per_level=False):
    """One entry per retained program, with each placement of shared data; for the sums only (code_units)."""
    result = []
    for program, figures in sorted(programs.items()):
        categories = ["levels"] if program in MODULE_DIRS else ["boot"]
        if per_level and program in MODULE_DIRS:
            categories.insert(0, LEVEL_NAMES[program][0])
        item = unit("data/" + program, 0, 0, 0, 0, categories)
        item["measures"].update(figures)
        result.append(item)
    return result


def add_data(boot, levels, programs, per_level=False):
    for item in data_units(programs, per_level):
        target = boot if "boot" in item["metadata"]["progress_categories"] else levels
        target.append(item)


def code_units(units):
    """The units of the report: data has no function to show, so its bytes are in the sums alone, as in the
    sibling projects' reports."""
    return [item for item in units if not item["name"].startswith("data/")]


def european_report(directory: Path) -> dict[str, object]:
    from pal_progress import status
    snapshot = status(directory, None, False)
    boot = []
    original = set()
    for name, size, functions, source, marked, assembly in snapshot["boot"]:
        boot.append(unit(name, size, size if source else 0, functions, functions if source else 0,
                         ["boot", *([FAKEMATCH] if marked else [])], source))
        if assembly:
            original.add(name)
    boot = assembly_units(boot, original)
    levels = []
    original = set()
    table = read_units(directory / "shape_units.tsv")
    names = iter(level_unit_names(table))
    for row in table:
        if row["kind"] in UNCOUNTED:
            continue
        name = next(names)
        if row["name"] in snapshot["assembly"]:
            original.add(name)
        mark = [FAKEMATCH] if row["fakematch_copies"] else []
        levels.append(unit(name, row["size"] * row["copies"], row["size"] * row["matched_copies"],
                           row["functions"], row["matched_functions"], ["levels", *mark], row["source"]))
    levels = assembly_units(levels, original)
    add_data(boot, levels, snapshot["data"])
    units = boot + levels
    categories = [category("boot", "Boot executable (SCES_550.19)", boot),
                  category("levels", "Level modules (each candidate shape counted once)", levels),
                  category(ASSEMBLY, "Original assembly (finished, not C)",
                           [u for u in units if ASSEMBLY in u["metadata"]["progress_categories"]]),
                  category(FAKEMATCH, f"Exact C with a FAKEMATCH mark ({snapshot['fakematch_sites']} sites)",
                           [u for u in units if FAKEMATCH in u["metadata"]["progress_categories"]])]
    return {"version": 2, "measures": totals(units), "units": code_units(units), "categories": categories}


def generate_report(v: versions.Version) -> dict[str, object]:
    directory = ROOT / "config/versions/pal"
    if v.key == "pal" and (directory / "status.json").exists():
        return european_report(directory)
    if v.key == "us":
        accepted_us_level_bodies(json.loads(STATUS.read_text(encoding="utf-8")))
    boot = boot_units(v)
    levels = level_units(v)
    add_data(boot, levels, data_in_c.by_program(v.key), v.key == "us")
    categories = [category("boot", f"Boot executable ({v.exe})", boot),
                  category("levels", "Level modules (each candidate shape counted once)",
                           levels)]
    if v.key == "us":
        for directory, (category_id, name) in module_categories().items():
            members = [item for item in levels if item["metadata"]["progress_categories"][0]
                       == category_id]
            categories.append(category(category_id, name, members))
        categories.append(category(SHARED, "Level code shared by several modules",
                                   [item for item in levels
                                    if item["metadata"]["progress_categories"][0] == SHARED]))
        categories.append(category(FAKEMATCH, "Exact C with a FAKEMATCH mark "
                                   f"({len(read_fakematch()):,} sites; part of the C)",
                                   [item for item in boot + levels
                                    if FAKEMATCH in item["metadata"]["progress_categories"]]))
        categories.append(category(ASSEMBLY, "Original assembly (finished, not C)",
                                   [item for item in boot + levels
                                    if ASSEMBLY in item["metadata"]["progress_categories"]]))
    return {
        "version": 2,
        "measures": totals(boot + levels),
        "units": code_units(boot + levels),
        "categories": categories,
    }


def split(report: dict[str, object]) -> dict[str, int]:
    """Finished code of a report, the accepted C and the original assembly in it.

    The C with a FAKEMATCH mark is a part of the accepted C.
    """
    whole = report["measures"]
    none = make_measures(0, 0)
    part = next((item["measures"] for item in report["categories"] if item["id"] == ASSEMBLY), none)
    mark = next((item["measures"] for item in report["categories"] if item["id"] == FAKEMATCH), none)
    out = {"total_bytes": int(whole["total_code"]), "total_functions": whole["total_functions"],
           "finished_bytes": int(whole["matched_code"]),
           "finished_functions": whole["matched_functions"],
           "assembly_bytes": int(part["matched_code"]),
           "assembly_functions": part["matched_functions"],
           "fakematch_bytes": int(mark["matched_code"]),
           "fakematch_functions": mark["matched_functions"]}
    out["c_bytes"] = out["finished_bytes"] - out["assembly_bytes"]
    out["c_functions"] = out["finished_functions"] - out["assembly_functions"]
    return out


def split_line(report: dict[str, object], sites: int | None = None) -> str:
    """The exact C alone next to the finished code, for every place that prints a percentage.

    It names the functions of the C that have a FAKEMATCH mark, and the number of the marks.
    """
    part = split(report)
    if sites is None:
        sites = len(read_fakematch())

    def share(kind: str) -> str:
        return (f"{100 * part[kind + '_bytes'] / part['total_bytes']:.2f}% "
                f"({part[kind + '_bytes']:,} bytes, {part[kind + '_functions']:,} functions)")
    return (f"finished code {share('finished')} = exact C alone {share('c')}, of these "
            f"{part['fakematch_functions']:,} functions with a FAKEMATCH mark "
            f"({part['fakematch_bytes']:,} bytes, {sites:,} sites), "
            f"+ original assembly, not C {share('assembly')}")


def dumps(report: dict[str, object]) -> str:
    """JSON with one unit and one category per line, so diffs stay readable."""
    def line(item: object) -> str:
        return json.dumps(item, separators=(",", ":"))
    return "\n".join([
        "{",
        f' "version": {report["version"]},',
        f' "measures": {line(report["measures"])},',
        ' "units": [',
        ",\n".join("  " + line(item) for item in report["units"]),
        " ],",
        ' "categories": [',
        ",\n".join("  " + line(item) for item in report["categories"]),
        " ]",
        "}",
    ]) + "\n"


def write_reports() -> None:
    for key, path in REPORTS.items():
        v = versions.get(key)
        report = generate_report(v)
        text = dumps(report)
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8", newline="\n")
        # Also write to build/bytematch/ for CI and objdiff compatibility.
        build = ROOT / f"build/bytematch/{v.id}"
        build.mkdir(parents=True, exist_ok=True)
        (build / "report.json").write_text(text, encoding="utf-8", newline="\n")
        m = report["measures"]
        print(f"wrote {path.relative_to(ROOT).as_posix()} ({v.id}): "
              f"{m['matched_code_percent']:.2f}% code ({m['matched_code']}/{m['total_code']} "
              f"bytes), {m['matched_functions']}/{m['total_functions']} functions, "
              f"{m['total_units']} units")
        if key == "us":
            print(f"  {split_line(report)}")
        elif (ROOT / "config/versions/pal/status.json").is_file():
            snapshot = json.loads((ROOT / "config/versions/pal/status.json").read_text(encoding="utf-8"))
            print(f"  {split_line(report, snapshot['fakematch_sites'])}")
    (ROOT / "progress/functional.json").write_text("[]\n", encoding="utf-8", newline="\n")


def check_reports() -> bool:
    for key, path in REPORTS.items():
        if not path.is_file():
            print("progress reports are missing; run 'python3 tools/gen_progress_report.py'",
                  file=sys.stderr)
            return False
        report = generate_report(versions.get(key))
        if key == "us":
            print(split_line(report))
        if dumps(report) != path.read_text(encoding="utf-8"):
            print(f"{path.relative_to(ROOT).as_posix()} is out of date; "
                  "re-run 'python3 tools/gen_progress_report.py'", file=sys.stderr)
            return False
    print("progress reports are current with source and placement tables")
    return True


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--check", action="store_true",
                        help="verify that committed reports are current")
    parser.add_argument("--version", choices=("us", "pal"))
    parser.add_argument("--pal-dir", type=Path, default=ROOT / "config/versions/pal")
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    if args.version:
        report = (european_report(args.pal_dir) if args.version == "pal"
                  else generate_report(versions.get("us")))
        path = args.output or REPORTS[args.version]
        content = dumps(report)
        if args.check:
            if path.read_text(encoding="utf-8") != content:
                raise ValueError(f"stale report {path}")
        else:
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(content, encoding="utf-8", newline="\n")
        print(json.dumps(split(report), indent=2))
        return
    if args.check:
        sys.exit(0 if check_reports() else 1)
    write_reports()


if __name__ == "__main__":
    main()
