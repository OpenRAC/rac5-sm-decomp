"""Describe and check compiler-emitted switch tables in USA level modules.

A row with a single word describes the other read-only section that a compiler emits
for one function: a float constant that has no immediate form (``-0.0f``).
"""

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
FLOAT_LITERAL_SIZE = 4
LWC1 = 0x31


class SwitchTable(NamedTuple):
    start: int
    size: int
    section: str


def read_switch_tables(path: Path, rows: list[dict], ends: dict[str, int]) -> dict:
    """Require one nonoverlapping table section at each selected placement."""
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
                    or start % 4 or size < FLOAT_LITERAL_SIZE or size % 4 or section not in (".rodata", ".rdata")):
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


def verify_float_literal(pool: dict, table: SwitchTable, module: bytes, packed: dict,
                         named: set[int], loads: list[tuple[int, int]]) -> None:
    """Check a one-word float constant: its value, its address and every load of it."""
    if pool["relocs"] or table.start in packed or table.start in named:
        raise ValueError("a float literal holds a value, not an address")
    if pool["contents"] != module[table.start:table.start + table.size]:
        raise ValueError("float literal differs from the retail word at its address")
    for lo, target in loads:
        if target != table.start or WORD.unpack_from(module, lo)[0] >> 26 != LWC1:
            raise ValueError("retail does not load the float literal from this address")


def verify_switch_table(row: dict, table: SwitchTable, obj: dict, module: bytes,
                        packed: dict, named: set[int]) -> None:
    """Check one C-owned read-only section, each dispatch and every case target."""
    start, size = row["offset"], row["size"]
    pools = [section for section in obj["sections"]
             if section["flags"] & 2 and section["size"] and section["name"] != ".text"]
    if (len(pools) != 1 or pools[0]["name"] != table.section or pools[0]["size"] != table.size
            or pools[0]["type"] != 1 or pools[0]["flags"] & 7 != 2
            or list(defined_functions(obj).values()) != [(0, size)]):
        raise ValueError("switch source must emit one whole body and one read-only table")
    table_end = table.start + table.size
    if table_end > HEADER.unpack_from(module)[1]:
        raise ValueError("switch table lies outside the SNR2 load image")
    references = [(reloc["type"], start + reloc["offset"]) for reloc in obj["relocs"]
                  if obj["symbols"][reloc["sym"]]["shndx"] == pools[0]["index"]]
    highs = {site for kind, site in references if kind == 5}
    lows = {site for kind, site in references if kind == 6}
    if (not highs or len(highs) != len(lows)
            or len(references) != len(highs) + len(lows)):
        raise ValueError("compiler-emitted switch tables require HI16/LO16 pairs")

    literal = table.size == FLOAT_LITERAL_SIZE
    loads = []
    starts = set()
    for hi in sorted(highs):
        fixup = packed.get(hi)
        lo = fixup.low_site if fixup and fixup.kind == 1 else None
        low_fixup = packed.get(lo)
        if (lo not in lows or low_fixup is None or low_fixup.kind != 0
                or hi in named or lo in named):
            raise ValueError("retail switch table requires a matching local HI16/LO16 pair")
        lows.remove(lo)
        target = address_from_pair(module, hi, lo)
        loads.append((lo, target))
        if not literal and (target % 4 or not table.start <= target < table_end or target in starts):
            raise ValueError("retail switch dispatch references a different table")
        starts.add(target)
    if literal:
        verify_float_literal(pools[0], table, module, packed, named, loads)
    elif table.start not in starts:
        raise ValueError("retail switch dispatch references a different table")

    bounds = [] if literal else [*sorted(starts), table_end]
    for first, last in zip(bounds, bounds[1:]):
        sites = range(first, last, 4)
        padding = next((site for site in sites if site not in packed), last)
        if padding < last and (
            last == table_end or (last - table.start) % 16 or last - padding >= 16
            or any(site in named or site in packed or WORD.unpack_from(module, site)[0]
                   for site in range(padding, last, 4))
        ):
            raise ValueError("invalid alignment between level switch tables")
        if padding - first < 8:
            raise ValueError("level switch table requires at least two case targets")
        for site in range(first, padding, 4):
            entry = WORD.unpack_from(module, site)[0]
            if packed[site].kind != 3 or site in named or entry % 4 or not start <= entry < start + size:
                raise ValueError("invalid packed case target in level switch table")
    for site, fixup in packed.items():
        if start <= site < start + size or table.start <= site < table_end:
            continue
        if fixup.kind == 3:
            target = WORD.unpack_from(module, site)[0]
        elif fixup.low_site is not None:
            target = address_from_pair(module, site, fixup.low_site)
        else:
            continue
        if table.start <= target < table_end:
            raise ValueError("level switch table is also addressed by another body")
