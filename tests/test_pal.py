"""European placement, linking, ownership and accounting checks without a disc."""
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))

import carry
import pal_boot_gate
import pal_level_gate as gate
import pal_program_gate as program
import pal_progress
from level_absolute_symbols import AbsoluteSymbol, AbsoluteSymbols


class EuropeanTests(unittest.TestCase):
    def test_runs_end_at_last_point(self):
        points = {1000: 1056, 1100: 1156, 1150: 1210}
        table = gate.Addresses(carry.runs(points))
        self.assertEqual(table(1050), 1106)
        for value in (999, 1101, 1151):
            with self.assertRaises(ValueError):
                table(value)
        with self.assertRaises(ValueError):
            gate.Addresses([(200, 300, 205), (300, 400, 306)])

    def test_short_repeat_cannot_steal_another_body(self):
        code = bytes(128) + b"A" * 32 + b"B" * 8 + b"C" * 32
        other = bytes(128) + b"A" * 32 + b"C" * 32 + b"B" * 8
        placements = list(carry.locate(code, other, [(128, 32, "a"), (160, 8, "b"), (168, 32, "c")]))
        self.assertEqual([(s, at) for _, _, s, at, _ in placements], [("a", 128), ("c", 160)])

    def test_twins_are_placed_in_order_by_their_addresses(self):
        # Two equal bodies and a European third one between them; each refers to its own word.
        code = b"L" * 8
        us = bytes(128) + b"A" * 8 + code * 2 + b"B" * 8
        pal = bytes(128) + b"A" * 8 + code * 3 + b"B" * 8
        bodies = [(128, 8, "a"), (136, 8, "one"), (144, 8, "two"), (152, 8, "b")]
        old = {136: (1, 4096), 144: (1, 4112)}
        new = {136: (1, 5096), 144: (1, 5104), 152: (1, 5112)}
        taken = {128: (128, 8), 152: (160, 8)}
        points = {4096: 5096, 4112: 5112}
        self.assertEqual(list(carry.fill(us, pal, old, new, bodies, taken, points)),
                         [(136, 8, 136), (144, 8, 152)])
        # Code that a reviewed European placement owns is not offered.
        taken[~136] = (136, 8)
        self.assertEqual([at for _, _, at in carry.fill(us, pal, old, new, bodies, taken, points)],
                         [144, 152])

    def test_original_assembly_may_only_move(self):
        lui, load, jal = 0x3C020020, 0x8C437A20, 0x0C0022BE
        words = lambda *w: b"".join(program.struct.pack("<I", x) for x in w)
        usa = words(lui, load, jal, 0x24050007)
        self.assertTrue(pal_progress.only_addresses_differ(
            usa, words(lui + 1, load + 8, jal + 9, 0x24050007)))
        for other in (words(lui, load, jal, 0x24050008), words(lui + 0x10000, load, jal, 0x24050007),
                      words(lui, load, 0x080022BE, 0x24050007)):
            self.assertFalse(pal_progress.only_addresses_differ(usa, other))

    def test_size_symbols_follow_the_measured_object(self):
        name = "D_00032880_size"
        entry = AbsoluteSymbol(name, 0x1E550, 0x32880, (0x1C8, 0x1D0))
        table = {("FRONTEND.REL", "x.c"): AbsoluteSymbols((entry,))}
        found = gate.variant_sizes("FRONTEND.REL", "x.c", table, {"D_00032880": 0x339B0}, None)
        self.assertEqual((found.entries[0].object, found.entries[0].value), (0x339B0, 0x1E550))
        self.assertIsNone(gate.variant_sizes("LEVEL_01.REL", "x.c", table, {}, None))
        obj = {"symbols": [{"name": name, "shndx": 0, "bind": 1}]}
        row = {"module": "FRONTEND.REL", "original": None}
        self.assertEqual(gate.variant_mapping(row, obj, {}, {}, None, {}, {}, sizes={name: 1}), {name: 1})

    def test_addend_refers_to_moved_target(self):
        obj = {"symbols": [{"name": "D_00001000"}], "relocs": [{"offset": 4, "sym": 0}]}
        table = gate.Addresses([(4096, 4096, 4100), (4200, 4200, 4400)])
        result = gate.translate({"offset": 128}, obj, {"D_00001000": 4096},
                                table, {132: (1, 4200)}, {}, {}, {})
        self.assertEqual(result["D_00001000"], 4296)

    def test_variant_needs_an_explicit_cross_module_binding(self):
        name = "func_PAL_FE_009378"
        obj = {"symbols": [{"name": name, "shndx": 0, "bind": 1}]}
        row = {"module": "LEVEL_01.REL", "original": None}
        with self.assertRaises(ValueError):
            gate.variant_mapping(row, obj, {}, {}, None, {}, {})
        row["local"] = {name: 0xA4760}
        self.assertEqual(gate.variant_mapping(row, obj, {}, {}, None, {}, {}), row["local"])
        with self.assertRaises(ValueError):
            gate.variant_mapping(row, obj, {name: 0}, {}, None, {}, {})

    def test_boot_names_are_mapped_once(self):
        self.assertEqual(pal_boot_gate.resolve("x", {"x": 1}, {1: 7}), 7)
        self.assertEqual(pal_boot_gate.resolve("func_PAL_00000100", {}, {}), 256)
        with self.assertRaises(ValueError):
            pal_boot_gate.resolve("x", {}, {})

    def test_complete_bytes_and_ownership(self):
        image = b"12345678"
        self.assertEqual(program.rebuild(image, 2, b"xx56", [(2, b"34")], {(2, 2)}), image)
        for pieces in ([], [(2, b"34"), (3, b"4")], [(2, b"35")]):
            with self.assertRaises(ValueError):
                program.rebuild(image, 2, b"3456", pieces, {(2, 2)})

    def test_section_hash_does_not_excuse_truncation(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "section"
            path.write_bytes(program.struct.pack("<II", 128, 8) + b"test")
            with self.assertRaises(ValueError):
                program.read_linked(path, {"sha256": program.digest(path), "sections": 1})

    def test_internal_labels_do_not_split_accepted_code(self):
        rows = list(pal_progress.gaps(128, 168, {136: (16, "sample.c")}, {136, 144, 160}, []))
        self.assertEqual(rows, [(128, 136, "", False), (136, 152, "sample.c", True),
                                (152, 160, "", False), (160, 168, "", True)])

    def test_source_digest_does_not_depend_on_the_system(self):
        files = {"src/pal/levels/shared/a.c": "1", "src/pal/levels/HUD/b.c": "2"}
        text = b"src/pal/levels/HUD/b.c 2\nsrc/pal/levels/shared/a.c 1\n"
        self.assertEqual(pal_progress.tree_digest(files), pal_progress.gate.sha(text))

    def test_assembly_receipt_has_no_c_credit(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "programs.json").write_text('{"status":"assembly"}')
            with self.assertRaises(ValueError):
                pal_progress.verify(root, {}, {})
