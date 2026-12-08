"""Synthetic exit metadata must preserve the observed transfer, not invent a return."""
import struct
import sys
from pathlib import Path
import unittest
from types import SimpleNamespace

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from boot_witness_boundaries import (TEXT_START, atrac_callback_entries, catalogue_totals, qsort_callback_entries, render,
                                     terminal_kind, unnamed_alignment, verify_terminal_calls)
from boot_c_campaign import verify_terminal_jump_object, verify_terminal_object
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

    def test_shared_source_name_still_requires_boot_entry_and_interval(self):
        start = TEXT_START
        end, next_entry = start + 12, start + 16
        name = "shared_function"
        caller = next_entry + 8
        code = struct.pack("<4I", 0, 0x03E00008, 0, 0)
        owner = SimpleNamespace(name=name, start=start, end=next_entry, reviewed_return_bytes=None)
        self.assertTrue(unnamed_alignment(name, start, end, next_entry,
                                          {}, {start: [caller]}, {next_entry}, code, None,
                                          replacement=owner))
        self.assertFalse(unnamed_alignment(name, start, end, next_entry,
                                           {}, {start: [caller]}, {next_entry}, code, None))
        self.assertFalse(unnamed_alignment(name, start, end, next_entry,
                                           {}, {}, {next_entry}, code, None, replacement=owner))
        owner.end += 4
        self.assertFalse(unnamed_alignment(name, start, end, next_entry,
                                           {}, {start: [caller]}, {next_entry}, code, None,
                                           replacement=owner))

    def test_reviewed_return_extent_needs_closed_flow_and_unreferenced_zero_word(self):
        start = TEXT_START
        end, next_entry = start + 12, start + 16
        name = "reviewed_callee"
        caller = next_entry + 8
        code = struct.pack("<4I", 0, 0x03E00008, 0, 0)
        owner = SimpleNamespace(name=name, start=start, end=next_entry, reviewed_return_bytes=12)
        calls = {start: [caller]}
        self.assertTrue(unnamed_alignment(name, start, end, next_entry,
                                          {}, calls, set(), code, None, replacement=owner))
        self.assertFalse(unnamed_alignment(name, start, end, next_entry,
                                           {}, {}, set(), code, None, replacement=owner))
        self.assertFalse(unnamed_alignment(name, start, end, next_entry,
                                           {end: [caller]}, calls, set(), code, None, replacement=owner))
        self.assertFalse(unnamed_alignment(name, start, end, next_entry,
                                           {start + 4: [caller]}, calls, set(), code, None, replacement=owner))
        self.assertFalse(unnamed_alignment(name, start, end, next_entry,
                                           {}, calls, {end}, code, None, replacement=owner))
        nonzero = code[:12] + struct.pack("<I", 1)
        self.assertFalse(unnamed_alignment(name, start, end, next_entry,
                                           {}, calls, set(), nonzero, None, replacement=owner))
        owner.reviewed_return_bytes = 8
        self.assertFalse(unnamed_alignment(name, start, end, next_entry,
                                           {}, calls, set(), code, None, replacement=owner))

    def test_qsort_comparator_supplies_an_independent_unnamed_entry(self):
        start = TEXT_START
        end, next_entry = start + 12, start + 16
        qsort = start + 0x100
        high = (start + 0x8000) >> 16
        words = [0, 0x03E00008, 0, 0,
                 0x3C070000 | high, 0x03A0202D, 0x24050004,
                 0x24E70000 | (start & 0xFFFF), 0x0C000000 | (qsort >> 2), 0x24060008]
        code = struct.pack(f"<{len(words)}I", *words)
        call = start + 32
        registered = qsort_callback_entries(words, qsort, {})
        self.assertEqual(registered, {start: [call]})
        self.assertTrue(unnamed_alignment(f"func_{start:08X}", start, end, next_entry,
                                          {}, {}, {next_entry}, code, None, registered=registered))
        self.assertFalse(qsort_callback_entries(words, qsort + 4, {}))
        self.assertFalse(qsort_callback_entries(words, qsort, {call - 4: [start + 80]}))
        words[5] = 0x24070000
        self.assertFalse(qsort_callback_entries(words, qsort, {}))

    def test_atrac_registration_checks_arguments_callee_and_delay_slot(self):
        words = [0] * ((0x01E92308 - TEXT_START) // 4)
        registrations = (
            (0x01E92D78, 0x01E91B64, 0x01E91B78, 0x01E91B80, 10, 10,
             "snd_PlaySoundVolPanPMPB_CB", 0x01E94E70, (0x0000482D,), 0x0240582D),
            (0x01E92E60, 0x01E922AC, 0x01E922F0, 0x01E922FC, 22, 5,
             "snd_SoundIsStillPlaying_CB", 0x01E95028, (0xAE220074, 0x0220302D), 0x8E040000),
        )

        def place(address, word):
            words[(address - TEXT_START) // 4] = word

        targets = {}
        for entry, high, low, call, base, argument, callee, destination, setup, delay in registrations:
            targets[callee] = (destination, destination + 8)
            place(high, (15 << 26) | (base << 16) | ((entry + 0x8000) >> 16))
            place(low, (9 << 26) | (base << 21) | (argument << 16) | (entry & 0xFFFF))
            for index, word in enumerate(setup, start=1):
                place(low + 4 * index, word)
            place(call, (3 << 26) | (destination >> 2))
            place(call + 4, delay)

        self.assertEqual(atrac_callback_entries(words, targets, {}),
                         {0x01E92D78: [0x01E91B80], 0x01E92E60: [0x01E922FC]})
        self.assertEqual(atrac_callback_entries(words, targets, {0x01E91B7C: [TEXT_START]}),
                         {0x01E92E60: [0x01E922FC]})
        place(0x01E92300, 0)
        self.assertEqual(atrac_callback_entries(words, targets, {}),
                         {0x01E92D78: [0x01E91B80]})
        targets["snd_PlaySoundVolPanPMPB_CB"] = (0x01E94E74, 0x01E94E7C)
        self.assertEqual(atrac_callback_entries(words, targets, {}), {})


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

    def test_terminal_call_requires_a_named_final_call_and_no_return_path(self):
        target = TEXT_START + 0x40
        jal = (3 << 26) | (target >> 2)
        code = struct.pack("<3I", 0, jal, 0)
        end = TEXT_START + len(code)
        self.assertFalse(closed_return_body(code, TEXT_START, TEXT_START, end)["closed"])
        self.assertTrue(closed_return_body(code, TEXT_START, TEXT_START, end,
                                          terminal_target=target, terminal_call=True)["closed"])
        self.assertFalse(closed_return_body(code, TEXT_START, TEXT_START, end,
                                           terminal_target=target + 4, terminal_call=True)["closed"])
        branch = (4 << 26) | (4 << 21) | 3
        code = struct.pack("<6I", branch, 0, 0x03E00008, 0, jal, 0)
        self.assertFalse(closed_return_body(code, TEXT_START, TEXT_START, TEXT_START + len(code),
                                           terminal_target=target, terminal_call=True)["closed"])

    def test_terminal_call_chain_uses_the_verified_kernel_exit(self):
        code = struct.pack("<2I", 0x24030004, 0x0000000C)
        root = TEXT_START
        wrapper = root + 8
        abort = wrapper + 8
        bounds = {"_Exit": (root, root + len(code))}
        verify_terminal_calls(code, bounds, {wrapper: root, abort: wrapper}, {abort})
        with self.assertRaisesRegex(ValueError, "no verified nonreturn path"):
            verify_terminal_calls(code, bounds, {wrapper: abort, abort: wrapper}, {abort})
        with self.assertRaisesRegex(ValueError, "Exit syscall entry"):
            verify_terminal_calls(bytes(8), bounds, {wrapper: root}, {wrapper})

    def test_terminal_call_rejects_a_jump_to_the_same_symbol(self):
        owner = SimpleNamespace(name="source")
        symbol = {"name": "source", "value": 0, "size": 8, "bind": 1, "type": 2, "shndx": 1}
        obj = {"text": struct.pack("<2I", 3 << 26, 0),
               "symbols": [symbol, {**symbol, "name": "target", "shndx": 0}],
               "relocs": [{"type": 4, "offset": 0, "addend": 0, "sym": 1}]}
        verify_terminal_object(owner, obj, "target", 3)
        obj["text"] = struct.pack("<2I", 2 << 26, 0)
        with self.assertRaisesRegex(ValueError, "reviewed named relocation"):
            verify_terminal_object(owner, obj, "target", 3)
