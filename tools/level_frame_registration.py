"""Qualify the shared exception-frame wrappers against each SNR2 CRT instance."""

from __future__ import annotations

import csv
from dataclasses import dataclass
import hashlib
from pathlib import Path

from level_body_link import defined_functions, undefined_symbols
from level_unwind_boundaries import read_frame_chain, word
from rel import HEADER, iter_packed_relocations
from level_local_symbols import named_sites

REGISTER = "sn_reg_frame"
DEREGISTER = "sn_dereg_frame"
FRAME_SOURCES = {name: f"src/levels/shared/{name}.c" for name in (REGISTER, DEREGISTER)}
FIELDS = ("module", "register", "deregister", "register_pointer", "deregister_pointer",
          "table", "record", "register_helper", "deregister_helper",
          "register_helper_sha256", "deregister_helper_sha256")


@dataclass(frozen=True)
class FrameRegistration:
    register: int
    deregister: int
    register_pointer: int
    deregister_pointer: int
    table: int
    record: int
    register_helper: int
    deregister_helper: int
    register_helper_sha256: str
    deregister_helper_sha256: str


def read_frame_registrations(path: Path, rows: list[dict]) -> dict:
    """Require a paired, source-pinned registration and deregistration per module."""
    placements = {(row["module"], row["source"]): (row["offset"], row["size"])
                  for row in rows if row["source"] in FRAME_SOURCES.values()}
    result = {}
    with path.open(encoding="utf-8", newline="") as stream:
        records = csv.DictReader(stream, delimiter="\t")
        if records.fieldnames != list(FIELDS):
            raise ValueError("invalid SNR2 frame registration fields")
        for record in records:
            module = record["module"]
            entry = FrameRegistration(*(int(record[key], 0) for key in FIELDS[1:9]),
                                      *(record[key] for key in FIELDS[9:]))
            for name, offset, size in ((REGISTER, entry.register, 20),
                                       (DEREGISTER, entry.deregister, 12)):
                key = module, FRAME_SOURCES[name]
                if key in result or placements.get(key) != (offset, size):
                    raise ValueError("SNR2 frame registration placement differs")
                result[key] = entry
    if result.keys() != placements.keys():
        raise ValueError("SNR2 frame registration placement is missing")
    return result


def qualified_frame_table(module: bytes, entry: FrameRegistration, code_end: int,
                          payload: int, pointers: dict[int, int]) -> None:
    """Check a CRT object and its null-terminated, relocated legacy CIE table."""
    if (not code_end <= entry.table < payload
            or not code_end <= entry.record <= payload - 24
            or any(module[entry.record:entry.record + 24])):
        raise ValueError("invalid SNR2 frame data")
    tables = []
    for offset in range(entry.table, payload - 3, 4):
        cie = word(module, offset)
        if not cie:
            if tables and offset not in pointers:
                return
            break
        if (pointers.get(offset) != cie or cie in tables or cie % 4
                or not code_end <= cie <= payload - 32 or word(module, cie + 4) != 0):
            break
        layout = word(module, cie)
        if layout == 24 and module[cie + 8:cie + 12] == b"\x01eh\0":
            exception_table = pointers.get(cie + 12, 0)
            if not code_end <= exception_table < payload:
                break
        elif layout == 16 and module[cie + 8:cie + 13] == b"\x01\0\x01\x78\x40":
            exception_table = None
        else:
            break
        read_frame_chain(module, cie, exception_table, code_end, payload, pointers)
        tables.append(cie)
    raise ValueError("invalid SNR2 exception-frame pointer table")


def frame_references(entry: FrameRegistration, name: str) -> dict:
    """Describe the compiler relocations, including same-table LO sharing in retail."""
    shared_lows = (entry.register + 8, entry.deregister + 8)
    if name == REGISTER:
        return {
            "module_frame_table": (entry.table, ((0, 5), (8, 6)), shared_lows),
            "module_frame_object": (entry.record, ((4, 5), (16, 6)), (entry.register + 16,)),
            "__register_frame_info_table": (entry.register_helper, ((12, 4),), ()),
        }
    return {
        "module_frame_table": (entry.table, ((0, 5), (8, 6)), shared_lows),
        "__deregister_frame_info": (entry.deregister_helper, ((4, 4),), ()),
    }


