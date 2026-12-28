"""Disc-free checks of the data catalogue, declarations, layouts and measurements."""
import sys
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import data_in_c as d


class DataTests(unittest.TestCase):
    def setUp(self):
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.home = Path(directory.name)
        self.enterContext(patch.object(d, "ROOT", self.home))
        self.types, _ = d.layouts()
        self.a = d.Place("us", "LEVEL_01.REL", 128, 4)
        self.b = d.Place("pal", "LEVEL_02.REL", 256, 8)
        self.c = d.Place("us", "FRONTEND.REL", 132, 4)
        self.groups = {"D_one": [self.a, self.b], "D_two": [self.c]}
        self.data = {self.a: b"abc\0", self.b: b"letters\0", self.c: bytes(4)}
        self.uses = {"D_one": [("text", "a.c", "char[]")], "D_two": [("ptr", "f.c", "void *")]}
        self.enterContext(patch.object(d, "inputs", return_value=(self.data, self.uses)))
        self.enterContext(patch.object(d, "topic_map", return_value={"a.c": "menu"}))
        self.menu = self.home / "src/data/shared/menu.c"
        self.table = self.home / d.TABLE

    def edit(self, **changes):
        options = dict(command="set", labels=["D_one"], name=None, type=None, comment=None)
        d.edit(SimpleNamespace(**(options | changes)), self.groups, self.types)

    def test_split_set_rewrite_and_repeat(self):
        d.split(self.groups, self.types)
        self.assertIn("char D_one[]", self.menu.read_text())
        self.assertIn("u32 D_two[1] = {0}", (self.home / "src/data/frontend/unnamed.c").read_text())
        self.edit(name="messages", type="u8", comment="Menu messages.")
        d.split(self.groups, self.types)
        before = self.menu.read_text()
        self.assertIn("u8 messages[]", before)
        self.assertIn("Menu messages.", before)
        self.table.write_text(self.table.read_text().replace("messages", "titles"))
        self.edit(command="rewrite")
        self.assertEqual(self.menu.read_text(), before.replace("messages[]", "titles[]"))
        d.check(self.groups, self.types)

    def test_manual_edits_survive_split(self):
        d.split(self.groups, self.types)
        self.menu.write_text("/* Headings */\n" + self.menu.read_text().replace("char D_one", "s8 headings"))
        d.split(self.groups, self.types)
        self.assertIn("/* Headings */", self.menu.read_text())
        self.assertEqual(d.catalog()["D_one"].name, "headings")
        self.assertEqual(d.catalog()["D_one"].kind, "s8")
        self.table.write_text(self.table.read_text().replace("headings", "titles"))
        with self.assertRaisesRegex(ValueError, "conflicting"):
            d.split(self.groups, self.types)
        self.assertIn("headings", self.menu.read_text())

    def test_no_partial_edits(self):
        d.split(self.groups, self.types)
        before = self.table.read_bytes()
        for change in (dict(name="D_two"), dict(name="if"), dict(comment="word 0xFF"),
                       dict(comment="value 35"), dict(comment="*/"), dict(type="Bad"),
                       dict(name="same", labels=["D_one", "D_two"])):
            with self.assertRaises(ValueError):
                self.edit(**change)
        self.assertEqual(self.table.read_bytes(), before)

    def test_reject_unsupported_source_or_extent(self):
        d.split(self.groups, self.types)
        original = self.menu.read_text()
        for text in (original.replace("[]", "[9]"), original.replace("D_one.inc", "D_other.inc"),
                     original * 2, "/* 42 */\n" + original, original + "int x = 3;",
                     original.replace('#include "data_inc/D_one.inc"', "0xAB")):
            self.menu.write_text(text)
            with self.assertRaises(ValueError):
                d.check(self.groups, self.types)

    def test_type_must_fit_all_places(self):
        self.data[self.b] = b"\xff" * 8
        self.assertEqual(d.infer([self.a, self.b], [("v", "", "float")], self.data, self.types), "u32")
        p = self.b._replace(offset=257)
        self.assertEqual(d.infer([p], [("v", "", "int *")], {p: b"\xff" * 8}, self.types), "u8")
        self.assertEqual(self.types["f32"].literal(b"\0\0\0\x80", 0), "-0.0f")
        self.assertEqual(self.types["s32"].literal(b"\0\0\0\x80", 0), "0x80000000")

    def test_nested_layout_padding_and_pointers(self):
        d.save(self.home / "include/data/a.h", "typedef struct { Pair pairs[2]; void *next; } Group;")
        d.save(self.home / "include/data/b.h", "typedef struct Pair { u8 tag; short n; } Pair;")
        types, text = d.layouts()
        g = types["Group"]
        self.assertLess(text.index("struct Pair"), text.index("Pair pairs"))
        self.assertEqual((g.size, g.align), (12, 4))
        self.assertEqual(g.literal(bytes(12), 0), "{{{0, 0}, {0, 0}}, (void *)0x0U}")
        p = self.a._replace(size=12)
        self.assertTrue(g.fits(p, bytes(12)))
        self.assertFalse(g.fits(p, b"\0\1" + bytes(10)))
        self.assertFalse(g.fits(self.b, bytes(8)))

    def test_tables_reject_overlap_or_duplicate(self):
        for base in ("config", "config/versions/pal"):
            for part in ("boot", "levels"):
                d.save(self.home / base / part / "data_blocks.tsv", "# title\n")
        path = self.home / "config/levels/data_blocks.tsv"
        first = "LEVEL_01.REL\t0x80\t4\tD_one\n"
        d.save(path, first)
        self.assertEqual(d.placements(), {"D_one": [self.a]})
        for other in (first.replace("80", "84"), first.replace("one", "two")):
            d.save(path, first + other)
            with self.assertRaises(ValueError):
                d.placements()

    def test_object_requires_exact_size_and_content(self):
        block = d.Block("D_two", "u32", "src/data/frontend/unnamed.c", "count")
        definitions = {"D_two": d.declaration(block, [self.c], self.types, True)}
        with patch.object(d, "read_program", return_value=[(self.c, ".data", bytes(4))]), \
                patch.object(d.subprocess, "run"), patch.object(d, "compiled") as compiled:
            for value in (bytes(3), bytes(4), bytes(5), b"\0\0\1\0"):
                compiled.return_value = {"count": value}
                result = d.verify_program(self.c[:2], {self.c: "D_two"}, {"D_two": block},
                                          definitions, self.types, "", [["cpp"]])
                self.assertEqual(result[0][-1], 4 if value == bytes(4) else 0)

    def test_progress_is_separate_by_release(self):
        path = self.home / d.PROGRESS
        lines = "us\tboot\t.data\t8\t4\nus\tboot\t.rodata\t2\t1\npal\tboot\t.data\t6\t6\n"
        d.save(path, lines)
        self.assertEqual(d.by_program("us"), {"boot": d.measures(10, 5)})
        self.assertEqual(d.by_program("pal"), {"boot": d.measures(6, 6)})
        for wrong in (lines + lines, lines.replace("8\t4", "3\t4")):
            d.save(path, wrong)
            with self.assertRaises(ValueError):
                d.progress()

    def test_repeated_code_does_not_imply_repeated_data(self):
        base = self.a._replace(program="LEVEL_15.REL")
        copy = base._replace(program="LEVEL_21.REL")
        groups = {"D_one": [base, copy]}
        self.assertEqual(d.folder(base.program), d.folder(copy.program))
        self.data.update({base: bytes(4), copy: b"abc\0"})
        d.split(groups, self.types)
        self.assertFalse(d.check(groups, self.types)[2])

        def compare(key, places, blocks, definitions, types, preamble, commands, failed):
            if key == copy[:2]:
                failed.add("D_one")
            return [(*key, ".data", 4, 0 if failed else 4)]

        with patch.object(d, "compiler"), patch.object(d, "verify_program", side_effect=compare):
            with self.assertRaisesRegex(ValueError, "mismatch"):
                d.verify(SimpleNamespace(version="us", jobs=1), groups, self.types, "")
        self.assertEqual(d.progress(), {("us", base.program, ".data"): (4, 0)})

    def test_set_refuses_type_that_only_fits_one_placement(self):
        self.groups["D_one"][1] = other = self.b._replace(offset=258)
        self.data[other] = self.data[self.b]
        d.split(self.groups, self.types)
        with self.assertRaisesRegex(ValueError, "does not fit"):
            self.edit(type="u32")

    def test_check_progress_distinguishes_boot_sections(self):
        for version in ("us", "pal"):
            d.save(self.home / "config/versions" / version / "programs.tsv",
                   "boot\t.rodata\t80\t4\t1\thash\n")
        groups = {"D_one": [self.a._replace(program="SCUS_976.15")]}
        path = self.home / d.PROGRESS
        d.save(path, "us\tSCUS_976.15\t.rodata\t4\t4\n")
        d.check_progress(groups)
        d.save(path, "us\tSCUS_976.15\t.data\t4\t4\n")
        with self.assertRaisesRegex(ValueError, "coverage|cover"):
            d.check_progress(groups)
