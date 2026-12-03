"""Check packed frame relocations that can share a low word across wrappers."""
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))

from boot_assembly import TEXT_SIZE, TEXT_START
from boot_promotion_audit import verified_linker_alignment
from level_frame_registration import check_frame_relocation
from rel import PackedRelocation


class FrameRegistrationTests(unittest.TestCase):
    def test_shared_low_must_belong_to_the_reviewed_table(self):
        module = struct.pack("<8I", 0x3C040021, 0, 0, 0, 0, 0x2484B380, 0, 0)
        packed = {0: PackedRelocation(1, 0, 20), 20: PackedRelocation(0, 20)}
        check_frame_relocation(module, 0, 5, 0x20B380, (8, 20), packed, set())
        with self.assertRaisesRegex(ValueError, "reviewed target"):
            check_frame_relocation(module, 0, 5, 0x20B384, (8, 20), packed, set())
        with self.assertRaisesRegex(ValueError, "reviewed target"):
            check_frame_relocation(module, 0, 5, 0x20B380, (8,), packed, set())
        with self.assertRaisesRegex(ValueError, "reviewed target"):
            check_frame_relocation(module, 0, 5, 0x20B380, (8, 20), packed, {20})

    def test_terminal_transfer_requires_relocated_direct_jump(self):
        jump = 2 << 26
        module = struct.pack("<2I", jump | (0xA0 >> 2), 0)
        packed = {0: PackedRelocation(2, 0)}
        check_frame_relocation(module, 0, 4, 0xA0, (), packed, set())
        with self.assertRaisesRegex(ValueError, "reviewed target"):
            check_frame_relocation(module, 0, 4, 0xA4, (), packed, set())
        with self.assertRaisesRegex(ValueError, "missing or named"):
            check_frame_relocation(module, 0, 4, 0xA0, (), packed, {0})
        call = struct.pack("<2I", 3 << 26 | (0xA0 >> 2), 0)
        with self.assertRaisesRegex(ValueError, "reviewed target"):
            check_frame_relocation(call, 0, 4, 0xA0, (), packed, set())

    def test_boot_text_end_owns_no_inter_function_padding(self):
        end = TEXT_START + TEXT_SIZE
        self.assertEqual(end % 8, 4)
        row = {"body_end": end, "zero_padding_bytes": 0, "next_label": end}
        self.assertTrue(verified_linker_alignment(row, end))
        ordinary = {"body_end": end - 8, "zero_padding_bytes": 0, "next_label": end - 8}
        self.assertFalse(verified_linker_alignment(ordinary, end - 8))


if __name__ == "__main__":
    unittest.main()
