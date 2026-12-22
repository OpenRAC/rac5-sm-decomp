"""List unmatched USA level bodies whose local callees are all accepted C.

usage: python tools/level_call_frontier.py PINNED_ISO [--max-size N]
       [--min-placements N] [--limit N] [--all]

The tool reads the pinned level modules from the disc, rebuilds the candidate
inventory of tools/level_function_inventory.py in memory and follows the local
`jal` edges between candidate entries. A body is on the frontier when none of
its placements is accepted (directly or through an accepted placement with the
same masked body) and every local function it calls is. The callees' accepted
sources then give the call contracts. Calls to named boot imports are not
followed.

Each unique masked body is reported once, at its first placement, with the
number of placements that share it. Two screens run on the body before it is
listed:

- `tail`: the body restores the stack before allocating it. Such an entry is
  the end of another function that a data pointer (for example an exception
  table) points into, not a function start.
- blocker signatures from docs/contributing/matching-blockers.md: VU0
  coprocessor words (`cop2`), callee-saved quadword stores to the stack
  (`sq_saves`, blocker 03) and a `por` zero feeding a quadword store
  (`ti_zero`, blocker 16). Bodies in config/handwritten_asm.tsv are `asm`.

Screened bodies are left out unless `--all` is given. The full table goes to
build/level-call-frontier.tsv: offsets, sizes, counts and source paths only.
This is a planning aid, not a match or progress claim.
"""
from __future__ import annotations

import argparse
import bisect
import csv
import hashlib
import json
import struct
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CONFIG = ROOT / "config/levels"
OUTPUT = ROOT / "build/level-call-frontier.tsv"
WORD = struct.Struct("<I")
SP, RA = 29, 31
SAVED = set(range(16, 24)) | {30, RA}


def records(path: Path) -> list[dict[str, str]]:
    with path.open(encoding="utf-8", newline="") as handle:
        return list(csv.DictReader((line for line in handle if not line.startswith("#")),
                                   delimiter="\t"))


def is_stack_adjust(word: int) -> bool:
    return word >> 16 == 0x27BD


def body_shape(words: list[int]) -> str:
    """Return frame, leaf or tail for a body given as instruction words."""
    first_alloc = next((i for i, w in enumerate(words) if is_stack_adjust(w) and w & 0x8000), None)
    first_free = next((i for i, w in enumerate(words) if is_stack_adjust(w) and not w & 0x8000), None)
    if first_free is not None and (first_alloc is None or first_free < first_alloc):
        return "tail"
    return "frame" if first_alloc is not None else "leaf"


def blocker_signatures(words: list[int]) -> list[str]:
    found = []
    if any(w >> 26 == 0x12 for w in words):
        found.append("cop2")
    if any(w >> 26 == 0x1F and (w >> 21) & 31 == SP and (w >> 16) & 31 in SAVED for w in words):
        found.append("sq_saves")
    if any(w & 0xFC0007FF == 0x700004A9 for w in words) and any(w >> 26 == 0x1F for w in words):
        found.append("ti_zero")
    return found


def frontier(entries: dict, calls: dict, done: set) -> list[list]:
    """Group not-done entries by masked body and keep groups whose callees are all done.

    entries maps (module, offset) to {"masked": str, "size": int}; calls maps an
    entry to the set of local entries it calls; done holds accepted entries.
    """
    done_bodies = {entries[key]["masked"] for key in done if key in entries and entries[key]["masked"]}
    finished = {key for key, row in entries.items() if key in done or row["masked"] in done_bodies}
    groups: dict[str, list] = defaultdict(list)
    for key in sorted(entries):
        if key in finished:
            continue
        groups[entries[key]["masked"] or f"{key[0]}:{key[1]:X}"].append(key)
    return [keys for keys in groups.values()
            if all(callee in finished for key in keys for callee in calls.get(key, ()))]


def retained_attempts() -> set[tuple[str, int]]:
    found = set()
    folder = ROOT / "nonmatching/levels"
    for path in (*folder.rglob("*.c"), *folder.rglob("*.cc")):
        parts = path.stem.split("_")
        try:
            if parts[0] == "FRONTEND":
                found.add(("FRONTEND.REL", int(parts[1][:6], 16)))
            elif parts[0] == "LEVEL":
                found.add((f"LEVEL_{parts[1]}.REL", int(parts[2][:6], 16)))
        except (IndexError, ValueError):
            continue
    return found


