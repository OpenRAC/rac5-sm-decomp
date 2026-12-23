"""The unwind data of a C++ body count only when they equal the ones of the retail function."""

from __future__ import annotations

import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from cxx_unwind import object_unwind, require_retail_unwind, retail_unwind  # noqa: E402
from level_body_link import BodyLinkError  # noqa: E402

ENTRY, SIZE = "func_000100", 0x40
RULES = bytes((1, 0x78, 0x40, 0x0C, 0x1D, 0, 9, 0x40, 0x1F, 0, 0, 0))
RESTORES = bytes((4, 8, 0, 0, 0, 0x0E, 0x30, 0))
PADS = ((0x00, 0x10, 0x18), (0x18, 0x38, 0x38))
TEXT, TABLE, FRAME = 1, 2, 3


def compiled(pads=PADS, rules: bytes = RULES, restores: bytes = RESTORES, extent: int = SIZE) -> dict:
    """An object as cc1plus -fexceptions and the assembler write it."""
    values = [value for row in pads for value in row]
    table = struct.pack(f"<{len(values) + 2}I", *values, 0xFFFFFFFF, 0xFFFFFFFF)
    frame = (struct.pack("<II4sI", 24, 0, b"\x01eh\0", 0) + rules
             + struct.pack("<4I", 12 + len(restores), 32, 0, extent) + restores + bytes(4))

    def section(index: int, name: str, contents: bytes, relocs: dict) -> dict:
        return {"index": index, "name": name, "type": 1, "flags": 3, "size": len(contents),
                "contents": contents, "relocs": relocs}
    return {
        "sections": [{"index": TEXT, "name": ".text", "type": 1, "flags": 6, "size": SIZE},
                     section(TABLE, ".gcc_except_table", table,
                             {at: (2, 0) for at in range(0, 4 * len(values), 4)}),
                     section(FRAME, ".data", frame, {12: (2, 1), 36: (2, 0)})],
        "symbols": [{"name": "", "value": 0, "size": 0, "type": 3, "shndx": TEXT},
                    {"name": "", "value": 0, "size": 0, "type": 3, "shndx": TABLE},
                    {"name": ENTRY, "value": 0, "size": SIZE, "type": 2, "shndx": TEXT}],
        "relocs": [],
    }


class Retail:
    """A program with two functions in one frame record and one exception table."""

    START, FRAMES, CIE, TABLE = 0x100, 0x200, 0x240, 0x300

    def __init__(self) -> None:
        self.data = bytearray(0x400)
        self.sites = {self.FRAMES}
        self.put(self.FRAMES, self.CIE, 0)
        self.data[self.CIE:self.CIE + 28] = struct.pack("<II4sI", 24, 0, b"\x01eh\0", self.TABLE) + RULES
        at = self.CIE + 28
        for start, size in ((0x80, 0x80), (self.START, SIZE)):
            self.fde = at
            self.put(at, 12 + len(RESTORES), at + 4 - self.CIE, start, size)
            self.data[at + 16:at + 16 + len(RESTORES)] = RESTORES
            self.sites.add(at + 8)
            at += 16 + len(RESTORES)
        self.sites.add(self.CIE + 12)
        rows = [(0x80, 0x90, 0x98), *(tuple(self.START + value for value in row) for row in PADS)]
        for index, row in enumerate(rows):
            self.put(self.TABLE + 12 * index, *row)
            self.sites.update(self.TABLE + 12 * index + at for at in (0, 4, 8))
        self.put(self.TABLE + 12 * len(rows), 0xFFFFFFFF, 0xFFFFFFFF)

    def put(self, at: int, *values: int) -> None:
        struct.pack_into(f"<{len(values)}I", self.data, at, *values)

    def unwind(self, start: int = START):
        return retail_unwind(lambda at, size: bytes(self.data[at:at + size]), self.FRAMES, start,
                             self.sites.__contains__)


class CxxUnwindTests(unittest.TestCase):
    def setUp(self) -> None:
        self.retail = Retail()

    def refuse(self, obj: dict, field: str) -> None:
        with self.assertRaisesRegex(ValueError, f"differ from retail: {field}$"):
            require_retail_unwind(obj, ENTRY, self.retail.unwind())

    def test_equal_unwind_data_are_accepted(self) -> None:
        self.assertEqual(self.retail.unwind().pads, PADS)
        require_retail_unwind(compiled(), ENTRY, self.retail.unwind())

    def test_every_difference_is_refused(self) -> None:
        self.refuse(compiled(pads=((0x00, 0x14, 0x18), PADS[1])), "pads")   # a range that ends later
        self.refuse(compiled(pads=PADS[:1]), "pads")
        self.refuse(compiled(pads=PADS[::-1]), "pads")                      # nested ranges have an order
        self.refuse(compiled(restores=RESTORES[:-2] + b"\x40\0"), "restores")
        self.refuse(compiled(rules=RULES[:-1] + b"\x01"), "rules")

    def test_the_retail_extent_is_the_one_of_the_function(self) -> None:
        self.retail.put(self.retail.fde + 12, SIZE + 8)
        self.refuse(compiled(), "size")

    def test_a_function_without_a_registered_frame_is_refused(self) -> None:
        with self.assertRaisesRegex(ValueError, "registers no frame record"):
            self.retail.unwind(0x104)

    def test_retail_addresses_are_relocated(self) -> None:
        self.retail.sites.remove(self.retail.TABLE + 16)
        with self.assertRaisesRegex(ValueError, "lacks a relocated address"):
            self.retail.unwind()

    def test_entries_of_one_function_are_contiguous(self) -> None:
        rows = [self.retail.data[self.retail.TABLE + 12 * at:self.retail.TABLE + 12 * at + 12] for at in (1, 0, 2)]
        self.retail.data[self.retail.TABLE:self.retail.TABLE + 36] = b"".join(rows)
        with self.assertRaisesRegex(ValueError, "splits the exception entries"):
            self.retail.unwind()

    def test_an_object_holds_nothing_else(self) -> None:
        self.assertEqual(object_unwind(compiled(), ENTRY).size, SIZE)
        table, frame = 1, 2
        more_data = compiled()
        more_data["sections"][frame]["contents"] += bytes(4)
        more_data["sections"][frame]["size"] += 4
        own_address = compiled()
        own_address["sections"][frame]["relocs"][40] = 2, 0
        unrelocated = compiled()
        del unrelocated["sections"][table]["relocs"][4]
        second = compiled()
        second["sections"].append(dict(second["sections"][frame], index=4))
        for obj, message in ((more_data, "more than the frame record"), (own_address, "more than the frame record"),
                             (unrelocated, "unexpected exception table"), (second, "no single .data section"),
                             (compiled(extent=SIZE + 4), "more than the frame record")):
            with self.subTest(message=message), self.assertRaisesRegex(BodyLinkError, message):
                object_unwind(obj, ENTRY)


if __name__ == "__main__":
    unittest.main()
