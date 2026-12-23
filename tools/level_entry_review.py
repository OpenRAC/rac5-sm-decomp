#!/usr/bin/env python3
"""Screen USA level worklists for distinct entries and interior labels."""

from __future__ import annotations

import argparse
from bisect import bisect_left, bisect_right
from collections import Counter, defaultdict
import csv
import json
from pathlib import Path

from level_accepted_shapes import accepted_spans
from level_called_boundaries import closed_return_body
from level_function_inventory import CODE_CATALOGUE, EXPORT_CATALOGUE, MODULE_CATALOGUE
from level_function_inventory import WORD, control_flow, digest, module_rows, records, relocations
from level_switch_bodies import OUTPUT as SWITCH_SUMMARY
from level_switch_tables import FLOAT_LITERAL_SIZE

FIELDS = ("module", "start", "end_exclusive", "status", "evidence", "owner")


def review_stamp():
    config = MODULE_CATALOGUE.parent
    inputs = (Path(__file__), MODULE_CATALOGUE, CODE_CATALOGUE, EXPORT_CATALOGUE, SWITCH_SUMMARY,
              *(config / name for name in ("bodies.tsv", "switch_tables.tsv",
                                           "class_callbacks.tsv", "called_boundary_witnesses.tsv")))
    return "# rac5-level-entry-review-v1 " + digest(
        "".join(digest(path.read_bytes()) for path in inputs).encode("ascii"))


def owner_index(spans):
    ordered = sorted(spans)
    if any(left[1] > right[0] for left, right in zip(ordered, ordered[1:])):
        raise ValueError("reviewed ownership intervals overlap")
    return [start for start, _ in ordered], ordered


def owner_at(index, address):
    starts, spans = index
    i = bisect_right(starts, address) - 1
    if i >= 0 and address < spans[i][1]:
        return spans[i]
    return None


def review_switches(path):
    summary = json.loads(SWITCH_SUMMARY.read_text(encoding="utf-8"))
    if digest(path.read_bytes()) != summary["review_sha256"]:
        raise ValueError("switch worklist differs from the committed review")
    spans = defaultdict(list)
    for row in records(path):
        spans[row["module"]].append((int(row["start"], 16), int(row["end"], 16)))
    return spans


def contiguous_ranges(path):
    if path is None or not path.is_file():
        return {}
    found = {}
    for row in records(path):
        start, low, high = (int(row[key], 16) for key in ("entry", "min", "max"))
        if (start == low and int(row["body_bytes"]) == high + 1 - low
                and row["ranges"].upper() == f"0X{low:X}-0X{high:X}"):
            found[start] = high + 1
    return found


def into_interior(incoming, targets, start, end):
    return any(site < start or site >= end
               for target in targets[bisect_right(targets, start):bisect_left(targets, end)]
               for site in incoming[target])


def independent_owners(ghidra, entries):
    """Keep contiguous ranges with a separate entry witness and no competing range."""
    ranges = sorted(ghidra.items())
    starts = sorted(entries)
    owners = []
    previous_end = 0
    for i, (start, end) in enumerate(ranges):
        next_start = ranges[i + 1][0] if i + 1 < len(ranges) else end
        following = bisect_right(starts, start)
        if (start in entries and previous_end <= start < end <= next_start
                and (following == len(starts) or starts[following] >= end)):
            owners.append((start, end))
        previous_end = max(previous_end, end)
    return owner_index(owners)


def classify(data, rows, accepted, switches, ghidra, incoming, reviewed, entries,
             accepted_switches=frozenset()):
    retained = owner_index([(start, end) for start, end, _ in accepted])
    dispatchers = owner_index(switches)
    independent = independent_owners(ghidra, entries)
    targets = sorted(incoming)
    ordered_entries = sorted(entries | set(retained[0]) | set(dispatchers[0]))
    produced = {}
    for row in rows:
        start = row["start"]
        end = row["body_end"]
        strong_entry = start in entries
        owner = owner_at(retained, start)
        switch = owner_at(dispatchers, start)
        if owner and start == owner[0]:
            result = "accepted", owner[1], "accepted_c_extent", start
        elif owner or switch and start != switch[0]:
            interval = owner or switch
            if owner:
                reason = "accepted_switch_owner" if owner[0] in accepted_switches else "accepted_c_owner"
            else:
                reason = "reviewed_switch_owner"
            result = ("ownership_conflict" if strong_entry else "interior",
                      None, reason, interval[0])
        elif switch:
            result = "confirmed_entry", switch[1], "reviewed_switch_extent", start
        else:
            known_end = reviewed.get(start)
            parent = owner_at(independent, start)
            predecessors = incoming.get(start, ())
            if (not strong_entry and parent and parent[0] != start and predecessors
                    and all(parent[0] <= site < parent[1] for site in predecessors)):
                produced[start] = "interior", None, "internal_edges_in_independent_extent", parent[0]
                continue
            if known_end is not None:
                end = known_end
            next_entry = bisect_right(ordered_entries, start)
            competing = (end is not None and next_entry < len(ordered_entries)
                         and ordered_entries[next_entry] < end)
            clean = (end is not None and not competing
                     and not into_interior(incoming, targets, start, end))
            if clean and known_end is not None:
                result = "confirmed_entry", end, "reviewed_body_extent", start
            elif (clean and strong_entry and ghidra.get(start) == end
                  and closed_return_body(data, 0, start, end)["closed"]):
                result = "confirmed_entry", end, "entry_and_independent_closed_extent", start
            elif (clean and strong_entry and row.get("status") == "bounded_candidate"
                  and (WORD.unpack_from(data, start)[0] & 0xFFFF8000) in (0x27BD8000, 0x67BD8000)
                  and closed_return_body(data, 0, start, end)["closed"]):
                result = "confirmed_entry", end, "entry_stack_frame_and_closed_extent", start
            else:
                reason = "entry_extent_unresolved" if strong_entry else "pointer_or_interval_only"
                result = "unresolved", None, reason, None
        produced[start] = result
    return produced


