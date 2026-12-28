"""Synthetic section, relocation and identity tests. No disc or compiler needed."""
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import data_places as dp  # noqa: E402


def module(n, data=b"............", version="us"):
    return dp.Program(version, f"LEVEL_{n:02d}.REL", [(".data", 0, len(data))], data)


class DataTests(unittest.TestCase):
    def test_table_is_an_exact_partition(self):
        bounds = {"one": [(".data", 4, 9), (".rodata", 12, 14)]}
        rows = [dp.HEADER, "one\t0x4\t5\tfirst", "one\t0xc\t2\tlast"]
        dp.validate(rows, bounds)
        for bad in (rows[:-1], rows + rows[1:], rows[::-1],
                    *([*rows[:-1], "one\t" + r] for r in
                      ("0xb\t3\tlast", "0xd\t1\tlast", "0xc\t0\tlast",
                       "0xc\t3\tlast", "0xc\t2\tfirst"))):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                dp.validate(bad, bounds)

    def test_tail_precedes_name_pool(self):
        data = b"abc" + bytes(253) + b"symbols"
        self.assertEqual(dp.bss_start(data, 256, {0: (1, 128)}), 128)
        for fields in ({}, {0: (1, 132)}, {128: (3, 128)}):
            with self.assertRaises(ValueError):
                dp.bss_start(data, 256, fields)

    def test_declarations(self):
        items = dp.evidence("""
            /* extern int spurious; */
            #define GLOBAL store
            typedef struct { char flag; int n; } Record;
            extern Record GLOBAL[2];
            extern const int *a, b[4];
            extern unsigned char alias[] __asm__("raw");
            extern void (*callback)(int);
            extern struct Foo { float x; } *ptr;
            extern int call(int x, int y);
        """)
        self.assertEqual(set(items), {"store", "a", "b", "raw", "callback", "ptr"})
        self.assertEqual(items["store"], ("Record[2]", 16, True))
        self.assertEqual(items["a"], ("const int *", 4, False))
        self.assertEqual(items["b"], ("const int[4]", 16, True))
        self.assertEqual(items["raw"], ("unsigned char[]", None, True))
        self.assertEqual(items["callback"][1], 4)
        self.assertEqual(items["ptr"][1], 4)

    def test_extent_requires_agreement(self):
        p = module(1)
        p.declare(0, "a.c", "item", ("int[2]", 8, True))
        p.mark(4)
        p.split()
        self.assertEqual(p.blocks, {0: 8, 8: 12})
        p.declare(0, "b.c", "item", ("int", 4, False))
        p.split()
        self.assertEqual(p.blocks, {0: 4, 4: 12})

    def test_strings_alignment_and_switch(self):
        p = module(1, b"abcd\0\0\0\0" + bytes(16))
        p.mark(8)
        p.declare(8, "a.c", "item", ("int", 4, False))
        p.mark(16)
        p.fixed[16] = 8
        p.mark(20)
        p.split()
        self.assertEqual(p.blocks, {0: 5, 5: 8, 8: 12, 12: 16, 16: 24})

    def test_proven_size_before_unreferenced_data(self):
        p = module(1)
        p.fixed[0] = 4
        p.split()
        self.assertEqual(p.blocks, {0: 4, 4: 12})

    def test_shared_source_does_not_require_equal_content(self):
        a, b = module(3), module(1, b"another size and content")
        for p in (a, b):
            p.declare(0, "test.c", "object", ("int[]", None, True))
            p.split()
        labels = dp.identify([a, b])
        self.assertEqual(set(labels.values()), {"D_L01_00000000"})

    def test_different_neighbours_do_not_unite(self):
        a, b = module(1), module(2, b"....abcd....")
        for p in (a, b):
            p.mark(0, ("source", "x", "first"))
            p.mark(4)
            p.mark(8, ("source", "x", "last"))
            p.split()
        labels = dp.identify([a, b])
        self.assertNotEqual(labels[a.key, 4], labels[b.key, 4])

    def test_base_plus_offset(self):
        fields = {20: (1, 108), 40: (1, 128)}
        sites = [(4, 5, 0), (24, 5, 0)]
        value = dp.translate_base(100, sites, 16, fields, {108: 208, 128: 228}.__getitem__)
        self.assertEqual(value, 200)
        with self.assertRaises(ValueError):
            dp.translate_base(100, sites, 16, fields, {108: 208, 128: 232}.__getitem__)

    def test_relocation_addend(self):
        packed = {0: dp.rel.PackedRelocation(1, 0, 4), 4: dp.rel.PackedRelocation(0, 4)}
        data = b"\1\0\0\0\0\x80\0\0"
        sites = [(0, 5, 0), (4, 6, -4)]
        dp.check_sites(data, 0, sites, 32772, packed)
        for wrong in (32768, 98308):
            with self.assertRaises(ValueError):
                dp.check_sites(data, 0, sites, wrong, packed)

    def test_conflict_is_not_transitive(self):
        groups = dp.Groups()
        groups.join(("one", 1), ("two", 2), "source")
        groups.join(("two", 2), ("one", 4), "twin")
        self.assertEqual(groups.conflicts["twin"], 1)
        self.assertNotEqual(groups.find(("one", 1)), groups.find(("one", 4)))

    def test_equal_neighbours_need_both_anchors(self):
        a, b, c = module(1), module(2), module(3)
        for p in (a, b, c):
            p.mark(0, ("source", "f", "first"))
            p.mark(4)
            p.mark(8, ("source", "f", "other" if p is c else "last"))
            p.split()
        labels = dp.identify([b, c, a])
        self.assertEqual(labels[b.key, 4], "D_L01_00000004")
        self.assertNotEqual(labels[b.key, 4], labels[c.key, 4])

    def test_ambiguous_twins_and_pal_names(self):
        p, q = module(1), module(2, version="pal")
        p.mark(0, ("twin", 1))
        p.mark(4, ("twin", 1))
        q.mark(0, ("twin", 1))
        for item in (p, q):
            item.split()
        labels = dp.identify([p, q])
        self.assertEqual(labels[q.key, 0], "D_PAL_L02_00000000")
        self.assertEqual(len(set(labels.values())), 3)


