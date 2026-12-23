"""Compare the unwind data of a C++ object with the retail program.

``cc1plus -fexceptions`` writes two data sections beside the code of a function. The
exception table (``.gcc_except_table``) lists the protected ranges with their landing
pads. The frame record (``.data``) is one CIE and one FDE: the extent of the function
and the instructions that restore its registers. The retail programs still hold both,
in a table that the CRT registers. A C++ body with such sections is therefore accepted
only when they say exactly what retail says about the same function.
"""
from __future__ import annotations

import struct
from typing import Callable, NamedTuple

from level_body_link import CXX_UNWIND, SHF_ALLOC, SHT_PROGBITS, BodyLinkError, defined_functions

RUNTIME_COMPILER = "sdk991111cxx"  # the only pinned compiler whose objects may hold unwind data
EXCEPTION_TABLE, FRAME = CXX_UNWIND
R_MIPS_32 = 2
END = 0xFFFFFFFF
CIE_SIZE = 28              # length word, id, version and "eh" augmentation, table address, rules
AUGMENTATION = b"\x01eh\0"


class Unwind(NamedTuple):
    """What the two sections say, with every address counted from the function."""

    size: int
    pads: tuple[tuple[int, ...], ...]  # protected start, protected end, landing pad
    rules: bytes                       # the CIE without its table address
    restores: bytes                    # the call-frame instructions of the FDE


def words(data: bytes) -> tuple[int, ...]:
    return struct.unpack(f"<{len(data) // 4}I", data[:len(data) // 4 * 4])


def object_unwind(obj: dict, entry: str) -> Unwind:
    """Read the unwind data of the one function of a C++ object, and allow nothing else."""
    found = {}
    for name in (EXCEPTION_TABLE, FRAME):
        sections = [item for item in obj["sections"] if item["name"] == name and item["size"]]
        if (len(sections) != 1 or sections[0]["type"] != SHT_PROGBITS or not sections[0]["flags"] & SHF_ALLOC
                or sections[0]["size"] % 4):
            raise BodyLinkError(f"C++ object has no single {name} section")
        found[name] = sections[0]
    text = next(item["index"] for item in obj["sections"] if item["name"] == ".text")
    table, frame = found[EXCEPTION_TABLE], found[FRAME]

    def target(section: dict, offset: int) -> tuple[int, int]:
        """Section and offset that a relocated word points to."""
        kind, symbol = section["relocs"].get(offset, (0, None))
        if kind != R_MIPS_32:
            raise BodyLinkError(f"{section['name']} word {offset} is not an address")
        value, = struct.unpack_from("<I", section["contents"], offset)
        return obj["symbols"][symbol]["shndx"], obj["symbols"][symbol]["value"] + value

    count, extra = divmod(table["size"] - 8, 12)
    if (extra or count < 1 or words(table["contents"][-8:]) != (END, END)
            or sorted(table["relocs"]) != list(range(0, 12 * count, 4))):
        raise BodyLinkError("C++ object has an unexpected exception table")
    pads = [target(table, offset) for offset in range(0, 12 * count, 4)]
    if any(section != text for section, _offset in pads):
        raise BodyLinkError("the exception table points outside the function")

    data = frame["contents"]
    size = defined_functions(obj)[entry][1]
    length, distance, _start, extent = words(data[CIE_SIZE:CIE_SIZE + 16]) if len(data) > CIE_SIZE + 16 else (0,) * 4
    if (words(data[:8]) != (CIE_SIZE - 4, 0) or data[8:12] != AUGMENTATION
            or CIE_SIZE + 4 + length + 4 != len(data) or words(data[-4:]) != (0,)
            or distance != CIE_SIZE + 4 or extent != size or sorted(frame["relocs"]) != [12, CIE_SIZE + 8]
            or target(frame, 12) != (table["index"], 0) or target(frame, CIE_SIZE + 8) != (text, 0)):
        raise BodyLinkError("C++ object has more than the frame record of its function")
    offsets = [offset for _section, offset in pads]
    return Unwind(size, tuple(tuple(offsets[at:at + 3]) for at in range(0, len(offsets), 3)),
                  data[:12] + data[16:CIE_SIZE], data[CIE_SIZE + 16:-4])


def retail_unwind(read: Callable[[int, int], bytes], frames: int, start: int,
                  is_address: Callable[[int], bool] = lambda _site: True) -> Unwind:
    """Read what retail says about the function at START, from its registered frame table.

    READ returns the bytes at a program address; IS_ADDRESS tells whether the word there
    is relocated, for a program that keeps its relocations.
    """
    def word(address: int) -> int:
        return words(read(address, 4))[0]

    def address(site: int) -> int:
        if not is_address(site):
            raise ValueError("retail unwind data lacks a relocated address")
        return word(site)

    while cie := word(frames):
        cie, frames = address(frames), frames + 4
        fde = cie + 4 + word(cie)
        while length := word(fde):
            if word(fde + 8) == start:
                break
            fde += 4 + length
        else:
            continue
        if (word(cie) != CIE_SIZE - 4 or word(cie + 4) or read(cie + 8, 4) != AUGMENTATION
                or fde + 4 - word(fde + 4) != cie or address(fde + 8) != start or length < 12):
            raise ValueError("retail frame record of the C++ function has another layout")
        size, site, pads = word(fde + 12), address(cie + 12), []
        ended = False
        while word(site) != END:
            row = tuple(address(site + at) for at in (0, 4, 8))
            if start <= row[0] < start + size:
                if ended:
                    raise ValueError("retail splits the exception entries of the C++ function")
                pads.append(tuple(value - start for value in row))
            else:
                ended = bool(pads)
            site += 12
        return Unwind(size, tuple(pads), read(cie, 12) + read(cie + 16, CIE_SIZE - 16),
                      read(fde + 16, length - 12))
    raise ValueError("retail registers no frame record for the C++ function")


def require_retail_unwind(obj: dict, entry: str, retail: Unwind) -> None:
    """Refuse an object whose unwind data differ from retail in any value."""
    ours = object_unwind(obj, entry)
    differing = [name for name in Unwind._fields if getattr(ours, name) != getattr(retail, name)]
    if differing:
        raise ValueError(f"{entry}: unwind data differ from retail: {', '.join(differing)}")
