"""Qualify the names of absolute linker symbols that a level body uses as a number.

A program can take the size of an embedded file from a symbol that an assembler or a
linker defines (``name_size = name_end - name``). Such a symbol has a value and no
section. The compiler does not know the value: it writes ``lui``/``addiu`` with a
HI16/LO16 relocation pair, as for any address. The linker resolves the pair completely
and writes no fixup for the loader, because the number does not move with the module.

So retail shows a ``lui``/``addiu`` pair without a relocation. The compilers of this
project build a plain constant with ``lui``/``ori``, and an address has a packed fixup.
The gate accepts only the reviewed names of ``config/levels/absolute_symbols.tsv``, and
checks each of them against the module here. Every other relocation of a body must stand
on a retail relocation of its kind, so no address-like name can hide a plain number.
"""

from __future__ import annotations

import csv
from dataclasses import dataclass
from functools import lru_cache
from pathlib import Path
import re
import struct

from level_body_link import ABSOLUTE_SIZE_NAME, undefined_symbols
from level_local_symbols import named_sites
from rel import HEADER, iter_packed_relocations

FORMAT = "# format: rac5-absolute-symbol-v1"
FIELDS = ("module", "source", "symbol", "value", "object", "reloc_offsets", "evidence")
LUI, ADDIU = 15, 9
GIM_MAGIC = b"MIG.00.1PSP\0"
GIM_ROOT, GIM_FILE_INFO = 2, 0xFF
# R_MIPS_32, 26, HI16 and LO16 of an object, and the kind of the packed fixup in a module.
FIXUP_KIND = {2: 3, 4: 2, 5: 1, 6: 0}


@dataclass(frozen=True)
class AbsoluteSymbol:
    name: str
    value: int
    object: int
    offsets: tuple[int, ...]


@dataclass(frozen=True)
class AbsoluteSymbols:
    entries: tuple[AbsoluteSymbol, ...]


def read_absolute_symbols(path: Path, rows: list[dict]) -> dict:
    """Read the reviewed names, grouped by accepted placement (module, source)."""
    placements = {(row["module"], row["source"]) for row in rows}
    found: dict = {}
    with path.open(encoding="utf-8", newline="") as stream:
        if stream.readline().rstrip("\r\n") != FORMAT:
            raise ValueError("unrecognized absolute symbol format")
        records = csv.DictReader((line for line in stream if not line.startswith("#")),
                                 delimiter="\t")
        if records.fieldnames != list(FIELDS):
            raise ValueError("invalid absolute symbol fields")
        for record in records:
            key = record["module"], record["source"]
            name = ABSOLUTE_SIZE_NAME.fullmatch(record["symbol"] or "")
            if key not in placements or None in record.values() or not record["evidence"].strip():
                raise ValueError("invalid absolute symbol placement or evidence")
            offsets = tuple(int(offset, 0) for offset in record["reloc_offsets"].split(","))
            entry = AbsoluteSymbol(record["symbol"], int(record["value"], 0),
                                   int(record["object"], 0), offsets)
            if (name is None or int(name[1], 16) != entry.object or entry.value <= 0
                    or len(offsets) % 2 or offsets != tuple(sorted(set(offsets)))
                    or any(offset % 4 or offset < 0 for offset in offsets)):
                raise ValueError("invalid absolute symbol name, value or offsets")
            entries = found.setdefault(key, {})
            if entries.setdefault(entry.name, entry) is not entry:
                raise ValueError("duplicate absolute symbol")
    return {key: AbsoluteSymbols(tuple(entries.values())) for key, entries in found.items()}


@lru_cache(maxsize=4)
def retail_sites(module: bytes) -> tuple[dict[int, int], frozenset[int]]:
    """Packed fixup kinds by site, and the sites of the named relocations."""
    header = HEADER.unpack_from(module)
    packed = {fixup.site: fixup.kind
              for fixup in iter_packed_relocations(module, header[13], header[1])}
    return packed, frozenset(named_sites(module, header))


