"""Synthetic exit metadata must preserve the observed transfer, not invent a return."""
import struct
import sys
from pathlib import Path
import unittest
from types import SimpleNamespace

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from boot_witness_boundaries import (TEXT_START, catalogue_totals, render,
                                     terminal_kind, unnamed_alignment)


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
