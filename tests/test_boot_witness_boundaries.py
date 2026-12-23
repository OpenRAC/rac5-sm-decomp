"""Synthetic exit metadata must preserve the observed transfer, not invent a return."""
import struct
import sys
from pathlib import Path
import unittest
from types import SimpleNamespace

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from boot_witness_boundaries import (TEXT_START, atrac_callback_entries, catalogue_totals,
                                     closes_frame, data_words, ends_before, keeps_frame,
                                     leaf_entries, qsort_callback_entries, recorded_entries,
                                     registered_callbacks, registered_extents, render,
                                     saved_receivers, sibling_entries, sibling_entry,
                                     switch_targets, terminal_kind, unnamed_alignment,
                                     verify_terminal_calls)
from boot_c_campaign import (never_returns_kind, verify_early_jumps_object, verify_never_returns_object,
                             verify_terminal_jump_object, verify_terminal_object)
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
                 (0x0320F809, "call"), (0x03200009, "jr_reg"), (0x1000FFF9, "loop"),
                 (0x0000000D, "break"), (0x0000000C, "syscall")]
        for word, kind in cases:
            with self.subTest(kind=kind, word=word):
                self.assertEqual(terminal_kind(word), kind)
                row = render([("synthetic", 0x1000, 0x1008, 0x1010, kind)]).splitlines()[-1]
                self.assertEqual(row.split('\t')[-1], kind)

    def test_non_transfer_cannot_claim_a_body_ending(self):
        for word in (0, 0x10000004, 0x1440FFFB):
            with self.subTest(word=word), self.assertRaisesRegex(ValueError, "control transfer"):
                terminal_kind(word)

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

    def test_recorded_entry_comes_from_a_data_word_or_a_formed_address(self):
        entry = TEXT_START + 0x20
        high, low = (entry + 0x8000) >> 16, entry & 0xFFFF
        table = 0x01EE0000
        interval = [(TEXT_START + 0x40, TEXT_START + 0x70)]

        def program(*code, before=(0x03E00008, 0)):
            words = [0] * 0x40
            words[6:8] = before
            words[16:16 + len(code)] = code
            return words
        formed = (0x3C020000 | high, 0x24450000 | low, 0x0C000000, 0)
        site = TEXT_START + 0x44
        self.assertEqual(recorded_entries(program(*formed), [], interval), {entry: [site]})
        self.assertEqual(recorded_entries(program(), [(table, entry)], interval), {entry: [table]})
        section = {"virtual_address": f"0x{table:08X}", "size": 10, "file_offset": 4}
        self.assertEqual(data_words(struct.pack("<4I", 0, 7, entry, 9), section), [(table, 7), (table + 4, entry)])
        # Something falls into the entry, an unaligned address, an address outside .text.
        self.assertFalse(recorded_entries(program(*formed, before=(0x24020001, 0)), [(table, entry)], interval))
        self.assertFalse(recorded_entries(program(formed[0], formed[1] + 4), [(table, entry + 4)], interval))
        self.assertFalse(recorded_entries(program(), [(table, table)], interval))
        # The recorded words of a removed function stand in front of the entry: the code before them decides.
        words = program(*formed, before=(0x27BD0020, 0))
        words[4:6] = 0x03E00008, 0x00001021
        leftover = {entry: TEXT_START + 0x18}
        self.assertFalse(recorded_entries(words, [], interval))
        self.assertEqual(recorded_entries(words, [], interval, leftover), {entry: [site]})
        self.assertFalse(recorded_entries(program(before=(0x27BD0020, 0)), [], interval, leftover))   # no address formed
        words[4] = 0x24020001                                                    # no return before them
        self.assertFalse(recorded_entries(words, [], interval, leftover))
        self.assertTrue(ends_before(program(before=(0x08000000, 0)), entry))
        self.assertFalse(ends_before(program(before=(0x10400002, 0)), entry))

    def test_formed_address_needs_the_same_upper_half_on_every_path(self):
        entry = TEXT_START + 0x20
        high, low = (entry + 0x8000) >> 16, entry & 0xFFFF
        load, form = 0x3C100000 | high, 0x26050000 | low          # lui s0, high; addiu a1, s0, low
        interval = [(TEXT_START + 0x40, TEXT_START + 0x80)]

        def found(*code):
            words = [0] * 0x40
            words[6] = 0x03E00008
            words[16:16 + len(code)] = code
            return entry in recorded_entries(words, [], interval)
        call = (0x0C000000 | TEXT_START >> 2, 0)
        self.assertTrue(found(load, *call, form))                  # a saved register survives a call
        self.assertFalse(found(load & ~(16 << 16) | 2 << 16, *call, form & ~(31 << 21) | 2 << 21))
        self.assertFalse(found(load, 0x02008021, form))            # written again
        self.assertTrue(found(load, 0x10800002, 0, 0, form))       # both paths carry the register
        self.assertFalse(found(0x10800002, 0, load, form))         # one path skips the lui
        self.assertTrue(found(0x54800002, load, load, form))       # the likely slot and the other path set it
        self.assertFalse(found(0x54800002, load, 0, form))
        self.assertFalse(found(load, 0x10000002, 0, 0x3C100000, 0x24040001, 0x1000FFFD, 0, form))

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

    def test_endless_loop_needs_closed_flow_without_a_return(self):
        end = TEXT_START + 24
        code = struct.pack("<6I", 0, 0x10800002, 0, 0, 0x1000FFFC, 0)
        self.assertTrue(closed_return_body(code, TEXT_START, TEXT_START, end, terminal="loop")["closed"])
        self.assertFalse(closed_return_body(code, TEXT_START, TEXT_START, end)["closed"])
        # A return, a branch out of the body and an unreached instruction are refused.
        for middle in ((0x10800002, 0, 0x03E00008), (0x10800008, 0, 0), (0x10000002, 0, 0x24020001)):
            changed = struct.pack("<6I", 0, *middle, 0x1000FFFC, 0)
            with self.subTest(middle=middle):
                self.assertFalse(closed_return_body(changed, TEXT_START, TEXT_START, end,
                                                    terminal="loop")["closed"])
        # The last branch has to stay inside the body.
        outside = code[:16] + struct.pack("<2I", 0x1000FFF0, 0)
        self.assertFalse(closed_return_body(outside, TEXT_START, TEXT_START, end, terminal="loop")["closed"])
        with self.assertRaisesRegex(ValueError, "second terminal"):
            closed_return_body(code, TEXT_START, TEXT_START, end, terminal="loop", terminal_target=end)

    def test_only_an_empty_word_before_an_aligned_target_counts_as_alignment(self):
        end = TEXT_START + 32
        code = (0x10000002, 0, 0, 0, 0x24020001, 0x1000FFFE, 0, 0)

        def flow(words, stop=end):
            return closed_return_body(struct.pack(f"<{len(words)}I", *words), TEXT_START, TEXT_START, stop)
        self.assertEqual(flow((0x10000002, 0, 0x24020001, 0x03E00008, 0), TEXT_START + 20)["alignment_words"], 0)
        self.assertEqual(flow((0, 0x10000002, 0, 0, 0x03E00008, 0), TEXT_START + 24)["alignment_words"], 1)
        self.assertEqual(flow((0x10000003, 0, 0, 0, 0x03E00008, 0), TEXT_START + 24)["alignment_words"], 1)
        self.assertEqual(flow(code)["alignment_words"], 0)

    def test_recorded_entry_reaches_code_behind_an_unconditional_branch(self):
        code = struct.pack("<6I", 0x10000003, 0, 0x24020001, 0, 0x1000FFFB, 0)
        end = TEXT_START + len(code)
        self.assertFalse(closed_return_body(code, TEXT_START, TEXT_START, end, terminal="loop")["closed"])
        self.assertTrue(closed_return_body(code, TEXT_START, TEXT_START, end, terminal="loop",
                                           entries=(TEXT_START + 8,))["closed"])
        for entry in (TEXT_START, end, TEXT_START + 6):
            with self.assertRaisesRegex(ValueError, "recorded entry"):
                closed_return_body(code, TEXT_START, TEXT_START, end, terminal="loop", entries=(entry,))

    def test_early_jump_is_closed_only_for_its_reviewed_target(self):
        first, last = TEXT_START + 0x100, TEXT_START + 0x200
        code = struct.pack("<6I", 0x10800003, 0, 2 << 26 | first >> 2, 0, 2 << 26 | last >> 2, 0)
        end = TEXT_START + len(code)

        def closed(**options):
            return closed_return_body(code, TEXT_START, TEXT_START, end, terminal_target=last, **options)["closed"]
        self.assertFalse(closed())
        self.assertTrue(closed(early_targets=(first,)))
        self.assertFalse(closed(early_targets=(first + 8,)))
        with self.assertRaisesRegex(ValueError, "inside the body"):
            closed(early_targets=(TEXT_START + 8,))
        self.assertFalse(closed_return_body(code, TEXT_START, TEXT_START, end, early_targets=(first,))["closed"])
        with self.assertRaisesRegex(ValueError, "terminal jump or a return"):
            closed_return_body(code, TEXT_START, TEXT_START, end, terminal="loop", early_targets=(first,))

    def test_early_jump_before_a_return_needs_its_reviewed_target(self):
        start, first = TEXT_START, TEXT_START + 0x100
        end, following, name = start + 28, start + 32, f"func_{TEXT_START:08X}"
        words = [0, 0x10800003, 0, 2 << 26 | first >> 2, 0, 0x03E00008, 0, 0]
        code = struct.pack("<8I", *words)
        calls, labels = {start: [first]}, {following}
        for early, exact in (((first,), True), ((), False), ((first + 8,), False)):
            with self.subTest(early=early):
                self.assertEqual(unnamed_alignment(name, start, end, following, {}, calls, labels, code, None,
                                                   early_targets=early), exact)
        body = tuple(words[:7])
        self.assertTrue(keeps_frame(body))
        for word in (0x27BDFFF0, 0x0C000000 | first >> 2, 0x0080F809, 0xDFBF0000, 0x04910002):
            with self.subTest(word=hex(word)):
                self.assertFalse(keeps_frame((word, *body[1:])))
        target = start + 0x40
        program = [0, 0x10800003, 0, 2 << 26 | target >> 2, 0, 0x03E00008, 0, 0, *[0] * 5, 0x03E00008, 0, 0, 0x24020001]
        self.assertEqual(leaf_entries(program, [(name, start, 28, start + 32)]), {target: [start + 12]})
        program[13] = 0x24020001
        self.assertFalse(leaf_entries(program, [(name, start, 28, start + 32)]))

    def test_switch_address_is_the_last_sum_before_the_load(self):
        table, start = 0x01F20C20, TEXT_START
        code = [0x00721821, 0x2C820002, 0x10400008, 0, 0x3C020000 | table >> 16, 0x00041880,
                0x24420000 | table & 0xFFFF, 0x00621821, 0x8C640000, 0x00800008, 0, 0, 0, 0x03E00008, 0]
        read = lambda address, size: struct.pack("<2I", start + 44, start + 52) if (address, size) == (table, 8) else b""
        targets = {start + 36: (start + 44, start + 52)}
        self.assertEqual(switch_targets(tuple(code), start, read, table), targets)          # another sum in v1 before it
        self.assertEqual(switch_targets((0, *code[1:]), start, read, table), targets)
        code[7] = 0x00721821                                                                # the last sum has no table
        self.assertEqual(switch_targets(tuple(code), start, read, table), {})

    def test_alignment_behind_a_switch_uses_the_retail_case_targets(self):
        start = TEXT_START
        end, following, name = start + 28, start + 32, f"func_{TEXT_START:08X}"
        code = struct.pack("<8I", 0, 0x00400008, 0, 0x24020001, 0, 0x03E00008, 0, 0)
        calls, labels = {start: [start + 0x100]}, {following}
        for switches, exact in ((None, False), ({}, False), ({start + 4: (start + 12, start + 20)}, True),
                                ({start + 4: (start + 12, start + 0x40)}, False)):
            with self.subTest(switches=switches):
                self.assertEqual(unnamed_alignment(name, start, end, following, {}, calls, labels, code, None,
                                                   switches=switches), exact)

    def test_early_jumps_of_the_object_follow_the_reviewed_names(self):
        symbols = [{"name": "source", "value": 0, "size": 16, "bind": 1, "type": 2, "shndx": 1},
                   *({"name": name, "value": 0, "size": 0, "bind": 1, "type": 0, "shndx": 0}
                     for name in ("EIntr", "send"))]
        obj = {"text": struct.pack("<4I", 2 << 26, 0, 2 << 26, 0), "symbols": symbols,
               "relocs": [{"type": 4, "offset": 0, "addend": 0, "sym": 1},
                          {"type": 4, "offset": 8, "addend": 0, "sym": 2}]}
        verify_early_jumps_object(SimpleNamespace(name="source", early_jumps=("EIntr",)), obj)
        for names in ((), ("send",), ("EIntr", "send")):
            with self.subTest(names=names), self.assertRaisesRegex(ValueError, "early jumps differ"):
                verify_early_jumps_object(SimpleNamespace(name="source", early_jumps=names), obj)
        obj["relocs"].pop(0)
        with self.assertRaisesRegex(ValueError, "early jumps differ"):
            verify_early_jumps_object(SimpleNamespace(name="source", early_jumps=("EIntr",)), obj)

    LONGJMP = (0x8C9E0008, 0x8C620004, 0x00400008, 0x8C7D0008)

    def test_last_transfer_of_a_body_that_never_returns(self):
        self.assertEqual(never_returns_kind((0, 0, 0x1000FFFD, 0)), "loop")
        self.assertEqual(never_returns_kind(self.LONGJMP), "longjmp")
        for code in ((0, 0, 0x1000FFFC, 0),          # branches in front of the body
                     (0, 0, 0x10000001, 0), (0, 0, 0x03E00008, 0),
                     (0x8C9E0008, 0x8C620008, 0x00400008, 0x8C7D0008),   # another buffer word
                     (0x8C9E0008, 0x8C620004, 0x00600008, 0x8C7D0008),   # another register
                     (0x8C9E0008, 0x8C620004, 0x00400008, 0x8C9D0008),   # another buffer
                     (0, 0x8C620004, 0x00400008, 0x8C7D0008), (0, 0)):
            with self.subTest(code=code):
                self.assertIsNone(never_returns_kind(code))

    def test_object_that_never_returns_has_no_return_or_jump(self):
        symbol = {"name": "source", "value": 0, "size": 16, "bind": 1, "type": 2, "shndx": 1}

        def check(kind, code, relocs=()):
            verify_never_returns_object(SimpleNamespace(name="source", never_returns=kind), {
                "text": struct.pack(f"<{len(code)}I", *code), "symbols": [symbol], "relocs": list(relocs)})
        check("loop", (0, 0, 0x1000FFFD, 0))
        check("longjmp", self.LONGJMP)
        for kind, code in (("longjmp", (0, 0, 0x1000FFFD, 0)), ("loop", self.LONGJMP),
                           ("loop", (0x03E00008, 0, 0x1000FFFD, 0)), ("loop", (0x08000000, 0, 0x1000FFFD, 0))):
            with self.subTest(kind=kind, code=code), self.assertRaisesRegex(ValueError, "does not end"):
                check(kind, code)
        with self.assertRaisesRegex(ValueError, "does not end"):
            check("loop", (0, 0, 0x1000FFFD, 0), [{"type": 10, "offset": 8, "addend": 0, "sym": 0}])

    def test_registered_frame_records_state_function_extents(self):
        base, table = 0x01EF0000, 0x01EF0100
        cie = struct.pack("<2I", 16, 0) + b"\x01\0" + bytes(10)
        image = bytearray(0x200)

        def build(*frames, head=cie):
            image[:] = bytes(len(image))
            data = bytearray(head)
            for start, size in frames:
                data += struct.pack("<4I", 12, len(data) + 4, start, size)
            image[:len(data)] = data
            struct.pack_into("<2I", image, table - base, base, 0)
            return registered_extents(lambda at, size: bytes(image[at - base:at - base + size]), table)
        self.assertEqual(build((TEXT_START, 16), (TEXT_START + 16, 40)), {TEXT_START: 16, TEXT_START + 16: 40})
        for frames in ((), ((TEXT_START, 24), (TEXT_START + 16, 40)), ((TEXT_START, 16), (TEXT_START, 16)),
                       ((TEXT_START + 4, 16),), ((TEXT_START - 8, 16),), ((TEXT_START, 0),)):
            with self.subTest(frames=frames), self.assertRaisesRegex(ValueError, "function extent"):
                build(*frames)
        with self.assertRaisesRegex(ValueError, "layout"):
            build((TEXT_START, 16), head=struct.pack("<2I", 20, 0) + b"\x01\0" + bytes(14))

    def test_setjmp_receiver_is_the_label_stored_in_the_jump_buffer(self):
        start = 0x01E97258
        code = [0x3C0201E9, 0x24427270, 0xAC620004, 0xAC7D0008, 0, 0, 0x24020001, 0]
        self.assertEqual(saved_receivers(tuple(code), start), (start + 0x18,))
        for at, word in ((1, 0x24427258), (1, 0x24427300), (2, 0xAC620008), (3, 0xAC9D0008), (3, 0xAC620008),
                         (0, 0x3C0301E9)):
            changed = list(code)
            changed[at] = word
            with self.subTest(at=at, word=hex(word)):
                self.assertEqual(saved_receivers(tuple(changed), start), ())

    def test_unnamed_target_needs_a_closed_frame_and_a_function_boundary(self):
        target, start = TEXT_START + 16, TEXT_START + 32
        body = (0x27BDFFD0, 0xFFBF0020, 0xDFBF0020, 2 << 26 | target >> 2, 0x27BD0030)
        words = [0, 0x03E00008, 0, 0, 0x27BDFFD0, 0, 0, 0, *body]
        self.assertTrue(closes_frame(body, 3))
        self.assertTrue(sibling_entry(words, start + 12, body, start, target))
        for at, word in ((1, 0), (4, 0x24020001), (3, 0x24020001)):
            changed = list(words)
            changed[at] = word
            with self.subTest(at=at, word=hex(word)):
                self.assertFalse(sibling_entry(changed, start + 12, body, start, target))
        for at, word in ((4, 0x27BD0020), (2, 0), (1, 0x27BDFFF0)):
            changed = list(body)
            changed[at] = word
            with self.subTest(body=at, word=hex(word)):
                self.assertFalse(sibling_entry(words, start + 12, tuple(changed), start, target))

        found = sibling_entries(words, [("caller", start, 4 * len(body), start + 4 * len(body))])
        self.assertEqual(found, {target: [start + 12]})
        self.assertFalse(sibling_entries(words, [("caller", start, 4 * len(body) - 4, start + 4 * len(body))]))

    def test_thread_entry_is_word_one_of_the_record_passed_to_create_thread(self):
        create, entry = TEXT_START + 0x1000, TEXT_START + 0x40
        bounds = {"CreateThread": (create, create + 16)}
        words = [0x04400015, 0xAE423550, 0x3C020000 | (entry + 0x8000) >> 16, 0x24420000 | entry & 0xFFFF,
                 0xAFA20014, 0x27A40010, 3 << 26 | create >> 2, 0xAFA00024, *[0] * 16]
        self.assertEqual(registered_callbacks(words, bounds, {}), {entry: [TEXT_START + 24]})
        delayed = [*words[:5], 0, words[6], 0x27A40010, *words[8:]]
        self.assertEqual(registered_callbacks(delayed, bounds, {}), {entry: [TEXT_START + 24]})
        # The first instruction of a function belongs to the line; a new frame drops its stack words only.
        opening = [0x03E00008, 0, *words[2:4], 0x27BDFFB0, *words[4:]]
        self.assertEqual(registered_callbacks(opening, bounds, {TEXT_START + 8: [TEXT_START + 0x100]}),
                         {entry: [TEXT_START + 28]})
        self.assertFalse(registered_callbacks([*words[:5], 0x27BDFFB0, *words[5:]], bounds, {}))
        self.assertFalse(registered_callbacks(words, {}, {}))
        self.assertFalse(registered_callbacks(words, {"CreateThread": (create + 8, create + 16)}, {}))
        self.assertFalse(registered_callbacks(words, bounds, {TEXT_START + 16: [TEXT_START]}))
        for at, word in ((4, 0xAFA20018), (5, 0x27A40018), (5, 0x0200202D), (3, 0x24420004), (2, 0),
                         (4, 0x0C000000), (5, 0x27BDFFF0), (7, 0xAFA00014), (7, 0x24040000)):
            changed = list(words)
            changed[at] = word
            with self.subTest(at=at, word=hex(word)):
                self.assertFalse(registered_callbacks(changed, bounds, {}))

    def test_completion_callback_is_the_eighth_argument_of_a_remote_call(self):
        call, entry = TEXT_START + 0x1000, TEXT_START + 0x40
        bounds = {"sceSifCallRpc": (call, call + 16)}
        words = [0, 0, 0x3C0B0000 | (entry + 0x8000) >> 16, 0x256B0000 | entry & 0xFFFF, 0x24050001,
                 3 << 26 | call >> 2, 0x240A0004, *[0] * 16]
        self.assertEqual(registered_callbacks(words, bounds, {}), {entry: [TEXT_START + 20]})
        for at, word in ((3, 0x256A0000 | entry & 0xFFFF), (4, 0x240B0001), (4, 0x0060582D), (6, 0x0000582D),
                         (3, 0x8D6B0000), (4, 0x10400004), (2, 0)):
            changed = list(words)
            changed[at] = word
            with self.subTest(at=at, word=hex(word)):
                self.assertFalse(registered_callbacks(changed, bounds, {}))
        self.assertFalse(registered_callbacks(words, bounds, {TEXT_START + 12: [TEXT_START]}))

    def test_switch_targets_come_from_the_table_that_the_dispatch_reads(self):
        table = 0x01F25FE0
        code = (0x2C620002, 0x10400008, 0x3C0201F2, 0x00031880, 0x24425FE0, 0x00621821, 0x8C640000,
                0x00800008, 0, 0, 0x1000FFF5, 0)
        targets = (TEXT_START + 36, TEXT_START + 40)

        def read(address, size, words=targets):
            self.assertEqual((address, size), (table, 8))
            return struct.pack("<2I", *words)
        found = switch_targets(code, TEXT_START, read, table)
        self.assertEqual(found, {TEXT_START + 28: targets})
        end = TEXT_START + 4 * len(code)
        packed = struct.pack(f"<{len(code)}I", *code)
        self.assertTrue(closed_return_body(packed, TEXT_START, TEXT_START, end, terminal="loop",
                                           switches=found)["closed"])
        self.assertFalse(closed_return_body(packed, TEXT_START, TEXT_START, end, terminal="loop")["closed"])
        self.assertEqual(switch_targets(code, TEXT_START, read, None), {})
        self.assertEqual(switch_targets(code, TEXT_START, read, table + 4), {})
        for outside in ((TEXT_START - 4, TEXT_START + 40), (TEXT_START + 36, end), (TEXT_START + 38, TEXT_START + 40)):
            with self.subTest(outside=outside):
                self.assertEqual(switch_targets(code, TEXT_START, lambda *at: read(*at, outside), table), {})
        for at, word in ((0, 0), (1, 0), (2, 0), (3, 0x00031840), (5, 0), (6, 0x8C650000), (7, 0x03E00008)):
            changed = list(code)
            changed[at] = word
            with self.subTest(at=at, word=hex(word)):
                self.assertEqual(switch_targets(tuple(changed), TEXT_START, read, table), {})

    def test_terminal_call_accepts_a_body_proven_to_never_return(self):
        root = TEXT_START
        code = struct.pack("<2I", 0x24030004, 0x0000000C)
        bounds = {"_Exit": (root, root + len(code))}
        thrower = root + 0x40
        verify_terminal_calls(code, bounds, {}, {thrower}, frozenset({thrower}))
        with self.assertRaisesRegex(ValueError, "no verified nonreturn path"):
            verify_terminal_calls(code, bounds, {}, {thrower + 8}, frozenset({thrower}))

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
