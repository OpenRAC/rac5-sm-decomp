"""Measure the European code map from complete-program receipts and pinned inputs."""
import bisect
import json
import struct
from collections import defaultdict
from pathlib import Path

import boot_symbols
import carry
import data_in_c
import level_accepted_shapes as shapes
import level_c_gate as gate
import level_function_inventory as inventory
import linker_residue
import pal_boot_gate
from boot_witness_boundaries import registered_extents
from elf import inspect_elf
from level_source_layout import COPIES
from carry import BOOT
from zero_padding import trailing_zero_padding

INPUTS = ("levels/bodies.tsv", "levels/addresses.tsv", "levels/placements.tsv",
          "boot/bodies.tsv", "boot/addresses.tsv", "boot_layout.json", "modules.tsv")


def pins():
    result = {key: gate.digest(carry.CONFIG / key) for key in INPUTS}
    for key in ("bindings.tsv", "absolute_symbols.tsv"):
        if (carry.LEVELS / key).exists():
            result["levels/" + key] = gate.digest(carry.LEVELS / key)
    for key in ("levels/bodies.tsv", "levels/body_sources.tsv", "boot/compiler_trial.json",
                "handwritten_asm.tsv", "fakematch.tsv"):
        result["us/" + key] = gate.digest(carry.ROOT / "config" / key)
    result["src/pal"] = tree_digest({path.relative_to(carry.ROOT).as_posix(): gate.normalized_digest(path)
                                     for path in (carry.ROOT / "src/pal").rglob("*")
                                     if path.suffix in (".c", ".cc")})
    return result


def tree_digest(files):
    """One digest for many files. The names are sorted as text, as paths compare differently on Windows."""
    return gate.sha("".join(f"{name} {files[name]}\n" for name in sorted(files)).encode())


def sources():
    levels = defaultdict(dict)
    for row in carry.rows(carry.LEVELS / "bodies.tsv"):
        levels[row["module"]][int(row["offset"], 0)] = int(row["size"]), row["source"]
    boot = {}
    for row in carry.rows(pal_boot_gate.CONFIG / "bodies.tsv"):
        path = pal_boot_gate.variant(row)
        if path is not None and not path.is_file():
            continue
        source = path.relative_to(carry.ROOT).as_posix() if path else row["source"]
        boot[int(row["pal_address"], 16)] = int(row["pal_size"]), source
    return levels, boot


def verify(programs, levels, boot):
    receipt = json.loads((programs / "programs.json").read_text(encoding="utf-8"))
    expected = carry.modules("pal")
    expected[BOOT.name] = json.loads((carry.CONFIG / "boot_layout.json").read_text())["sha256"]
    if receipt["status"] != "exact" or receipt["inputs"] != pins():
        raise ValueError("fresh complete European program gates required")
    for name, digest in expected.items():
        record = receipt["programs"][name]
        owners = boot if name == BOOT.name else levels[name]
        if (record["placements"] != len(owners) or record["sha256"] != digest
                or gate.digest(programs / name) != digest):
            raise ValueError(f"{name}: incomplete gate coverage")


def gaps(start, end, owners, entries, residue):
    """Partition once, preserving complete compiled extents and branch delay slots."""
    intervals = [(a, a + size, source) for a, (size, source) in owners.items()]
    intervals.extend((r.start, r.end, None) for r in residue)
    cursor = start
    starts = sorted(entries)
    index = 0
    for left, right, source in sorted(intervals) + [(end, end, None)]:
        if left < cursor or right > end:
            raise ValueError(f"overlap or invalid extent at {left:#x}")
        while index < len(starts) and starts[index] < left:
            point = starts[index]
            index += 1
            if point > cursor:
                yield cursor, point, "", cursor in entries
                cursor = point
        if cursor < left:
            yield cursor, left, "", cursor in entries
        if source:
            yield left, right, source, True
        cursor = right


def level_map(groups, marked, assembly):
    order, pieces, extras, hashes = [], [], {}, {}
    original_assembly = set()
    for name, checksum in sorted(carry.modules("pal").items()):
        data = carry.read_module("pal", name, checksum)
        end = carry.code_end_from_relocations(data)
        hashes[name] = gate.sha(data[carry.CODE_START:end])
        if name in COPIES:
            if hashes[name] != hashes[COPIES[name]]:
                raise ValueError("PAL code copy needs a separate report directory")
            continue
        order.append(name)
        owners = groups[name]
        relocations, pointers = inventory.relocations(data, end)
        sites = sorted(relocations)
        calls, _, _ = inventory.control_flow(data, end)
        exports = {v for v in gate.module_symbols(data)[1].values() if carry.CODE_START <= v < end}
        entries = calls | pointers | exports
        residue = linker_residue.measure(linker_residue.level_code(
            data, carry.CODE_START, end, exports | owners.keys()))
        padding = 0
        for at, right, source, function in gaps(carry.CODE_START, end, owners, entries, residue):
            if not source:
                pad = trailing_zero_padding(data, at, right)
                padding += pad
                right -= pad
            if right <= at:
                continue
            body = data[at:right]
            masked = inventory.masked_body(body, at, relocations, sites)[0]
            pieces.append((name, at, right - at, masked, function, source))
            if not source and gate.sha(body) in assembly:
                original_assembly.add(f"{Path(name).stem}_{at:06X}")
        extras[name] = padding, 0, sum(r.end - r.start for r in residue)
    table = shapes.shape_unit_rows(pieces, extras, order, marked=marked)
    return table, sorted(r["name"] for r in table if r["name"] in original_assembly
                         and not r["matched_copies"] and r["copies"] == 1)


