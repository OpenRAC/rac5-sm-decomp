#!/usr/bin/env python3
"""Shortlist unfinished USA level candidate shapes from the public catalogue."""

from __future__ import annotations

import argparse
import json
from pathlib import Path
import re

from level_accepted_shapes import UNITS, map_totals, read_units
from level_entry_review import review_stamp
from level_function_inventory import records

STATUS_FIELDS = {
    "map_bytes": "level_map_bytes",
    "map_matched_bytes": "accepted_level_map_bytes",
    "map_functions": "level_map_functions",
    "map_matched_functions": "accepted_level_map_functions",
}
SORT_FIELDS = {"bytes": "unmatched_shape_bytes", "modules": "modules", "size": "size"}
ENTRY_NAME = re.compile(r"(FRONTEND|LEVEL_\d{2})_([0-9A-Fa-f]{6,8})")


def shortlist(rows, *, min_size, max_size, min_modules, named, order, limit,
              inventory=None, include_unresolved=False):
    selected = []
    for row in rows:
        remaining = row["functions"] - row["matched_functions"]
        if (row["kind"] != "function" or remaining <= 0 or row["size"] < min_size
                or (max_size is not None and row["size"] > max_size)
                or row["modules"] < min_modules or (named and not row["symbol"])):
            continue
        if inventory is not None:
            match = ENTRY_NAME.fullmatch(row["name"])
            finding = inventory.get((match[1] + ".REL", int(match[2], 16))) if match else None
            if not finding or finding["status"] not in ("confirmed_entry", "accepted"):
                if not include_unresolved or (finding and finding["status"] != "unresolved"):
                    continue
            elif int(finding["end_exclusive"], 0) - int(finding["start"], 0) != row["size"]:
                continue
            row = {**row, "entry_evidence": finding["evidence"] if finding else "unverified_representative"}
        selected.append({**row, "remaining_functions": remaining,
                         "unmatched_shape_bytes": row["size"] * (row["copies"] - row["matched_copies"])})
    field = SORT_FIELDS[order]
    selected.sort(key=lambda row: (-row[field], -row["unmatched_shape_bytes"], row["home"], row["name"]))
    return selected[:limit]


def check_status(rows, path: Path) -> None:
    levels = json.loads(path.read_text(encoding="utf-8"))["levels"]
    totals = map_totals(rows)
    for key, field in STATUS_FIELDS.items():
        if totals[key] != levels[field]:
            raise ValueError(f"catalogue and progress snapshot disagree on {field}")


def positive(value: str) -> int:
    number = int(value)
    if number < 1:
        raise argparse.ArgumentTypeError("must be positive")
    return number


def main(argv: list[str] | None = None) -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--min-size", type=positive, default=1, help="minimum shape size in bytes")
    parser.add_argument("--max-size", type=positive, help="maximum shape size in bytes")
    parser.add_argument("--min-modules", type=positive, default=1, help="minimum total modules with the shape")
    parser.add_argument("--named", action="store_true", help="require a symbol lead")
    parser.add_argument("--sort", choices=SORT_FIELDS, default="bytes", help="descending order (default: bytes)")
    parser.add_argument("--limit", type=positive, default=20, help="maximum number of rows (default: 20)")
    parser.add_argument("--json", action="store_true", help="print machine-readable results")
    parser.add_argument("--check-status", type=Path, help="check catalogue totals against a progress/status.json snapshot")
    parser.add_argument("--inventory", type=Path, help="use a placement review from level_entry_review.py")
    parser.add_argument("--include-unresolved", action="store_true",
                        help="include unresolved representatives when using an entry review")
    args = parser.parse_args(argv)
    if args.max_size is not None and args.max_size < args.min_size:
        parser.error("--max-size must not be smaller than --min-size")
    try:
        rows = read_units(UNITS)
        inventory = None
        if args.inventory is not None:
            with args.inventory.open(encoding="utf-8") as file:
                if file.readline().strip() != review_stamp():
                    raise ValueError("entry review is stale or was generated for another catalogue")
            evidence = records(args.inventory)
            inventory = {(row["module"], int(row["start"], 0)): row for row in evidence}
            if not evidence or len(evidence) != len(inventory):
                raise ValueError("entry review is empty or contains duplicate placements")
        if args.check_status is not None:
            check_status(rows, args.check_status)
    except (OSError, ValueError, KeyError, TypeError) as error:
        parser.error(str(error))

    selected = shortlist(rows, min_size=args.min_size, max_size=args.max_size,
                         min_modules=args.min_modules, named=args.named, order=args.sort, limit=args.limit,
                         inventory=inventory, include_unresolved=args.include_unresolved)
    if args.json:
        status = "entry_screened_candidate_shapes" if inventory is not None else "candidate_shapes_only"
        print(json.dumps({"status": status, "selected": selected}, indent=2))
        return

    print("Modules counts every module containing the shape. 'rep C' marks an accepted representative.")
    print("Review bounds and check issue #99 before reserving work.")
    if inventory is not None:
        print("Entry evidence applies to the representative placement. Other copies still need review.")
    if not selected:
        print("No unfinished candidate shapes meet the filters.")
        return
    print(f"{'representative':<21} {'size':>6} {'modules':>7} {'left':>4} {'unmatched bytes':>15} {'rep C':>5}  symbol lead")
    for row in selected:
        representative_c = "yes" if row["source"] else "-"
        print(f"{row['name']:<21} {row['size']:>6} {row['modules']:>7} {row['remaining_functions']:>4} "
              f"{row['unmatched_shape_bytes']:>15} {representative_c:>5}  {row['symbol']}")


if __name__ == "__main__":
    main()
