"""Regression coverage for the C-owned table checks in the level gate."""
from pathlib import Path
import struct
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from level_switch_tables import SwitchTable, read_switch_tables, verify_switch_table
from rel import HEADER, PackedRelocation


class SwitchTableTests(unittest.TestCase):
    def setUp(self):
        self.body = {"module": "LEVEL_01.REL", "offset": 0x80, "size": 16,
                     "source": "src/levels/shared/LEVEL_01_000080.c"}
        self.table = SwitchTable(0xA0, 8, ".rodata")
        self.module = bytearray(0xC0)
        header = list(HEADER.unpack_from(self.module))
        header[1] = len(self.module)
        HEADER.pack_into(self.module, 0, *header)
        struct.pack_into("<I", self.module, 0x84, self.table.start)
        struct.pack_into("<II", self.module, 0xA0, 0x88, 0x8C)
        self.packed = {0x80: PackedRelocation(1, 0x80, 0x84),
                       0x84: PackedRelocation(0, 0x84),
                       0xA0: PackedRelocation(3, 0xA0),
                       0xA4: PackedRelocation(3, 0xA4)}
        self.object = {
            "sections": [{"index": 1, "name": ".text", "type": 1, "flags": 6, "size": 16},
                         {"index": 2, "name": ".rodata", "type": 1, "flags": 2, "size": 8}],
            "symbols": [{"name": "func_000080", "value": 0, "size": 16, "type": 2, "shndx": 1},
                        {"name": "", "value": 0, "size": 0, "type": 3, "shndx": 2}],
            "relocs": [{"offset": 0, "type": 5, "sym": 1}, {"offset": 4, "type": 6, "sym": 1}],
        }

    def verify(self):
        verify_switch_table(self.body, self.table, self.object, self.module, self.packed, set())

    def test_body_and_table_are_independently_linkable(self):
        self.verify()

    def add_second_dispatch(self):
        self.table = self.table._replace(size=24)
        self.object["sections"][1]["size"] = self.table.size
        self.object["relocs"] += [{"offset": 8, "type": 5, "sym": 1},
                                  {"offset": 12, "type": 6, "sym": 1}]
        struct.pack_into("<I", self.module, 0x8C, 0xB0)
        struct.pack_into("<II", self.module, 0xB0, 0x8C, 0x88)
        self.packed.update({0x88: PackedRelocation(1, 0x88, 0x8C),
                            0x8C: PackedRelocation(0, 0x8C),
                            0xB0: PackedRelocation(3, 0xB0),
                            0xB4: PackedRelocation(3, 0xB4)})

    def test_linkable_switch_tables_can_share_a_read_only_section(self):
        self.add_second_dispatch()
        self.verify()

    def test_rejects_nonzero_inter_table_alignment(self):
        self.add_second_dispatch()
        struct.pack_into("<I", self.module, 0xA8, 1)
        with self.assertRaisesRegex(ValueError, "invalid alignment"):
            self.verify()

    def test_rejects_case_pointer_outside_its_body(self):
        struct.pack_into("<I", self.module, 0xA4, 0x90)
        with self.assertRaisesRegex(ValueError, "packed case target"):
            self.verify()

    def test_rejects_table_reference_from_another_body(self):
        struct.pack_into("<I", self.module, 0x94, self.table.start)
        self.packed[0x94] = PackedRelocation(3, 0x94)
        with self.assertRaisesRegex(ValueError, "also addressed"):
            self.verify()

    def test_rejects_unowned_object_read_only_data(self):
        self.object["sections"].append({"index": 3, "name": ".rdata", "type": 1, "flags": 2, "size": 8})
        with self.assertRaisesRegex(ValueError, "one read-only table"):
            self.verify()

    def test_requires_a_table_at_every_placement(self):
        other = dict(self.body, module="LEVEL_02.REL")
        ends = {self.body["module"]: 0x98, other["module"]: 0x98}
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "switch_tables.tsv"
            path.write_text("module\toffset\ttable_start\ttable_size\tsection\n"
                            "LEVEL_01.REL\t0x80\t0xA0\t8\t.rodata\n", encoding="utf-8")
            with self.assertRaisesRegex(ValueError, "incomplete level switch-table coverage"):
                read_switch_tables(path, [self.body, other], ends)