def review(programs, ghidra_dir, switches, output):
    accepted = accepted_spans()
    config = MODULE_CATALOGUE.parent
    exports, callbacks, proofs = defaultdict(set), defaultdict(set), defaultdict(dict)
    accepted_switches = defaultdict(set)
    for row in records(config / "switch_tables.tsv"):
        if int(row["table_size"], 0) != FLOAT_LITERAL_SIZE:
            accepted_switches[row["module"]].add(int(row["offset"], 16))
    for row in records(EXPORT_CATALOGUE):
        exports[Path(row["module"]).name].add(int(row["offset"], 16))
    for row in records(MODULE_CATALOGUE.parent / "class_callbacks.tsv"):
        callbacks[row["module"]].add(int(row["callback"], 16))
    for row in records(MODULE_CATALOGUE.parent / "called_boundary_witnesses.tsv"):
        proofs[row["module"]][int(row["start"], 16)] = int(row["end_exclusive"], 16)
    modules = {Path(row["path"]).name: row for row in records(MODULE_CATALOGUE)}
    for code in records(CODE_CATALOGUE):
        name, end = code["module"], int(code["end_exclusive"], 16)
        metadata = modules[name]
        data = (programs / metadata["path"]).read_bytes()
        if digest(data) != metadata["sha256"]:
            raise ValueError(f"{name} differs from the pinned USA module")
        flow = control_flow(data, end)
        _, returns, edges = flow
        indexed = defaultdict(list)
        for site, dest in edges:
            indexed[dest].append(site)
        # Only relocation-backed JALs are interprocedural entry evidence.
        relocation_map, _ = relocations(data, end)
        calls = {dest for site, dest in edges if relocation_map.get(site, ())[:2] == ("local", 2)
                 and WORD.unpack_from(data, site)[0] >> 26 == 3}
        candidates = module_rows(name, data, end, exports[name], flow=(calls, returns, edges))
        existing = {row["start"] for row in candidates}
        entries = calls | exports[name] | callbacks[name] | proofs[name].keys()
        for start in sorted(({s for s, _, _ in accepted[name]} | entries) - existing):
            candidates.append({"start": start, "body_end": None})
        ghidra = contiguous_ranges(ghidra_dir / f"{name}.ghidra.tsv" if ghidra_dir else None)
        findings = classify(data, candidates, accepted[name], switches.get(name, []),
                            ghidra, indexed, proofs[name], entries, accepted_switches[name])
        for start, (status, extent, evidence, owner) in sorted(findings.items()):
            output.writerow((name, hex(start), hex(extent) if extent is not None else "",
                             status, evidence, hex(owner) if owner is not None else ""))
        print(f"{name}: {dict(Counter(result[0] for result in findings.values()))}", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--programs", type=Path, required=True, help="directory with the private USA LVL tree")
    parser.add_argument("--ghidra", type=Path, help="directory with independent Ghidra extent exports")
    parser.add_argument("--switch-review", type=Path, help="pinned private switch review TSV")
    parser.add_argument("--out", type=Path, required=True)
    args = parser.parse_args()
    switches = review_switches(args.switch_review) if args.switch_review else {}
    args.out.parent.mkdir(parents=True, exist_ok=True)
    working = args.out.with_suffix(args.out.suffix + ".tmp")
    with working.open("w", encoding="utf-8", newline="") as stream:
        stream.write(review_stamp() + "\n")
        writer = csv.writer(stream, delimiter="\t", lineterminator="\n")
        writer.writerow(FIELDS)
        review(args.programs, args.ghidra, switches, writer)
    working.replace(args.out)


if __name__ == "__main__":
    main()
