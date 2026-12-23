"""Only unreachable last words of removed functions leave the counted code."""

from __future__ import annotations

import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import linker_residue  # noqa: E402
from linker_residue import Code, Residue, boot_code, measure, overlap, sweep, well_formed  # noqa: E402

BASE = 0x100
JR_RA = 0x03E00008
FREE = 0x27BD0020        # addiu sp, sp, 32
STORE = 0xAC440000       # sw a0, 0(v0)
JAL = 0x0C000040         # jal 0x100
B_BACK = 0x1000FFFD      # b -3
LUI_V0 = 0x3C020000      # lui v0, 0
ADD_V0 = 0x24420118      # addiu v0, v0, 0x118
FUNCTION = [FREE, JR_RA, FREE, 0]
# 0x100 function, 0x110 and 0x118 the residue of two removed functions, 0x120 function.
WORDS = [*FUNCTION, FREE, 0, STORE, 0, *FUNCTION]
FOUND = [Residue(0x10C, 0x120, 2)]


def code(words: list[int] = WORDS, **known) -> Code:
    known.setdefault("entries", {0x100, 0x120})
    return Code(BASE, words, **known)


class ResidueRuleTests(unittest.TestCase):
    def test_words_between_two_functions_are_residue(self) -> None:
        self.assertEqual(measure(code()), FOUND)
        # Zero words between and behind the pairs belong to the range.
        self.assertEqual(measure(code([*FUNCTION, 0, 0, STORE, 0, *FUNCTION])),
                         [Residue(0x10C, 0x120, 1)])
        # Alignment alone is no residue, and the end of the code closes a range.
        self.assertEqual(measure(code([*FUNCTION, 0, 0, 0, 0, *FUNCTION])), [])
        self.assertEqual(measure(code(WORDS[:8], entries={0x100})), FOUND)

    def test_a_function_is_never_residue(self) -> None:
        # Referenced or not: code that returns, jumps or branches is code.
        for transfer_word in (JR_RA, 0x08000040, 0x10400001, 0x45010001, 0x0000000C, 0x42000018):
            words = [*FUNCTION, FREE, 0, transfer_word, 0, *FUNCTION]
            self.assertEqual(measure(code(words)), [], hex(transfer_word))
        # Two instructions in a row, and a pair that is not at a multiple of 8.
        self.assertEqual(measure(code([*FUNCTION, FREE, STORE, 0, 0, *FUNCTION])), [])
        self.assertEqual(measure(code([*FUNCTION, 0, STORE, 0, 0, *FUNCTION])), [])

    def test_the_end_of_a_function_without_its_beginning_is_residue(self) -> None:
        def found(end: list[int], before: list[int] = FUNCTION, **known) -> list[Residue]:
            return measure(code([*before, *end, *FUNCTION], **known))
        divide = [0x46010003, JR_RA, 0x46060000, 0]        # div.s f0, f0, f1; jr ra; add.s f0, f0, f6
        move = [0x46000806, JR_RA, 0, 0]                   # mov.s f0, f1; jr ra; nop
        for end in (divide, move):
            self.assertEqual(found(end), [Residue(0x10C, 0x120, 2)])
        # Behind the alignment word of the function before it, and beside an ordinary pair.
        self.assertEqual(found(move, [FREE, FREE, JR_RA, FREE]), [Residue(0x110, 0x120, 2)])
        self.assertEqual(measure(code([*FUNCTION, STORE, 0, *move, *FUNCTION],
                                      entries={0x100, 0x128})), [Residue(0x10C, 0x128, 3)])
        # A parameter, a saved register, another instruction, or nothing read: it may be a function.
        for first in (0x46006006, 0x4600A006, 0x460D6300, 0x44800000, 0x00801021, 0):
            self.assertEqual(found([first, JR_RA, 0, 0]), [], hex(first))
        # No zero word behind it, a branch in the delay slot, another jump, not at a multiple of 8.
        for end in ([*move[:3], FREE], [move[0], JR_RA, B_BACK, 0], [move[0], 0x00400008, 0, 0]):
            self.assertEqual(found(end), [], end)
        self.assertEqual(measure(code([*FUNCTION, 0, *move[:3], 0, 0, 0, 0, *FUNCTION],
                                      entries={0x100, 0x130})), [])
        # A reference, a relocation, or a function before it that runs or branches into it.
        for address in (0x110, 0x114, 0x118, 0x11C):
            self.assertEqual(found(move, references={address}), [], hex(address))
            self.assertEqual(found(move, fixups={address}), [], hex(address))
        self.assertEqual(found(move, [FREE, FREE, JAL, 0]), [])
        self.assertEqual(found(move, [0x10400003, 0, JR_RA, FREE]), [])
        self.assertEqual(measure(code([*FUNCTION, *move, *FUNCTION], entries={0x100})), [])

    def test_a_referenced_word_is_never_residue(self) -> None:
        for address in (0x110, 0x114, 0x118, 0x11C):
            self.assertEqual(measure(code(references={address})), [], hex(address))
            self.assertEqual(measure(code(unwind=[(0x100, address + 4)])), [], hex(address))
            for known in ({"entries": {0x100, 0x120, address}}, {"addresses": {address}}):
                self.assertFalse(any(item.start <= address < item.end
                                     for item in measure(code(**known))), (hex(address), known))
        # A branch of the function before or after it.
        back = [FREE, JR_RA, 0x1000FFFB, 0]                # b 0x118
        self.assertEqual(measure(code([*WORDS[:8], *back])), [])
        forward = [0x10400005, 0, JR_RA, FREE]             # beq v0, zero, 0x118
        self.assertEqual(measure(code([*forward, *WORDS[4:]])), [])

    def test_a_relocated_word_is_never_residue(self) -> None:
        for site in (0x110, 0x118, 0x11C):
            self.assertEqual(measure(code(fixups={site})), [])

    def test_the_code_before_and_after_is_known(self) -> None:
        # Without a return the function before runs on into the words.
        self.assertEqual(measure(code([FREE, FREE, JAL, 0, *WORDS[4:]])), [])
        self.assertEqual(measure(code([FREE, FREE, B_BACK, 0, *WORDS[4:]])),
                         [Residue(0x110, 0x120, 2)])
        # Nothing names the code behind it, or only a branch or a jump table does: these
        # words may belong to it.
        self.assertEqual(measure(code(entries={0x100})), [])
        self.assertEqual(measure(code(entries={0x100}, references={0x120})), [])
        self.assertEqual(measure(code(entries={0x100}, addresses={0x120})), FOUND)

    def test_an_address_formed_in_registers_is_a_reference(self) -> None:
        def formed(words: list[int], upper: set[int], lower: set[int]) -> list[Residue]:
            first = [*words, *[0] * (12 - len(words)), JR_RA, 0]
            return measure(Code(BASE, [*WORDS, *first], entries={0x100, 0x120, 0x130},
                                upper=upper, lower=lower))
        self.assertEqual(formed([LUI_V0, ADD_V0], {0x130}, {0x134}), [])
        # The upper half moves to another register, or through the stack.
        self.assertEqual(formed([LUI_V0, 0x0040182D, 0x24620118], {0x130}, {0x138}), [])
        self.assertEqual(formed([LUI_V0, 0xFFA20000, 0xDFA30000, 0x24620118], {0x130}, {0x13C}), [])
        # A likely branch that falls through skips its delay slot.
        self.assertEqual(formed([LUI_V0, 0x50800003, 0xDC820000, ADD_V0], {0x130}, {0x13C}), [])
        # Another register, a replaced upper half, another address: no reference.
        self.assertEqual(formed([LUI_V0, 0x24620118], {0x130}, {0x134}), FOUND)
        self.assertEqual(formed([LUI_V0, 0x24020001, ADD_V0], {0x130}, {0x138}), FOUND)
        self.assertEqual(formed([LUI_V0, 0x24420400], {0x130}, {0x134}), FOUND)

    def test_every_boot_data_word_counts_as_a_pointer(self) -> None:
        self.assertEqual(measure(boot_code(WORDS, BASE, [], {0x100, 0x120}, [])), FOUND)
        self.assertEqual(measure(boot_code(WORDS, BASE, [0x118], {0x100, 0x120}, [])), [])
        words = [*WORDS, LUI_V0, 0x34420118, JR_RA, 0]     # ori completes the address
        self.assertEqual(sweep(boot_code(words, BASE, [], {0x100, 0x120}, [])), FOUND)
        self.assertEqual(measure(boot_code(words, BASE, [], {0x100, 0x120}, [])), [])