def require_retail_relocations(row: dict, obj: dict, module: bytes,
                               absolute: frozenset[str] = frozenset()) -> int:
    """Require a retail relocation at every site where the body refers to an outside name.

    The bytes alone do not show whether a ``lui``/``addiu`` pair is an address: a name such
    as ``D_00044100`` gives the same words as the number 0x44100. Names in ABSOLUTE have
    their own proof, which includes that retail has no relocation there.
    """
    packed, named = retail_sites(bytes(module))
    undefined = {id(symbol): symbol["name"] for symbol in undefined_symbols(obj)}
    checked = 0
    for reloc in obj["relocs"]:
        name = undefined.get(id(obj["symbols"][reloc["sym"]]))
        if name is None or name in absolute or reloc["offset"] >= row["size"]:
            continue
        site = row["offset"] + reloc["offset"]
        kind = FIXUP_KIND.get(reloc["type"])
        if site not in named and (kind is None or packed.get(site) != kind):
            raise ValueError(f"{row['module']} 0x{row['offset']:06X}: retail has no relocation "
                             f"for {name} at +0x{reloc['offset']:X}")
        checked += 1
    return checked


def embedded_file_size(module: bytes, start: int, end: int) -> int:
    """Size of the image file at START, read from the lengths in its own blocks."""
    if module[start:start + len(GIM_MAGIC)] != GIM_MAGIC:
        raise ValueError("no embedded image file at the measured object")
    at = start + 16
    for wanted in (GIM_ROOT, GIM_FILE_INFO):
        if at + 16 > end:
            raise ValueError("embedded image file is cut short")
        kind, size = struct.unpack_from("<HxxI", module, at)
        if kind != wanted or size < 16 or size % 16:
            raise ValueError("embedded image file has another block order")
        at += size
    if at > end:
        raise ValueError("embedded image file is cut short")
    return at - start


def qualify_absolute_symbols(names: AbsoluteSymbols, row: dict, obj: dict, module: bytes,
                             code_end: int, imports: dict[str, int],
                             exports: dict[str, int]) -> dict[str, int]:
    """Prove each number and its unrelocated retail pair before supplying link values."""
    header = HEADER.unpack_from(module)
    payload = header[1]
    fixups = list(iter_packed_relocations(module, header[13], payload))
    touched = named_sites(module, header)
    for fixup in fixups:
        touched.add(fixup.site)
    start, size = row["offset"], row["size"]

    def retail(site: int) -> int:
        return struct.unpack_from("<I", module, site)[0]

    def address(fixup) -> int:
        low = retail(fixup.low_site) & 0xFFFF
        return ((retail(fixup.site) & 0xFFFF) << 16) + low - ((low & 0x8000) << 1)

    referenced = {address(fixup) for fixup in fixups
                  if fixup.kind == 1 and start <= fixup.site < start + size}
    undefined = {symbol["name"] for symbol in undefined_symbols(obj)}
    mapping: dict[str, int] = {}
    for entry in names.entries:
        if entry.name not in undefined or entry.name in imports or entry.name in exports:
            raise ValueError("absolute symbol is unreferenced or collides")
        if not code_end <= entry.object < payload or entry.object not in referenced:
            raise ValueError("absolute symbol measures an object that the body does not refer to")
        if embedded_file_size(module, entry.object, payload) != entry.value:
            raise ValueError("absolute symbol value differs from the size of its object")
        uses = [(reloc["offset"], reloc["type"], reloc["addend"]) for reloc in obj["relocs"]
                if obj["symbols"][reloc["sym"]]["name"] == entry.name]
        if sorted(uses) != [(offset, 5 + index % 2, 0) for index, offset in enumerate(entry.offsets)]:
            raise ValueError("object relocations do not match the reviewed absolute symbol")
        high, low = (entry.value + 0x8000) >> 16, entry.value & 0xFFFF
        for upper, lower in zip(entry.offsets[::2], entry.offsets[1::2]):
            if lower >= size:
                raise ValueError("absolute symbol lies outside its body")
            register = retail(start + upper) >> 16 & 31
            pair = (LUI << 26 | register << 16, ADDIU << 26 | register << 21 | register << 16)
            if tuple(struct.unpack_from("<I", obj["text"], at)[0] for at in (upper, lower)) != pair:
                raise ValueError("object does not build the number with a plain lui/addiu pair")
            if (retail(start + upper), retail(start + lower)) != (pair[0] | high, pair[1] | low):
                raise ValueError("retail does not build the number with lui/addiu")
            if {start + upper, start + lower} & touched:
                raise ValueError("retail relocates the pair: the symbol is an address")
        mapping[entry.name] = entry.value
    return mapping