def measure(image: Path) -> tuple[dict, dict, dict]:
    import level_function_inventory as inventory
    from disc import IsoDisc, verify_disc
    from rel import HEADER, RELOCATION, unpack_relocation

    target = json.loads((ROOT / "config/target.json").read_text(encoding="utf-8"))
    code = {row["module"]: int(row["end_exclusive"], 16) for row in records(CONFIG / "code_intervals.tsv")}
    sums = {Path(row["path"]).name: row["sha256"] for row in records(CONFIG / "modules.tsv")}
    exports = defaultdict(set)
    for row in records(CONFIG / "exports.tsv"):
        exports[Path(row["module"]).name].add(int(row["offset"], 16))
    entries, calls, words = {}, defaultdict(set), {}
    with IsoDisc(image) as disc:
        verify_disc(disc, target)
        for module in sorted(code):
            data = disc.file_bytes("LVL/" + module)
            if hashlib.sha256(data).hexdigest() != sums[module]:
                raise ValueError(f"{module} differs from the pinned module")
            end = code[module]
            rows = inventory.module_rows(module, data, end, exports[module])
            starts = [row["start"] for row in rows]
            header = HEADER.unpack_from(data)
            named = {unpack_relocation(data, header[1] + i * RELOCATION.size)[0]
                     for i in range(header[2])}
            for row in rows:
                if row["status"] in ("bounded_candidate", "pointer_only") and row["body_bytes"]:
                    key = (module, row["start"])
                    entries[key] = {"masked": row["masked_lead_sha256"], "size": row["body_bytes"]}
                    words[key] = [WORD.unpack_from(data, row["start"] + i)[0]
                                  for i in range(0, row["body_bytes"], 4)]
            for site in range(inventory.CODE_START, end, 4):
                word = WORD.unpack_from(data, site)[0]
                if word >> 26 != 3 or site in named:
                    continue
                caller = starts[bisect.bisect_right(starts, site) - 1]
                callee = (word & 0x3FFFFFF) << 2
                if callee != caller and (module, callee) in entries:
                    calls[(module, caller)].add((module, callee))
    return entries, calls, words


def main(argv: list[str] | None = None) -> None:
    import sys
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("image", type=Path, metavar="PINNED_ISO")
    parser.add_argument("--max-size", type=int, default=600, help="largest body in bytes (default 600)")
    parser.add_argument("--min-placements", type=int, default=1, help="fewest shared placements")
    parser.add_argument("--limit", type=int, default=30, help="rows to print (default 30)")
    parser.add_argument("--all", action="store_true", help="also list screened bodies")
    args = parser.parse_args(argv)

    entries, calls, words = measure(args.image)
    accepted = {(row["module"], int(row["offset"], 16)) for row in records(CONFIG / "bodies.tsv")}
    sources = {(row["module"], int(row["offset"], 16)): row["source"] for row in records(CONFIG / "bodies.tsv")}
    asm = {(row["scope"], int(row["start"], 16)) for row in records(ROOT / "config/handwritten_asm.tsv")
           if row["scope"] != "boot"}
    retained = retained_attempts()
    rows, screened = [], defaultdict(int)
    for keys in frontier(entries, calls, accepted):
        first = keys[0]
        size = entries[first]["size"]
        if size > args.max_size or len(keys) < args.min_placements:
            continue
        flags = blocker_signatures(words[first])
        shape = body_shape(words[first])
        if shape == "tail":
            flags.insert(0, "tail")
        if any(key in asm for key in keys):
            flags.insert(0, "asm")
        for flag in flags:
            screened[flag] += 1
        if flags and not args.all:
            continue
        callees = sorted({callee for key in keys for callee in calls.get(key, ())})
        rows.append((len(keys), size, first, shape, ",".join(flags) or "-",
                     "retained" if any(key in retained for key in keys) else "-",
                     " ".join(sources.get(callee, f"{callee[0]}:0x{callee[1]:06X}") for callee in callees)))
    rows.sort(key=lambda row: (-row[0], row[1], row[2]))
    OUTPUT.parent.mkdir(exist_ok=True)
    with OUTPUT.open("w", encoding="utf-8", newline="\n") as handle:
        handle.write("placements\tbytes\tmodule\toffset\tshape\tscreen\tattempt\tcallee_sources\n")
        for count, size, (module, offset), shape, flags, attempt, callees in rows:
            handle.write(f"{count}\t{size}\t{module}\t0x{offset:06X}\t{shape}\t{flags}\t{attempt}\t{callees}\n")
    print(f"{len(rows)} frontier bodies listed, {sum(row[0] for row in rows)} placements; "
          f"screened: {dict(sorted(screened.items())) or 'none'}; table: {OUTPUT.relative_to(ROOT)}")
    for count, size, (module, offset), shape, flags, attempt, _ in rows[:args.limit]:
        print(f"{count:4d} x {size:4d} B  {module} 0x{offset:06X}  {shape:5}  {attempt:8}  {flags}")


if __name__ == "__main__":
    main()