class CommittedTableTests(unittest.TestCase):
    def test_a_boot_function_can_start_where_straight_code_forms_its_address(self) -> None:
        lui, low = 0x3C030000, 0x24640120                      # lui v1, 0; addiu a0, v1, 0x120
        for between, found in (([], {0x120}), ([FREE], {0x120}), ([JAL], {0x120}),
                               ([0x24030001], set()), ([0x10400001, 0], set())):
            words = [lui, *between, low]
            text = (*words, *[0] * (16 - len(words)))
            self.assertEqual(linker_residue.straight_addresses(text, BASE), found, between)
        self.assertEqual(linker_residue.straight_addresses((lui, low + 4), BASE), set())
        self.assertEqual(linker_residue.straight_addresses((lui, low + 0x1000), BASE), set())
        text = tuple([lui, low, JR_RA, 0, *WORDS])
        self.assertEqual(measure(boot_code(text, BASE - 16, (), {0xF0, 0x100}, [])), FOUND)

    def test_microcode_words_are_no_pointers(self) -> None:
        programs = linker_residue.microcode()
        self.assertTrue(all(start < end for start, end in programs))
        self.assertTrue(any(start <= 0x01F07C74 < end for start, end in programs))

    def test_committed_tables_agree_with_the_catalogues(self) -> None:
        levels, boot = linker_residue.level_residue(), linker_residue.boot_residue()
        self.assertEqual(len(levels), 21)
        # The 23 December 2026 counts; newly accepted C can only prove more ranges.
        self.assertGreaterEqual(sum(item.words for items in levels.values() for item in items), 15521)
        self.assertEqual(levels["LEVEL_15.REL"], levels["LEVEL_21.REL"])
        self.assertGreaterEqual(sum(item.words for item in boot), 513)
        # The ends of two functions of the RAD library, behind radsin and radfsqrt.
        ends = linker_residue.boot_leftovers()
        self.assertEqual((ends[0x01EB0B10], ends[0x01EB0C98]), (0x01EB0B00, 0x01EB0C84))
        self.assertGreaterEqual(linker_residue.boot_residue_bytes(), 3752)

    def test_accepted_c_and_symbols_are_not_residue(self) -> None:
        items = [Residue(0x10C, 0x120, 2)]
        self.assertEqual(well_formed(items, 0x100, 0x130, [(0x100, 0x10C), (0x120, 0x130)], "x"),
                         items)
        for taken in ([(0x100, 0x110)], [(0x118, 0x130)], [(0x110, 0x114)]):
            with self.assertRaisesRegex(ValueError, "accepted C covers"):
                well_formed(items, 0x100, 0x130, taken, "x")
        for wrong in (Residue(0x10C, 0x120, 3), Residue(0x10C, 0x10C, 1), Residue(0xF8, 0x108, 1),
                      Residue(0x10E, 0x120, 1), Residue(0x10C, 0x120, 0)):
            with self.assertRaisesRegex(ValueError, "invalid range"):
                well_formed([wrong], 0x100, 0x130, [], "x")

    def test_a_stale_table_is_rejected(self) -> None:
        text = linker_residue.LEVEL_TABLE.read_text(encoding="utf-8")
        with tempfile.TemporaryDirectory() as directory:
            stale = Path(directory) / "stale.tsv"
            stale.write_text(text.replace(linker_residue.digest(linker_residue.CODE), "0" * 64, 1),
                             encoding="utf-8", newline="\n")
            with patch.object(linker_residue, "LEVEL_TABLE", stale):
                with self.assertRaisesRegex(ValueError, "stale"):
                    linker_residue.level_residue()

    def test_overlap_counts_only_the_covered_bytes(self) -> None:
        items = [Residue(0x10, 0x20, 1), Residue(0x30, 0x38, 1)]
        self.assertEqual([overlap(items, *span) for span in
                          ((0, 0x40), (0x18, 0x34), (0x20, 0x30), (0x34, 0x40), (0, 0x10))],
                         [24, 12, 0, 4, 0])
        self.assertEqual(overlap([], 0, 0x40), 0)


if __name__ == "__main__":
    unittest.main()
