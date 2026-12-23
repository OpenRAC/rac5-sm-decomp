"""Absolute linker symbols: a number with a lui/addiu pair and no retail relocation."""
from __future__ import annotations

import copy
import struct
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
from level_absolute_symbols import (FIELDS, FORMAT, AbsoluteSymbol, AbsoluteSymbols,  # noqa: E402
                                    embedded_file_size, qualify_absolute_symbols, read_absolute_symbols,
                                    require_retail_relocations)
from level_body_link import BodyLinkError, resolve_symbols  # noqa: E402
from level_c_gate import check_body_relocations, resolved_body_mapping  # noqa: E402
from rel import HEADER, RELOCATION  # noqa: E402

START, SIZE, CODE_END, IMAGE, PAYLOAD, STREAM = 0x100, 0x20, 0x200, 0x400, 0x12000, 0x13000
VALUE = 0x10 + 0xF0F0 + 0x80
NAME = "D_00000400_size"
SOURCE = "src/levels/frontend/FRONTEND_000100.c"


def pair(register: int, value: int) -> tuple[int, int]:
    return (15 << 26 | register << 16 | (value + 0x8000) >> 16,
            9 << 26 | register << 21 | register << 16 | value & 0xFFFF)


class AbsoluteSymbolTests(unittest.TestCase):
    def setUp(self) -> None:
        module = bytearray(STREAM + 0x40)
        header = [0] * 15
        header[0], header[1], header[13] = 0x32524E53, PAYLOAD, STREAM
        module[:HEADER.size] = HEADER.pack(*header)
        words = [*pair(4, IMAGE), *pair(5, VALUE), 0, 0, 0x03E00008, 0]
        struct.pack_into("<8I", module, START, *words)
        module[IMAGE:IMAGE + 12] = b"MIG.00.1PSP\0"
        struct.pack_into("<HxxI", module, IMAGE + 0x10, 2, 0xF0F0)
        struct.pack_into("<HxxI", module, IMAGE + 0x10 + 0xF0F0, 0xFF, 0x80)
        self.module = module
        self.fixups([(1, START), (0, START + 4)])
        plain = [*pair(4, 0), *pair(5, 0), 0, 0, 0x03E00008, 0]
        self.obj = {
            "text": struct.pack("<8I", *plain),
            "symbols": [{"name": "", "shndx": 0, "bind": 0, "type": 0},
                        {"name": "D_00000400", "shndx": 0, "bind": 1, "type": 0},
                        {"name": NAME, "shndx": 0, "bind": 1, "type": 0}],
            "relocs": [{"offset": at, "type": kind, "sym": symbol, "addend": 0}
                       for at, kind, symbol in ((0, 5, 1), (4, 6, 1), (8, 5, 2), (12, 6, 2))],
        }
        self.row = {"module": "FRONTEND.REL", "source": SOURCE, "offset": START, "size": SIZE}
        self.names = AbsoluteSymbols((AbsoluteSymbol(NAME, VALUE, IMAGE, (8, 12)),))

    def fixups(self, sites: list[tuple[int, int]]) -> None:
        stream = b"".join(struct.pack("<BI", kind, site) for kind, site in [*sites, (0, 0)])
        self.module[STREAM:] = stream.ljust(0x40, b"\0")

    def qualify(self, names=None, obj=None, row=None, imports=None, exports=None) -> dict:
        return qualify_absolute_symbols(names or self.names, row or self.row, obj or self.obj,
                                        bytes(self.module), CODE_END, imports or {}, exports or {})

    def change(self, **fields) -> AbsoluteSymbols:
        entry = self.names.entries[0]
        return AbsoluteSymbols((AbsoluteSymbol(**{**vars(entry), **fields}),))

    def test_accepts_the_measured_size_without_a_retail_relocation(self) -> None:
        self.assertEqual(self.qualify(), {NAME: VALUE})
        mapping, origin = resolved_body_mapping(
            self.row, self.obj, "", bytes(self.module), CODE_END, {}, {},
            {("FRONTEND.REL", SOURCE): self.names})
        self.assertEqual(mapping, {"D_00000400": IMAGE, NAME: VALUE})
        self.assertEqual(origin["D_00000400"], "name-address")

    def test_every_other_name_needs_a_retail_relocation(self) -> None:
        module, qualified = bytes(self.module), {("FRONTEND.REL", SOURCE): self.names}
        self.assertEqual(check_body_relocations(self.obj, self.row, module, {}, {}, qualified), 0)
        self.assertEqual(require_retail_relocations(self.row, self.obj, module, frozenset({NAME})), 2)
        with self.assertRaisesRegex(ValueError, f"no relocation for {NAME} at .0x8"):
            check_body_relocations(self.obj, self.row, module, {}, {}, {})
        obj = copy.deepcopy(self.obj)
        obj["symbols"][2]["name"] = "D_%08X" % VALUE      # the number written as an address
        with self.assertRaisesRegex(ValueError, "no relocation for D_"):
            require_retail_relocations(self.row, obj, module)
        obj["relocs"][1]["type"] = 5
        with self.assertRaisesRegex(ValueError, "no relocation for D_00000400 at .0x4"):
            require_retail_relocations(self.row, obj, module)

    def test_unlisted_name_stays_unresolved(self) -> None:
        with self.assertRaisesRegex(BodyLinkError, "unresolved external"):
            resolve_symbols(self.obj, {}, {})
        with self.assertRaisesRegex(BodyLinkError, "unqualified local"):
            resolve_symbols(self.obj, {}, {}, {"some_size": 4})

    def test_a_relocated_pair_is_an_address(self) -> None:
        self.fixups([(1, START), (0, START + 4), (1, START + 8), (0, START + 12)])
        with self.assertRaisesRegex(ValueError, "relocates the pair"):
            self.qualify()

    def test_a_named_relocation_is_refused(self) -> None:
        header = list(HEADER.unpack_from(self.module))
        header[2] = 1
        self.module[:HEADER.size] = HEADER.pack(*header)
        RELOCATION.pack_into(self.module, PAYLOAD, START + 12, 6, 0)
        with self.assertRaisesRegex(ValueError, "relocates the pair"):
            self.qualify()

    def test_a_plain_constant_is_refused(self) -> None:
        struct.pack_into("<2I", self.module, START + 8, 15 << 26 | 5 << 16,
                         13 << 26 | 5 << 21 | 5 << 16 | VALUE & 0xFFFF)
        with self.assertRaisesRegex(ValueError, "retail does not build"):
            self.qualify()

    def test_value_comes_from_the_object(self) -> None:
        with self.assertRaisesRegex(ValueError, "size of its object"):
            self.qualify(self.change(value=VALUE + 16))
        struct.pack_into("<I", self.module, IMAGE + 0x14, 0xF0E0)
        with self.assertRaisesRegex(ValueError, "another block order"):
            self.qualify()

    def test_object_must_be_an_image_that_the_body_refers_to(self) -> None:
        with self.assertRaisesRegex(ValueError, "does not refer to"):
            self.qualify(self.change(object=IMAGE + 0x10))
        self.module[IMAGE] = 0
        with self.assertRaisesRegex(ValueError, "no embedded image"):
            self.qualify()
        with self.assertRaisesRegex(ValueError, "cut short"):
            embedded_file_size(b"MIG.00.1PSP\0" + bytes(4) + struct.pack("<HxxI", 2, 64), 0, 32)

    def test_object_relocations_are_the_reviewed_pair(self) -> None:
        for at, field, value in ((2, "type", 4), (3, "addend", 4), (3, "offset", 16)):
            obj = copy.deepcopy(self.obj)
            obj["relocs"][at][field] = value
            with self.subTest(field=field), self.assertRaisesRegex(ValueError, "object relocations"):
                self.qualify(obj=obj)
        with self.assertRaisesRegex(ValueError, "object relocations"):
            self.qualify(self.change(offsets=(8, 12, 16, 20)))

    def test_a_memory_access_or_an_offset_is_refused(self) -> None:
        for word in (35 << 26 | 5 << 21 | 5 << 16, pair(5, 0)[1] | 4, 9 << 26 | 5 << 21 | 6 << 16):
            obj = copy.deepcopy(self.obj)
            obj["text"] = obj["text"][:12] + struct.pack("<I", word) + obj["text"][16:]
            with self.subTest(word=word), self.assertRaisesRegex(ValueError, "plain lui/addiu"):
                self.qualify(obj=obj)

    def test_collisions_and_unused_names_are_refused(self) -> None:
        for arguments in ({"imports": {NAME: 0}}, {"exports": {NAME: 8}},
                          {"obj": {**self.obj, "symbols": self.obj["symbols"][:2]}}):
            with self.subTest(arguments=arguments), self.assertRaisesRegex(ValueError, "unreferenced or collides"):
                self.qualify(**arguments)
        with self.assertRaisesRegex(ValueError, "outside its body"):
            self.qualify(row={**self.row, "size": 12})

    def table(self, *rows: dict, first: str = FORMAT) -> dict:
        lines = [first, "# note", "\t".join(FIELDS)]
        good = {"module": "FRONTEND.REL", "source": SOURCE, "symbol": NAME, "value": hex(VALUE),
                "object": hex(IMAGE), "reloc_offsets": "0x8,0xC", "evidence": "the next object"}
        lines += ["\t".join({**good, **row}[field] for field in FIELDS) for row in rows]
        with tempfile.TemporaryDirectory() as temp:
            path = Path(temp) / "absolute_symbols.tsv"
            path.write_text("\n".join(lines) + "\n", encoding="utf-8")
            return read_absolute_symbols(path, [self.row])

    def test_table(self) -> None:
        self.assertEqual(self.table({}), {("FRONTEND.REL", SOURCE): self.names})
        self.assertEqual(self.table(), {})
        for row in ({"module": "LEVEL_01.REL"}, {"evidence": " "}, {"symbol": "D_00000404_size"},
                    {"symbol": "D_00010000"}, {"symbol": "image_size"}, {"value": "0"},
                    {"reloc_offsets": "0x8"}, {"reloc_offsets": "0xC,0x8"}, {"reloc_offsets": "0x8,0xE"}):
            with self.subTest(row=row), self.assertRaises(ValueError):
                self.table(row)
        with self.assertRaisesRegex(ValueError, "duplicate"):
            self.table({}, {})
        with self.assertRaisesRegex(ValueError, "format"):
            self.table({}, first="# format: other")


class RepositoryTableTests(unittest.TestCase):
    def test_every_row_names_an_accepted_placement(self) -> None:
        import csv
        with (ROOT / "config/levels/bodies.tsv").open(encoding="utf-8", newline="") as stream:
            rows = [row for row in csv.DictReader(stream, delimiter="\t") if row["module"] == "FRONTEND.REL"]
        found = read_absolute_symbols(ROOT / "config/levels/absolute_symbols.tsv", rows)
        self.assertTrue(all(names.entries for names in found.values()))


if __name__ == "__main__":
    unittest.main()