class JoinTests(unittest.TestCase):
    def setUp(self):
        self.scope = {"one": [(".data", 0, 9)], "two": [(".data", 8, 12)]}
        self.rows = [dp.HEADER, "one\t0x00000000\t2\ta", "one\t0x00000002\t3\tb",
                     "one\t0x00000005\t4\tc", "two\t0x00000008\t4\ta"]

    def apply(self, joins, rows=None):
        inputs = {"table": (self.rows if rows is None else rows, self.scope)}
        return dp.join_tables(inputs, joins)["table"].splitlines()

    def test_replay_chain_and_remove_without_objects(self):
        joins = dp.read_joins([dp.JOIN_HEADER, "b\tc\tindexed field", "a\tb\tarray stride"])
        result = self.apply(joins)
        self.assertEqual(result, [dp.HEADER, "one\t0x00000000\t9\ta",
                                  "# interior\t0x00000002:b\t0x00000005:c", self.rows[-1]])
        self.assertEqual(self.apply(joins, result), result)
        self.assertEqual(self.apply(set(), result), self.rows)
        with self.assertRaisesRegex(ValueError, "not adjacent"):
            self.apply({("a", "c")}, result)
        result[2] = "# interior\t0x00000009:b"
        with self.assertRaisesRegex(ValueError, "invalid interior"):
            self.apply(joins, result)

    def test_alternative_successors_and_conflicting_program(self):
        other = [dp.HEADER, "pal\t0x0\t1\ta", "pal\t0x1\t1\td", "pal\t0x2\t1\tb"]
        inputs = {"us": (self.rows, self.scope),
                  "pal": (other, {"pal": [(".data", 0, 3)]})}
        with self.assertRaisesRegex(ValueError, "pal: a and b are not adjacent"):
            dp.join_tables(inputs, {("a", "b")})
        other[-1] = "pal\t0x2\t1\te"
        outputs = dp.join_tables(inputs, {("a", "b"), ("a", "d")})
        self.assertIn("pal\t0x00000000\t2\ta", outputs["pal"])
        self.assertIn("one\t0x00000000\t5\ta", outputs["us"])
        with self.assertRaisesRegex(ValueError, "no program"):
            dp.join_tables(inputs, {("b", "d")})

    def test_separate_sections_and_invalid_rules(self):
        self.scope["one"] = [(".data", 0, 2), (".rodata", 2, 9)]
        with self.assertRaisesRegex(ValueError, "not adjacent"):
            self.apply({("a", "b")})
        for row in ("a\tb", "a\tb\t", "a\tb\tstride 4", "a\tb\tword", "a\ta\tself", "a\t?\tword"):
            with self.subTest(row=row), self.assertRaises(ValueError):
                dp.read_joins([dp.JOIN_HEADER, "a\tb\tword", row])

    def test_cut_before_join_and_replay(self):
        cuts = dp.read_cuts([dp.CUT_HEADER, "-\tb\t2\ttail\trecord end",
                             "tail\tc\t0\tother\tdistinct continuation"])
        inputs = {"table": (self.rows, self.scope)}
        result = dp.join_tables(inputs, {("a", "b")}, cuts)["table"].splitlines()
        self.assertIn("one\t0x00000000\t4\ta", result)
        self.assertIn("one\t0x00000004\t1\ttail", result)
        self.assertIn("one\t0x00000005\t4\tother", result)
        replay = {"table": (result, self.scope)}
        self.assertEqual(dp.join_tables(replay, {("a", "b")}, cuts)["table"].splitlines(), result)
        for row in ("-\tb\t4\td", "-\tb\t2\tc", "-\tf\t2\td"):
            with self.subTest(row=row), self.assertRaises(ValueError):
                dp.join_tables(inputs, set(), dp.read_cuts([dp.CUT_HEADER, row + "\trecord end"]))
        with self.assertRaisesRegex(ValueError, "invalid cut"):
            dp.join_tables(replay, set(), {("-", "b"): (2, "incorrect")})

    def test_invalid_cuts(self):
        for row in ("-\ta\t0\tb", "a\tb\t1\tc", "-\ta\t1\ta", "-\ta\t-1\tb", "-\ta"):
            with self.subTest(row=row), self.assertRaises(ValueError):
                dp.read_cuts([dp.CUT_HEADER, row + "\trecord end"])

    def test_context_only_changes_the_selected_occurrence(self):
        rows = self.rows[:-1] + ["two\t0x00000008\t2\tx", "two\t0x0000000A\t2\tb"]
        inputs = {"table": (rows, self.scope)}
        cuts = dp.read_cuts([dp.CUT_HEADER, "a\tb\t0\td\tmenu continuation"])
        result = dp.join_tables(inputs, {("a", "d")}, cuts)["table"].splitlines()
        self.assertIn("one\t0x00000000\t5\ta", result)
        self.assertEqual(result[-1], rows[-1])
        with self.assertRaisesRegex(ValueError, "unused cut"):
            dp.join_tables(inputs, set(), {("b", "x"): (0, "d")})
        with self.assertRaisesRegex(ValueError, "ambiguous"):
            dp.join_tables(inputs, set(), {("a", "b"): (0, "d"), ("a", "c"): (0, "d")})

    def test_check_detects_stale_joins_without_private_inputs(self):
        with tempfile.TemporaryDirectory() as directory:
            config = Path(directory)
            table = config / "data_blocks.tsv"
            table.write_text("\n".join(self.rows) + "\n")
            rules = config / "data_joins.tsv"
            (config / "data_cuts.tsv").write_text(dp.CUT_HEADER + "\n")
            rules.write_text(dp.JOIN_HEADER + "\na\tb\tindexed field\n")
            self.enterContext(patch.object(dp, "CONFIG", config))
            self.enterContext(patch.object(dp, "tables", return_value=[(table, self.scope)]))
            with patch.object(sys, "argv", ["data_places.py", "--check"]):
                with self.assertRaisesRegex(ValueError, "stale"):
                    dp.main()
            with patch.object(sys, "argv", ["data_places.py", "--join"]):
                dp.main()
            joined = table.read_text()
            self.assertIn("one\t0x00000000\t5\ta", joined)
            with patch.object(sys, "argv", ["data_places.py", "--check"]):
                dp.main()
                rules.write_text(dp.JOIN_HEADER + "\n")
                with self.assertRaisesRegex(ValueError, "stale"):
                    dp.main()
                self.assertEqual(table.read_text(), joined)


