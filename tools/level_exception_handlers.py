"""Verify the shared C++ termination handlers at each SNR2 placement."""

from __future__ import annotations

import csv
from dataclasses import dataclass
from pathlib import Path
import struct

from exception_handlers import (DEFAULT_TERMINATE, DEFAULT_UNEXPECTED, HANDLERS, TERMINATE, UNEXPECTED,
                                check_references, dispatch_slot, setter_slot, verify_handler_object)
from level_body_link import defined_functions
from level_local_symbols import named_sites
from rel import HEADER, iter_packed_relocations

SOURCES = {symbol: f"src/levels/shared/{symbol}.c" for symbol in (*HANDLERS, DEFAULT_UNEXPECTED)}
FIELDS = ("module", "terminate", "default_unexpected", "unexpected", "terminate_setter",
          "unexpected_setter", "terminate_slot", "unexpected_slot")


@dataclass(frozen=True)
class HandlerPlacements:
    terminate: int
    default_unexpected: int
    unexpected: int
    terminate_setter: int
    unexpected_setter: int
    terminate_slot: int
    unexpected_slot: int
    default_terminate: int


def read_handler_placements(path: Path, rows: list[dict]) -> dict:
    """Bind every shared handler to its neighbouring accepted setter and initial target."""
    sources = (*SOURCES.values(), f"src/levels/shared/{DEFAULT_TERMINATE}.c")
    pairs = [(row["module"], row["source"], row["offset"], row["size"])
             for row in rows if row["source"] in sources]
    positions = {(m, s): (addr, width) for m, s, addr, width in pairs}
    if len(positions) != len(pairs):
        raise ValueError("multiple handler placements for one module and source")
    sizes = {(r["module"], r["offset"]): r["size"] for r in rows}
    result = {}
    with path.open(encoding="utf-8", newline="") as stream:
        records = csv.DictReader(stream, delimiter="\t")
        if records.fieldnames != list(FIELDS):
            raise ValueError("invalid SNR2 handler fields")
        for row in records:
            module = row["module"]
            original, size = positions.get((module, f"src/levels/shared/{DEFAULT_TERMINATE}.c"), (0, 0))
            if size != 16:
                raise ValueError("shared default termination handler is missing")
            binding = HandlerPlacements(*(int(row[k], 0) for k in FIELDS[1:]), original)
            if any(sizes.get((module, address)) != 16
                   for address in (binding.terminate_setter, binding.unexpected_setter)):
                raise ValueError("accepted handler setter is missing")
            for symbol, address, size in ((TERMINATE, binding.terminate, 24),
                                          (DEFAULT_UNEXPECTED, binding.default_unexpected, 16),
                                          (UNEXPECTED, binding.unexpected, 24)):
                key = module, SOURCES[symbol]
                if key in result or positions.get(key) != (address, size):
                    raise ValueError("SNR2 handler placement differs")
                result[key] = binding
    expected = {key for key in positions if key[1] in SOURCES.values()}
    if set(result) != expected:
        raise ValueError("SNR2 handler placement is missing")
    return result


def qualify_handler_placement(binding: HandlerPlacements, row: dict, obj: dict,
                              module: bytes, code_end: int) -> dict[str, int]:
    """Check the local slot, its initial target, and the compiler's own relocation."""
    name = Path(row["source"]).stem
    start, size = row["offset"], row["size"]
    header = HEADER.unpack_from(module)
    payload = header[1]
    packed = {r.site: r for r in iter_packed_relocations(module, header[13], payload)}
    named = named_sites(module, header)
    original = module[start:start + size]
    if name == DEFAULT_UNEXPECTED:
        target = binding.terminate
        if ((start, size) != (binding.default_unexpected, 16)
                or defined_functions(obj) != {name: (0, 16)}
                or struct.unpack("<4I", obj["text"]) != (0x27BDFFF0, 0xFFBF0000, 0x0C000000, 0)):
            raise ValueError("incorrect C default unexpected body")
        check_references(obj, TERMINATE, [(8, 4)])
        call_site = start + 8
        expected = (0x27BDFFF0, 0xFFBF0000, 0x0C000000 | (target >> 2), 0)
        if (struct.unpack("<4I", original) != expected
                or call_site in named or call_site not in packed or packed[call_site].kind != 2):
            raise ValueError("default unexpected does not call the reviewed terminate entry")
        return {TERMINATE: target}

    contract = HANDLERS[name]
    if name == TERMINATE:
        entry, slot, setter, initial = (binding.terminate, binding.terminate_slot,
                                       binding.terminate_setter, binding.default_terminate)
    else:
        entry, slot, setter, initial = (binding.unexpected, binding.unexpected_slot,
                                       binding.unexpected_setter, binding.default_unexpected)
    verify_handler_object(name, obj)
    if ((start, size) != (entry, 24) or not code_end <= slot <= payload - 4 or slot % 4
            or dispatch_slot(original) != slot
            or setter_slot(module[setter:setter + 16]) != slot
            or struct.unpack_from("<I", module, slot)[0] != initial
            or slot in named or slot not in packed or packed[slot].kind != 3):
        raise ValueError("SNR2 handler slot, setter or initial target differs")
    for site, kind in ((start, 1), (start + 8, 0)):
        if site in named or site not in packed or packed[site].kind != kind:
            raise ValueError("SNR2 handler slot relocation differs")
    if packed[start].low_site != start + 8:
        raise ValueError("SNR2 handler load does not use the reviewed paired relocation")
    return {contract.slot: slot}