def only_addresses_differ(usa, pal):
    """Same instructions and registers. A jump target or half of a `lui` pair may have moved."""
    pairs = set()
    for a, b in zip(struct.iter_unpack("<I", usa), struct.iter_unpack("<I", pal)):
        op, base, to = a[0] >> 26, a[0] >> 21 & 31, a[0] >> 16 & 31
        if a != b:
            jump = op in (2, 3) and b[0] >> 26 == op
            half = a[0] >> 16 == b[0] >> 16 and (op == 0x0F or (op >= 0x20 or op == 9) and base in pairs)
            if not (jump or half):
                return False
        if op == 0x0F:
            pairs.add(to)
    return True


def boot_assembly(image, base, addresses):
    """European places of the USA boot code listed as original assembly."""
    us = carry.ROOT / "baserom/SCUS_976.15"
    section, = [s for s in inspect_elf(us)["sections"] if s["name"] == ".text"]
    code = us.read_bytes()[section["file_offset"]:][:section["size"]]
    start = int(section["virtual_address"], 16)
    known = sorted(a for a in addresses if start <= a < start + len(code))
    result = {}
    for row in carry.rows(carry.ROOT / "config/handwritten_asm.tsv"):
        if row["scope"] != "boot":
            continue
        at, size = int(row["start"], 16), int(row["bytes"])
        body = code[at - start:at - start + size]
        if gate.sha(body) != row["sha256"]:
            raise ValueError(f"{row['name']}: wrong USA boot code")
        index = bisect.bisect(known, at)
        for near in known[max(0, index - 1):index + 1]:
            place = at + addresses[near] - near
            if only_addresses_differ(body, image[place - base:place - base + size]):
                result[place] = size, row["name"]
                break
    return result


def boot_map(owners, marked, assembly):
    report, symbols = boot_symbols.read_boot(BOOT)
    image = BOOT.read_bytes()
    section, = [s for s in report["sections"] if s["name"] == ".text"]
    base = int(section["virtual_address"], 16)
    offset, size = section["file_offset"], section["size"]
    code = image[offset:offset + size]
    entries = {s.address for s in symbols if s.section == ".text" and s.kind in (2, 3)}
    addresses = {int(r["usa_address"], 16): int(r["pal_address"], 16)
                 for r in carry.rows(pal_boot_gate.CONFIG / "addresses.tsv")}
    # A word of a VU1 program is an instruction and never points at code.
    programs = [(addresses[a], addresses[b]) for a, b in linker_residue.microcode()]
    data = []
    for s in report["sections"]:
        if s["name"] in (".data", ".sndata", ".rodata", ".gcc_except_table"):
            first = int(s["virtual_address"], 16)
            words = struct.unpack_from(f"<{s['size'] // 4}I", image, s["file_offset"])
            data.extend(w for i, w in enumerate(words)
                        if not any(a <= first + 4 * i < b for a, b in programs))
    original = boot_assembly(code, base, addresses)
    frames = addresses[pal_boot_gate.symbols()["module_frame_table"]]
    extents = registered_extents(lambda a, n: image[a - base + offset:a - base + offset + n], frames)
    context = linker_residue.boot_code(struct.unpack(f"<{size // 4}I", code), base, data,
                                       entries | owners.keys(), [(a, a + n) for a, n in extents.items()])
    result = []
    for a, b, source, function in gaps(base, base + size, original | owners, entries,
                                        linker_residue.measure(context)):
        if a in original:
            result.append([f"boot/{a:08X}", b - a, int(a in entries), "", False, True])
            continue
        if not source:
            b -= trailing_zero_padding(code, a - base, b - base)
        if b > a:
            result.append([f"boot/{a:08X}", b - a, int(function), source, source in marked,
                           not source and gate.sha(code[a - base:b - base]) in assembly])
    return result


def status(directory, programs, write):
    path = directory / "status.json"
    table = directory / "shape_units.tsv"
    if write:
        levels, boot = sources()
        verify(programs, levels, boot)
        marks = list(carry.rows(carry.ROOT / "config/fakematch.tsv"))
        used = {source for group in [boot, *levels.values()] for _, source in group.values()}
        sites = [r["file"] for r in marks if r["file"] in used]
        assembly = {r["sha256"] for r in carry.rows(carry.ROOT / "config/handwritten_asm.tsv")}
        units, finished = level_map(levels, set(sites), assembly)
        rows = boot_map(boot, set(sites), assembly)
        directory.mkdir(parents=True, exist_ok=True)
        text = shapes.units_text(units).replace("tools/level_accepted_shapes.py --write",
                                                "tools/progress_status.py --version pal --write", 1)
        table.write_text(text, encoding="utf-8", newline="\n")
        snapshot = {"inputs": pins(), "units_sha256": gate.digest(table), "boot": rows,
                    "assembly": finished, "fakematch_sites": len(sites),
                    "fakematch_sources": len(set(sites)), "levels": shapes.map_totals(units)}
        path.write_text(json.dumps(snapshot, indent=2) + "\n", encoding="utf-8", newline="\n")
    result = json.loads(path.read_text(encoding="utf-8"))
    if (result["inputs"] != pins() or result["units_sha256"] != gate.digest(table)
            or shapes.map_totals(shapes.read_units(table)) != result["levels"]):
        raise ValueError("stale PAL progress")
    # The public data measurement can change independently of the private code receipts.
    result["data"] = data_in_c.by_program("pal")
    return result