class SharingTests(unittest.TestCase):
    def test_subsequence_repeats(self):
        pairs = dp.subsequence("ABACD", "AABC")
        self.assertEqual(len(pairs), 3)
        self.assertTrue(all("ABACD"[i] == "AABC"[j] for i, j in pairs))
        self.assertTrue(all(i < k and j < l for (i, j), (k, l) in dp.pairwise(pairs)))

    def test_insertion_and_short_gap(self):
        x = module(1, b"headabcdefgh" + bytes(8) + b"tinyijklmnoplast")
        y = module(2, b"headmore" + x.data[4:])
        for p, delta in ((x, 0), (y, 4)):
            p.mark(0, ("source", "first"))
            p.mark(4)
            p.starts.update(i + delta for i in (4, 12, 20, 24))
            p.mark(32 + delta, ("source", "last"))
            p.split()
        labels = dp.identify([x, y])
        for i in (4, 12, 20, 24):
            self.assertEqual(labels[x.key, i], labels[y.key, i+4])
        self.assertNotEqual(labels[x.key, 4], labels[y.key, 4])

    def test_open_edge_needs_a_distinctive_run(self):
        data = b"abcdefghijklmnopextra"
        x = module(3, data)
        y = dp.Program("pal", dp.BOOT["pal"], [(".rodata", 80, 101)], data, 80)
        for p in (x, y):
            p.starts.update([p.base+8, p.base+16])
            p.split()
        labels = dp.identify([y, x])
        self.assertEqual(labels[y.key, 80], "D_L03_00000000")
        self.assertEqual(labels[y.key, 88], labels[x.key, 8])
        self.assertNotEqual(labels[y.key, 96], labels[x.key, 16])

    def test_refine_preserves_fixed_object(self):
        x, y, z = [module(n, b"abcdefghijklmnop") for n in (1, 2, 3)]
        x.mark(4)
        z.fixed[0] = 12
        for p in (x, y, z):
            p.mark(0, ("source", "first"))
            p.mark(12, ("source", "last"))
            p.split()
        labels = dp.identify([x, y, z])
        self.assertEqual(x.blocks, y.blocks)
        self.assertEqual(labels[y.key, 4], labels[x.key, 4])
        self.assertNotIn(4, z.blocks)

    def test_pointer_chain_reaches_fixed_point(self):
        x = module(1, b"11112222xxxx")
        y = module(2, b"33334444yyyy")
        for p in (x, y):
            p.mark(4)
            p.mark(8, ("source", "table"))
            p.targets = {8: 4, 4: 0}
            p.split()
        labels = dp.identify([x, y])
        self.assertEqual(labels[x.key, 0], labels[y.key, 0])
        self.assertEqual(labels[x.key, 4], labels[y.key, 4])

    def test_split_key_pointer_records_with_insertion(self):
        def table(n, keys):
            data = b"head" + b"".join(bytes([k])*4 + b"...." for k in keys) + b"last"
            p = module(n, data)
            p.mark(0, ("source", "first"))
            p.mark(len(data)-4, ("source", "last"))
            p.starts.update(range(4, len(data)-4, 4))
            p.targets = {8*i: 0 for i in range(1, len(keys)+1)}
            p.split()
            return p

        x, y = table(1, [1, 2, 3]), table(2, [1, 4, 2, 3])
        labels = dp.identify([x, y])
        for offset in (12, 16, 20, 24):
            self.assertEqual(labels[x.key, offset], labels[y.key, offset+8])
        self.assertNotEqual(labels[x.key, 12], labels[y.key, 12])

    def test_unbounded_padding_and_single_constant(self):
        x, y = [module(n, b"abcdefgh" + bytes(12)) for n in (1, 2)]
        for p in (x, y):
            p.mark(8)
            p.mark(16)
            p.split()
        labels = dp.identify([x, y])
        self.assertEqual(len(set(labels.values())), 6)

    def test_relocation_conflict_rejects_whole_table(self):
        x, y = module(1, b"."*24), module(2, b"."*24)
        for p in (x, y):
            p.mark(0, ("source", "first"))
            p.mark(4)
            p.mark(12, ("source", "last"))
            p.starts.update([16, 20])
            p.split()
        x.targets = {4: 16, 8: 16}
        y.targets = {4: 16, 8: 20}
        labels = dp.identify([x, y])
        self.assertNotEqual(labels[x.key, 4], labels[y.key, 4])
        self.assertNotEqual(labels[x.key, 16], labels[y.key, 16])

    def test_equal_code_shapes_do_not_override_aliases(self):
        x, y = [dp.Program("us", f"LEVEL_{n:02}.REL", [(".data", 32, 48)], bytes(48))
                for n in (1, 2)]
        for p in (x, y):
            p.code = {4: (8, b"same"), 12: (8, b"same")}
            p.mark(32, ("source", "first"))
            p.mark(36)
            p.mark(44, ("source", "last"))
            p.split()
        x.targets = {36: 4, 40: 4}
        y.targets = {36: 4, 40: 12}
        labels = dp.identify([x, y])
        self.assertNotEqual(labels[x.key, 36], labels[y.key, 36])

    def test_indirect_conflict_rolls_back_outer_table(self):
        x, y = module(1, bytes(28)), module(2, bytes(28))
        for p in (x, y):
            p.mark(0, ("source", "first"))
            p.mark(4)
            p.mark(12, ("source", "last"))
            p.mark(16)
            p.mark(20, ("source", "shared"))
            p.mark(24)
            p.split()
            p.targets = {4: 16, 8: 4, 16: 20 if p is x else 24}
        labels = dp.identify([x, y])
        self.assertNotEqual(labels[x.key, 4], labels[y.key, 4])
        self.assertNotEqual(labels[x.key, 16], labels[y.key, 16])
        y.targets[16] = 20
        labels = dp.identify([x, y])
        self.assertEqual(labels[x.key, 4], labels[y.key, 4])
        self.assertEqual(labels[x.key, 16], labels[y.key, 16])

    def test_matching_prefix_with_different_alignment(self):
        x = module(1, bytes(range(1, 9)))
        y = module(2, x.data + bytes(4))
        z = module(3, x.data + b"more")
        for p in (x, y, z):
            p.mark(0, ("source", "first"))
            p.split()
        dp.identify([x, y, z])
        self.assertEqual(y.blocks, {0: 8, 8: 12})
        self.assertEqual(z.blocks, {0: 12})

    def test_different_sites_or_imports_stay_separate(self):
        x, y = module(1, bytes(16)), module(2, bytes(16))
        for p in (x, y):
            p.mark(0, ("source", "first"))
            p.mark(4)
            p.mark(12, ("source", "last"))
            p.split()
        x.targets[4], y.targets[8] = 0, 0
        labels = dp.identify([x, y])
        self.assertNotEqual(labels[x.key, 4], labels[y.key, 4])
        x.targets.clear()
        y.targets.clear()
        x.imports[4], y.imports[4] = (b"a", 0), (b"b", 0)
        labels = dp.identify([x, y])
        self.assertNotEqual(labels[x.key, 4], labels[y.key, 4])


if __name__ == "__main__":
    unittest.main()
