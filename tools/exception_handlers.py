"""Check the legacy EE C++ handler load, call and setter layouts."""

from __future__ import annotations

import struct
from typing import NamedTuple

from level_body_link import defined_functions, undefined_symbols

DEFAULT_TERMINATE = "__default_terminate"
DEFAULT_UNEXPECTED = "__default_unexpected__Fv"
TERMINATE = "terminate__Fv"
UNEXPECTED = "unexpected__Fv"


class HandlerContract(NamedTuple):
    slot: str
    setter: str
    default: str


HANDLERS = {
    TERMINATE: HandlerContract("__terminate_handler", "set_terminate__FPFv_v", DEFAULT_TERMINATE),
    UNEXPECTED: HandlerContract("__unexpected_handler", "set_unexpected__FPFv_v", DEFAULT_UNEXPECTED),
}


def split_address(high: int, low: int) -> int:
    signed = low & 0xFFFF
    if signed >= 0x8000:
        signed -= 0x10000
    return ((high & 0xFFFF) * 65536 + signed) & 0xFFFFFFFF


def dispatch_slot(body: bytes) -> int:
    """Read the handler slot from a complete, measured indirect-call body."""
    if len(body) != 24:
        raise ValueError("handler dispatch extent differs")
    hi, stack, load, save, call, delay = struct.unpack("<6I", body)
    if (hi & 0xFFFF0000, stack, load & 0xFFFF0000, save, call, delay) != (
            0x3C020000, 0x27BDFFF0, 0x8C430000, 0xFFBF0000, 0x0060F809, 0):
        raise ValueError("handler dispatch does not call its loaded pointer")
    return split_address(hi, load)


def setter_slot(body: bytes) -> int:
    """Require the matched setter to exchange the value at one slot."""
    if len(body) != 16:
        raise ValueError("handler setter extent differs")
    hi, load, ret, store = struct.unpack("<4I", body)
    if (hi & 0xFFFF0000, load & 0xFFFF0000, ret, store & 0xFFFF0000) != (
            0x3C030000, 0x8C620000, 0x03E00008, 0xAC640000) or (load ^ store) & 0xFFFF:
        raise ValueError("handler setter does not read and update the same slot")
    return split_address(hi, load)


def verify_handler_object(name: str, obj: dict) -> None:
    """Check the compiler's pointer load relocations and final indirect call."""
    if defined_functions(obj) != {name: (0, 24)} or dispatch_slot(obj["text"]) != 0:
        raise ValueError(f"{name}: handler object has an invalid dispatch layout")
    slot = HANDLERS[name].slot
    check_references(obj, slot, [(0, 5), (8, 6)])


def check_references(obj: dict, symbol: str, expected: list[tuple[int, int]]) -> None:
    uses = sorted((r["offset"], r["type"]) for r in obj["relocs"])
    if ([s["name"] for s in undefined_symbols(obj)] != [symbol] or uses != expected
            or any(r["addend"] or obj["symbols"][r["sym"]]["name"] != symbol
                   for r in obj["relocs"])):
        raise ValueError(f"incorrect C handler reference to {symbol}")
