#!/usr/bin/env python3
"""Look up USA executable or SNR2 names and C ownership without game files."""
from __future__ import annotations

import argparse
from bisect import bisect_right
from collections import defaultdict
import csv
from dataclasses import asdict, dataclass
import json
from pathlib import Path
import re

from boot_c_campaign import ACCEPTED_SOURCES, LINKER_SYMBOLS, REPLACEMENTS, source_path

ROOT = Path(__file__).resolve().parents[1]


@dataclass(frozen=True)
class Name:
    module: str
    address: int
    end: int | None
    name: str
    evidence: str
    boot_address: int | None = None


@dataclass(frozen=True)
class Owner:
    module: str
    start: int
    end: int
    source: str
    status: str


def records(path: Path):
    with path.open(encoding="utf-8", newline="") as stream:
        yield from csv.DictReader((line for line in stream if not line.startswith("#")), delimiter="\t")


class Catalogue:
    def __init__(self) -> None:
        self.names: dict[tuple[str, int], list[Name]] = defaultdict(list)
        self.boot_intervals = list(records(ROOT / "config/boot/code_intervals.tsv"))
        self.boot_starts = [int(row["start"], 0) for row in self.boot_intervals]
        self.modules = {row["module"]: row for row in records(ROOT / "config/levels/code_intervals.tsv")}
        identical_code = defaultdict(list)
        for module, row in self.modules.items():
            identical_code[row["start"], row["end_exclusive"], row["sha256"]].append(module)
        for row in self.boot_intervals:
            address = int(row["start"], 0)
            for name in row["symbols"].split(" | "):
                self.names["BOOT", address].append(Name("BOOT", address, None, name,
                                                       "boot symbol catalogue", address))
        existing_names = {(item.address, item.name)
                          for entries in self.names.values() for item in entries}
        for assignment in LINKER_SYMBOLS:
            name, value = assignment.rstrip(";").split(" = ")
            address = int(value, 0)
            if (address, name) not in existing_names:
                # Absolute symbols include data. Only a text interval supplies a boot twin key.
                twin = address if self.boot_interval(address) is not None else None
                self.names["BOOT", address].append(Name("BOOT", address, None, name,
                                                       "boot linker alias", twin))
        for row in records(ROOT / "config/boot/witness_boundaries.tsv"):
            address = int(row["start"], 0)
            item = Name("BOOT", address, int(row["body_end"], 0), row["symbol"],
                        "linked boot witness", address)
            self.names["BOOT", address].append(item)

        measured_names = list(records(ROOT / "config/levels/function_names.tsv"))
        named_modules = {row["module"] for row in measured_names}
        for row in measured_names:
            module, at = row["module"], int(row["offset"], 0)
            end, boot = at + int(row["size"]), int(row["boot_address"], 0)
            self.names[module, at].append(Name(module, at, end, row["symbol"], "level boot twin", boot))
            code = self.modules[module]
            if not int(code["start"], 0) <= at < end <= int(code["end_exclusive"], 0):
                continue
            for other in identical_code[code["start"], code["end_exclusive"], code["sha256"]]:
                if other not in named_modules:
                    self.names[other, at].append(Name(other, at, end, row["symbol"],
                                                      f"same-offset lead from {module}", boot))

        self.owners: dict[str, list[Owner]] = defaultdict(list)
        for row in REPLACEMENTS:
            source = source_path(row.name).relative_to(ROOT).as_posix()
            status = "accepted" if row.name in ACCEPTED_SOURCES else "linked provisional witness"
            self.owners["BOOT"].append(Owner("BOOT", row.start, row.end, source, status))
        for row in records(ROOT / "config/levels/bodies.tsv"):
            at, module = int(row["offset"], 0), row["module"]
            self.owners[module].append(Owner(module, at, at + int(row["size"]),
                                             row["source"], "accepted"))
        self.owner_starts = {}
        for module, owners in self.owners.items():
            owners.sort(key=lambda row: row.start)
            self.owner_starts[module] = [row.start for row in owners]

    def boot_interval(self, address: int) -> dict | None:
        index = bisect_right(self.boot_starts, address) - 1
        if index < 0:
            return None
        row = self.boot_intervals[index]
        return row if address < int(row["end_exclusive"], 0) else None

    def owner(self, module: str, address: int) -> Owner | None:
        index = bisect_right(self.owner_starts.get(module, []), address) - 1
        if index < 0:
            return None
        owner = self.owners[module][index]
        return owner if address < owner.end else None

    def query(self, value: str) -> list[dict]:
        if match := re.fullmatch(r"(?:(\w+(?:\.REL)?):)?(0x[0-9a-f]+)", value, re.I):
            module = (match[1] or "BOOT").upper()
            if module != "BOOT" and not module.endswith(".REL"):
                module += ".REL"
            if module != "BOOT" and module not in self.modules:
                raise ValueError(f"unknown USA module {module}")
            sites = [(module, int(match[2], 0))]
        else:
            sites = sorted(key for key, items in self.names.items()
                           if any(item.name.casefold() == value.casefold() for item in items))
        return [self.site(module, address) for module, address in sites]

    def site(self, module: str, address: int) -> dict:
        names = self.names.get((module, address), [])
        owner = self.owner(module, address)
        boot_addresses = {item.boot_address for item in names if item.boot_address is not None}
        related = sorted(key for key, items in self.names.items() if key != (module, address)
                         and any(item.boot_address in boot_addresses for item in items))
        return dict(module=module, address=address, names=[asdict(item) for item in names],
                    owner=asdict(owner) if owner else None, related=related,
                    boot_label_interval=self.boot_interval(address) if module == "BOOT" else None)


def display(results: list[dict]) -> None:
    for row in results:
        print(f"{row['module']}:0x{row['address']:08X}")
        for name in row["names"]:
            extent = (f", {name['end'] - name['address']} bytes" if name["end"] is not None else "")
            print(f"  {name['name']} ({name['evidence']}{extent})")
        if owner := row["owner"]:
            print(f"  C owner 0x{owner['start']:08X}..0x{owner['end']:08X} "
                  f"({owner['status']}) {owner['source']}")
        else:
            print("  No C owner in the placement tables.")
        if interval := row["boot_label_interval"]:
            print(f"  Boot label interval {interval['start']}..{interval['end_exclusive']} "
                  f"({interval['symbols']})")
        if row["related"]:
            print("  Related entries " + ", ".join(f"{module}:0x{at:08X}" for module, at in row["related"]))


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("query", help="symbol name, 0xBOOT_ADDRESS, or LEVEL_21:0xMODULE_OFFSET")
    parser.add_argument("--json", action="store_true", help="print machine-readable results")
    args = parser.parse_args()
    try:
        results = Catalogue().query(args.query)
    except ValueError as error:
        parser.error(str(error))
    if not results:
        parser.exit(1, f"No catalogue or linker symbol named {args.query!r}.\n")
    if args.json:
        print(json.dumps(results, indent=2))
    else:
        display(results)


if __name__ == "__main__":
    main()