def check_frame_relocation(module: bytes, site: int, kind: int, target: int,
                           low_sites: tuple[int, ...], packed: dict, named: set[int]) -> None:
    fixup = packed.get(site)
    retail = word(module, site)
    if fixup is None or site in named:
        raise ValueError("SNR2 frame relocation is missing or named")
    if kind == 4:
        valid = fixup.kind == 2 and retail >> 26 == 2 and (retail & 0x03FFFFFF) * 4 == target
    elif kind == 5:
        valid = (fixup.kind == 1 and fixup.low_site in low_sites
                 and fixup.low_site not in named
                 and retail >> 26 == 15 and retail & 0xFFFF == (target + 0x8000) >> 16
                 and word(module, fixup.low_site) & 0xFFFF == target & 0xFFFF)
    else:
        valid = (fixup.kind == 0 and site in low_sites and retail >> 26 == 9
                 and retail & 0xFFFF == target & 0xFFFF)
    if not valid:
        raise ValueError("SNR2 frame relocation differs from its reviewed target")


def qualify_frame_registration(entry: FrameRegistration, row: dict, obj: dict,
                               module: bytes, code_end: int) -> dict[str, int]:
    """Prove the object, local data and terminal relocation before supplying link values."""
    name = Path(row["source"]).stem
    start, size = row["offset"], row["size"]
    if (name not in FRAME_SOURCES or row["source"] != FRAME_SOURCES[name]
            or defined_functions(obj) != {name: (0, size)}
            or (start, size) != ((entry.register, 20) if name == REGISTER else
                                (entry.deregister, 12))):
        raise ValueError("SNR2 frame wrapper extent differs")
    header = HEADER.unpack_from(module)
    payload = header[1]
    packed = {r.site: r for r in iter_packed_relocations(module, header[13], payload)}
    named = named_sites(module, header)
    pointers = {site: word(module, site) for site, r in packed.items() if r.kind == 3}
    if (any(address % 4 for address in (
            entry.register, entry.deregister, entry.register_pointer, entry.deregister_pointer,
            entry.table, entry.record, entry.register_helper, entry.deregister_helper))
            or pointers.get(entry.register_pointer) != entry.register
            or pointers.get(entry.deregister_pointer) != entry.deregister
            or min(entry.register_pointer, entry.deregister_pointer) < code_end
            or {entry.register_pointer, entry.deregister_pointer} & named
            or not 0x80 <= entry.register_helper < entry.deregister_helper
            or entry.deregister_helper + 120 > min(entry.register, entry.deregister)
            or entry.deregister_helper != entry.register_helper + 40):
        raise ValueError("SNR2 frame wrapper or helper lacks its reviewed CRT position")
    qualified_frame_table(module, entry, code_end, payload, pointers)
    for base, count, expected in (
        (entry.register_helper, 40, entry.register_helper_sha256),
        (entry.deregister_helper, 120, entry.deregister_helper_sha256),
    ):
        helper = module[base:base + count]
        if hashlib.sha256(helper).hexdigest() != expected or module.count(helper, 0x80, code_end) != 1:
            raise ValueError("SNR2 frame helper identity differs")
    references = frame_references(entry, name)
    if ({r["name"] for r in undefined_symbols(obj)} != references.keys()
            or len(obj["relocs"]) != sum(len(r[1]) for r in references.values())):
        raise ValueError("SNR2 frame object references differ")
    mapping = {}
    for symbol, (target, offsets, low_sites) in references.items():
        actual = sorted((r["offset"], r["type"], r["addend"]) for r in obj["relocs"]
                        if obj["symbols"][r["sym"]]["name"] == symbol)
        if actual != [(offset, kind, 0) for offset, kind in offsets]:
            raise ValueError("SNR2 frame object relocations differ")
        for offset, kind in offsets:
            if kind == 4 and (offset != size - 8 or word(obj["text"], offset) != 2 << 26):
                raise ValueError("SNR2 frame object lacks a direct terminal relocation")
            check_frame_relocation(module, start + offset, kind, target, low_sites, packed, named)
        mapping[symbol] = target
    return mapping