class FloatLiteralTests(unittest.TestCase):
    """The one-word constant that a compiler puts into .rodata, such as -0.0f."""

    LUI, LWC1, LW, JR = 0x3C020000, 0xC4400000, 0x8C420000, 0x03E00008
    MINUS_ZERO = struct.pack("<I", 0x80000000)

    def setUp(self):
        self.body = {"module": "LEVEL_01.REL", "offset": 0x80, "size": 24,
                     "source": "src/levels/shared/LEVEL_01_000080.c"}
        self.table = SwitchTable(0xA0, 4, ".rodata")
        self.module = bytearray(0xC0)
        header = list(HEADER.unpack_from(self.module))
        header[1] = len(self.module)
        HEADER.pack_into(self.module, 0, *header)
        struct.pack_into("<6I", self.module, 0x80, self.LUI, self.LWC1 | 0xA0, self.LUI, self.LWC1 | 0xA0,
                         self.JR, 0)
        self.module[0xA0:0xA4] = self.MINUS_ZERO
        self.packed = {0x80: PackedRelocation(1, 0x80, 0x84), 0x84: PackedRelocation(0, 0x84),
                       0x88: PackedRelocation(1, 0x88, 0x8C), 0x8C: PackedRelocation(0, 0x8C)}
        self.object = {
            "sections": [{"index": 1, "name": ".text", "type": 1, "flags": 6, "size": 24},
                         {"index": 2, "name": ".rodata", "type": 1, "flags": 2, "size": 4,
                          "contents": self.MINUS_ZERO, "relocs": {}}],
            "symbols": [{"name": "func_000080", "value": 0, "size": 24, "type": 2, "shndx": 1},
                        {"name": "", "value": 0, "size": 0, "type": 3, "shndx": 2}],
            "relocs": [{"offset": 0, "type": 5, "sym": 1}, {"offset": 4, "type": 6, "sym": 1},
                       {"offset": 8, "type": 5, "sym": 1}, {"offset": 12, "type": 6, "sym": 1}],
        }

    def verify(self, named=()):
        verify_switch_table(self.body, self.table, self.object, self.module, self.packed, set(named))

    def refuse(self, message, named=()):
        with self.assertRaisesRegex(ValueError, message):
            self.verify(named)

    def test_the_retail_word_at_the_retail_address_is_accepted(self):
        self.verify()

    def test_another_value_is_refused(self):
        self.object["sections"][1]["contents"] = struct.pack("<f", 1.0)
        self.refuse("differs from the retail word")

    def test_another_address_is_refused(self):
        self.module[0xA4:0xA8] = self.MINUS_ZERO  # the same value, but retail loads the other word
        self.table = self.table._replace(start=0xA4)
        self.refuse("does not load the float literal from this address")

    def test_each_load_uses_the_literal(self):
        struct.pack_into("<I", self.module, 0x8C, self.LWC1 | 0xA4)
        self.refuse("does not load the float literal from this address")

    def test_a_word_that_is_not_loaded_as_a_float_is_refused(self):
        struct.pack_into("<I", self.module, 0x8C, self.LW | 0xA0)
        self.refuse("does not load the float literal from this address")

    def test_a_word_that_holds_an_address_is_refused(self):
        self.packed[0xA0] = PackedRelocation(3, 0xA0)
        self.refuse("holds a value, not an address")
        del self.packed[0xA0]
        self.refuse("holds a value, not an address", named=(0xA0,))
        self.object["sections"][1]["relocs"][0] = 2, 1
        self.refuse("holds a value, not an address")

    def test_two_words_are_still_a_switch_table(self):
        self.table = self.table._replace(size=8)
        self.object["sections"][1]["size"] = 8
        self.object["sections"][1]["contents"] = self.MINUS_ZERO * 2
        self.module[0xA4:0xA8] = self.MINUS_ZERO
        self.object["relocs"] = self.object["relocs"][:2]
        self.refuse("invalid alignment between level switch tables")

    def test_a_literal_of_another_body_is_refused(self):
        self.module += bytes(0x40)
        struct.pack_into("<2I", self.module, 0xC0, self.LUI, self.LWC1 | 0xA0)
        header = list(HEADER.unpack_from(self.module))
        header[1] = len(self.module)
        HEADER.pack_into(self.module, 0, *header)
        self.packed[0xC0] = PackedRelocation(1, 0xC0, 0xC4)
        self.refuse("also addressed by another body")

    def test_the_catalogue_takes_a_literal_and_no_shorter_section(self):
        ends = {self.body["module"]: 0x98}
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "switch_tables.tsv"
            head = "module\toffset\ttable_start\ttable_size\tsection\n"
            path.write_text(head + "LEVEL_01.REL\t0x80\t0xA0\t4\t.rodata\n", encoding="utf-8")
            self.assertEqual(read_switch_tables(path, [self.body], ends),
                             {("LEVEL_01.REL", 0x80): self.table})
            path.write_text(head + "LEVEL_01.REL\t0x80\t0xA0\t0\t.rodata\n", encoding="utf-8")
            with self.assertRaisesRegex(ValueError, "invalid level switch-table placement"):
                read_switch_tables(path, [self.body], ends)


if __name__ == "__main__":
    unittest.main()
