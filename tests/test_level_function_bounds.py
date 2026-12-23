"""Switch labels and exception handlers belong to the function that owns them."""

from __future__ import annotations

import struct
import sys
import unittest
from pathlib import Path
from types import SimpleNamespace

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from level_function_bounds import (Bounds, Code, check, check_placements,  # noqa: E402
                                   cut_functions, function_entries, functions)
from rel import PackedRelocation  # noqa: E402

RETURN, NOP = 0x03E00008, 0
SWITCH = Bounds(0x08, 0x48, "call", 3, ((0x60, 3),))
CANDIDATES = [{"start": start, "body_end": end} for start, end in
              ((0x00, 0x08), (0x08, None), (0x30, None), (0x38, None), (0x40, 0x48), (0x50, 0x60))]


def module(changes: dict[int, int] | None = None, fixups: tuple = ()) -> Code:
    """A leaf, a function with a three-case switch, linker leftovers and a caller."""
    words = [
        RETURN, NOP,                                    # 0x00: leaf
        0x2C820003, 0x1040000C, 0x00041080, 0x3C030000,  # 0x08: sltiu, beqz 0x40, sll, lui
        0x24630060, 0x00431021, 0x8C420000, 0x00400008,  # 0x18: addiu, addu, lw, jr $v0
        NOP, NOP,
        0x10000003, NOP,                                # 0x30: case 0, b 0x40
        0x24020001, NOP,                                # 0x38: case 1
        RETURN, NOP,                                    # 0x40: case 2 and the common end
        0x24020002, NOP,                                # 0x48: delay slot of a removed function
        0x0C000002, NOP, RETURN, NOP,                   # 0x50: calls 0x08
        0x30, 0x38, 0x40, 0x50,                         # 0x60: jump table, then a callback
    ]
    data = bytearray(struct.pack(f"<{len(words)}I", *words))
    for offset, word in (changes or {}).items():
        struct.pack_into("<I", data, offset, word)
    rows = [PackedRelocation(5, 0x14, 0x18), PackedRelocation(6, 0x18), PackedRelocation(2, 0x50),
            *(PackedRelocation(3, site) for site in range(0x60, 0x70, 4)), *fixups]
    return Code(bytes(data), 0x00, 0x60, len(data), rows)


class LevelFunctionBoundsTests(unittest.TestCase):
    def test_the_range_check_limits_the_jump_table(self) -> None:
        # The callback pointer directly after the table is not a fourth case.
        self.assertEqual(module().tables, {0x24: (0x60, (0x30, 0x38, 0x40))})

    def test_case_labels_do_not_start_functions(self) -> None:
        code = module()
        entries = function_entries(code, {0x00}, [])
        self.assertEqual(entries, {0x00: "export", 0x08: "call", 0x50: "pointer"})
        self.assertEqual(functions(code, entries, []),
                         [(0x00, 0x08, "export"), (0x08, 0x48, "call"), (0x50, 0x60, "pointer")])

    def test_only_the_function_cut_by_its_labels_is_listed(self) -> None:
        self.assertEqual(cut_functions(module(), {0x00}, [], CANDIDATES), [SWITCH])

    def test_code_after_the_last_return_of_an_interval_is_listed(self) -> None:
        # beqz $a0, 0x10 at the start; the interval's body ends at the first return.
        code = Code(struct.pack("<6I", 0x10800003, NOP, RETURN, NOP, 0x08000002, NOP),
                    0x00, 0x18, 0x18, [PackedRelocation(2, 0x10)])
        self.assertEqual(cut_functions(code, {0x00}, [], [{"start": 0x00, "body_end": 0x10}]),
                         [Bounds(0x00, 0x18, "export", 0, ())])

    def test_an_exception_handler_belongs_to_the_unwind_record(self) -> None:
        # The function 0x00..0x10 has a handler at 0x08 that no instruction reaches.
        code = Code(struct.pack("<8I", RETURN, NOP, RETURN, NOP, 0x00, 0x08, 0x08, 0xFFFFFFFF),
                    0x00, 0x10, 0x20, [PackedRelocation(3, site) for site in (0x10, 0x14, 0x18)])
        frame = SimpleNamespace(start=0x00, end=0x10, exception_table=0x10)
        rows = [{"start": 0x00, "body_end": 0x08}, {"start": 0x08, "body_end": 0x10}]
        self.assertEqual(cut_functions(code, set(), [frame], rows),
                         [Bounds(0x00, 0x10, "unwind", 1, ())])

    def test_an_entry_inside_a_function_is_refused(self) -> None:
        # The caller now calls the second case label.
        code = module({0x54: 0x0C00000E}, (PackedRelocation(2, 0x54),))
        with self.assertRaisesRegex(ValueError, "0x000038 is an entry inside 0x000008..0x000048"):
            cut_functions(code, {0x00}, [], CANDIDATES)

    def test_a_branch_from_another_function_is_refused(self) -> None:
        code = module({0x58: 0x1080FFF9})   # the caller branches to 0x40
        with self.assertRaisesRegex(ValueError, "0x000040 is entered from outside"):
            cut_functions(code, {0x00}, [], CANDIDATES)

    def test_accepted_c_covers_a_function_entirely_or_not_at_all(self) -> None:
        bounds = {"A.REL": [SWITCH]}
        whole = [{"module": "A.REL", "offset": "0x08", "size": "64"},
                 {"module": "A.REL", "offset": "0x00", "size": "8"}]
        self.assertEqual(check_placements(bounds, whole, []), 1)
        self.assertEqual(check_placements(bounds, whole[1:], []), 0)
        for offset, size in (("0x08", "40"), ("0x38", "8"), ("0x40", "8"), ("0x00", "16")):
            with self.assertRaisesRegex(ValueError, "accepted C covers part of the function"):
                check_placements(bounds, [{"module": "A.REL", "offset": offset, "size": size}], [])

    def test_placed_jump_tables_equal_the_measured_ones(self) -> None:
        row = {"module": "A.REL", "offset": "0x08", "table_start": "0x60", "table_size": "12"}
        check_placements({"A.REL": [SWITCH]}, [], [row])
        for change in ({"table_start": "0x64"}, {"table_size": "8"}, {"offset": "0x00"}):
            with self.assertRaisesRegex(ValueError, "jump table differs"):
                check_placements({"A.REL": [SWITCH]}, [], [{**row, **change}])

    def test_a_float_literal_is_not_a_jump_table(self) -> None:
        row = {"module": "A.REL", "offset": "0x00", "table_start": "0x70", "table_size": "4"}
        self.assertEqual(check_placements({"A.REL": [SWITCH]}, [], [row]), 0)

    def test_committed_table_agrees_with_the_accepted_placements(self) -> None:
        bounds, covered = check()
        self.assertGreater(covered, 0)
        # Every whole function has accepted C since 23 December 2026.
        self.assertLessEqual(covered, sum(len(items) for items in bounds.values()))


if __name__ == "__main__":
    unittest.main()
