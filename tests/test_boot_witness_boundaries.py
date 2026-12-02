"""Synthetic exit metadata must preserve the observed transfer, not invent a return."""
import struct
import sys
from pathlib import Path
import unittest
from types import SimpleNamespace

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from boot_witness_boundaries import (TEXT_START, catalogue_totals, render,
                                     terminal_kind, unnamed_alignment)
from boot_c_campaign import verify_terminal_jump_object
from level_called_boundaries import closed_return_body


class WitnessBoundariesTests(unittest.TestCase):
    def test_multiple_bodies_do_not_hide_an_uncatalogued_object(self):
        spans = [SimpleNamespace(start=0x1000, end=0x1020),
                 SimpleNamespace(start=0x2000, end=0x2010)]
        rows = [("first", 0x1000, 0x1008, 0x1010, "jr_ra"),
                ("second", 0x1010, 0x1020, 0x1020, "call")]
        totals = catalogue_totals(rows, spans)
        self.assertEqual(totals, {"objects": 2, "bodies": 2, "uncatalogued_object_spans": 1,
                                  "body_bytes": 24, "zero_padding_bytes": 8})

    def test_exit_classification_and_catalogue_serialization(self):
        cases = [(0x03E00008, "jr_ra"), (0x08000400, "jump"),
                 (0x0C000400, "call"), (0x03200008, "jr_reg"),
                 (0x0320F809, "call"), (0x03200009, "jr_reg"),
                 (0x0000000D, "break"), (0x0000000C, "syscall")]
        for word, kind in cases:
            with self.subTest(kind=kind, word=word):
                self.assertEqual(terminal_kind(word), kind)
                row = render([("synthetic", 0x1000, 0x1008, 0x1010, kind)]).splitlines()[-1]
                self.assertEqual(row.split('\t')[-1], kind)

    def test_non_transfer_cannot_claim_a_body_ending(self):
        with self.assertRaisesRegex(ValueError, "control transfer"):
            terminal_kind(0)

    def test_unnamed_return_requires_external_entry_and_adjacent_function(self):
        start = TEXT_START
        end, next_entry = start + 12, start + 16
        name = f"func_{start:08X}"
        caller = next_entry + 8
        code = struct.pack("<4I", 0, 0x03E00008, 0, 0)
        calls = {start: [caller]}
        labels = {next_entry}
        self.assertTrue(unnamed_alignment(name, start, end, next_entry,
                                          {}, calls, labels, code, None))
        self.assertFalse(unnamed_alignment(name, start, end, next_entry,
                                          {}, {start: [start]}, labels, code, None))
        self.assertFalse(unnamed_alignment(name, start, end, next_entry,
                                          {}, calls, set(), code, None))
        self.assertFalse(unnamed_alignment(name, start, end, next_entry,
                                          {start + 4: [caller]}, calls, labels, code, None))

    def test_terminal_jump_must_reach_reviewed_entry_at_end_of_body(self):
        target = TEXT_START + 0x40
        jump = (2 << 26) | (target >> 2)
        code = struct.pack("<3I", 0, jump, 0)
        end = TEXT_START + len(code)
        self.assertFalse(closed_return_body(code, TEXT_START, TEXT_START, end)["closed"])
        self.assertTrue(closed_return_body(code, TEXT_START, TEXT_START, end,
                                          terminal_target=target)["closed"])
        self.assertFalse(closed_return_body(code, TEXT_START, TEXT_START, end,
                                           terminal_target=target + 4)["closed"])
        self.assertFalse(closed_return_body(code + bytes(4), TEXT_START, TEXT_START, end + 4,
                                           terminal_target=target)["closed"])

    def test_terminal_jump_requires_object_relocation_to_the_reviewed_name(self):
        owner = SimpleNamespace(name="source", terminal_jump="target")
        symbol = {"name": "source", "value": 0, "size": 8, "bind": 1, "type": 2, "shndx": 1}
        obj = {"text": struct.pack("<2I", 2 << 26, 0),
               "symbols": [symbol, {**symbol, "name": "target", "shndx": 0}],
               "relocs": [{"type": 4, "offset": 0, "addend": 0, "sym": 1}]}
        verify_terminal_jump_object(owner, obj)
        obj["symbols"][1]["name"] = "other_target"
        with self.assertRaisesRegex(ValueError, "reviewed named relocation"):
            verify_terminal_jump_object(owner, obj)
