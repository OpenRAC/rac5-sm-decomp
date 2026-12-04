"""Describe and check compiler-emitted switch tables in USA level modules."""

from __future__ import annotations

import csv
import struct
from collections import defaultdict
from pathlib import Path
from typing import NamedTuple

from level_body_link import defined_functions
from rel import HEADER

FIELDS = ["module", "offset", "table_start", "table_size", "section"]
WORD = struct.Struct("<I")


class SwitchTable(NamedTuple):
    start: int
    size: int
    section: str


def read_switch_tables(path: Path, rows: list[dict], ends: dict[str, int]) -> dict:
    """Require one nonoverlapping table at every placement of each selected source."""
    body_rows = {(row["module"], row["offset"]): row for row in rows}
    by_source = defaultdict(set)
    for key, row in body_rows.items():
        by_source[row["source"]].add(key)

    tables = {}
    by_module = defaultdict(list)
    with path.open(encoding="utf-8", newline="") as stream:
        reader = csv.DictReader(stream, delimiter="\t")
        if reader.fieldnames != FIELDS:
            raise ValueError("invalid level switch-table fields")
        for entry in reader:
            module = entry["module"]
            key = module, int(entry["offset"], 0)
            start = int(entry["table_start"], 0)
            size = int(entry["table_size"], 0)
            section = entry["section"]
            if (key not in body_rows or key in tables or start < ends[module]
                    or start % 4 or size < 8 or size % 4 or section not in (".rodata", ".rdata")):
                raise ValueError(f"invalid level switch-table placement: {key}")
            tables[key] = SwitchTable(start, size, section)
            by_module[module].append((start, start + size))

    for spans in by_module.values():
        ordered = sorted(spans)
        if any(left[1] > right[0] for left, right in zip(ordered, ordered[1:])):
            raise ValueError("overlapping level switch tables")
    for source in {body_rows[key]["source"] for key in tables}:
        keys = by_source[source]
        if not keys <= tables.keys() or len({(tables[key].size, tables[key].section) for key in keys}) != 1:
            raise ValueError(f"incomplete level switch-table coverage: {source}")
    return tables


def address_from_pair(module: bytes, hi: int, lo: int) -> int:
    upper = WORD.unpack_from(module, hi)[0] & 0xFFFF
    lower = WORD.unpack_from(module, lo)[0] & 0xFFFF
    return (upper << 16) + (lower if lower < 0x8000 else lower - 0x10000)


def verify_switch_table(row: dict, table: SwitchTable, obj: dict, module: bytes,
                        packed: dict, named: set[int]) -> None:
    """Check one C-owned read-only section, its address relocations and every case target."""
    start, size = row["offset"], row["size"]
    pools = [section for section in obj["sections"]
             if section["flags"] & 2 and section["size"] and section["name"] != ".text"]
    if (len(pools) != 1 or pools[0]["name"] != table.section or pools[0]["size"] != table.size
            or pools[0]["type"] != 1 or pools[0]["flags"] & 7 != 2
            or list(defined_functions(obj).values()) != [(0, size)]):
        raise ValueError("switch source must emit one whole body and one read-only table")
    if table.start + table.size > HEADER.unpack_from(module)[1]:
        raise ValueError("switch table lies outside the SNR2 load image")
    references = [(reloc["type"], reloc["offset"]) for reloc in obj["relocs"]
                  if obj["symbols"][reloc["sym"]]["shndx"] == pools[0]["index"]]
    if sorted(kind for kind, _ in references) != [5, 6]:
        raise ValueError("compiler-emitted switch table requires one HI16/LO16 pair")
    hi, = (start + offset for kind, offset in references if kind == 5)
    lo, = (start + offset for kind, offset in references if kind == 6)
    fixup = packed.get(hi)
    low_fixup = packed.get(lo)
    if (fixup is None or fixup.kind != 1 or fixup.low_site != lo
            or low_fixup is None or low_fixup.kind != 0 or hi in named or lo in named):
        raise ValueError("retail switch table requires a matching local HI16/LO16 pair")
    if address_from_pair(module, hi, lo) != table.start:
        raise ValueError("retail switch dispatch references a different table")
    for site in range(table.start, table.start + table.size, 4):
        fixup = packed.get(site)
        entry = WORD.unpack_from(module, site)[0]
        if fixup is None or fixup.kind != 3 or site in named or entry % 4 or not start <= entry < start + size:
            raise ValueError("invalid packed case target in level switch table")
    for site, fixup in packed.items():
        if start <= site < start + size or table.start <= site < table.start + table.size:
            continue
        if fixup.kind == 3:
            target = WORD.unpack_from(module, site)[0]
        elif fixup.low_site is not None:
            target = address_from_pair(module, site, fixup.low_site)
        else:
            continue
        if table.start <= target < table.start + table.size:
            raise ValueError("level switch table is also addressed by another body")
