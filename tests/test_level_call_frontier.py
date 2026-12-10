import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import level_call_frontier as frontier

ALLOC = 0x27BDFFE0  # addiu sp, sp, -0x20
FREE = 0x27BD0020   # addiu sp, sp, 0x20
JR_RA = 0x03E00008
NOP = 0
LOAD_RA = 0xDFBF0010  # ld ra, 0x10(sp)


class ShapeTests(unittest.TestCase):
    def test_frame_leaf_and_tail(self):
        self.assertEqual(frontier.body_shape([ALLOC, NOP, LOAD_RA, JR_RA, FREE]), "frame")
        self.assertEqual(frontier.body_shape([0x24020003, JR_RA, NOP]), "leaf")
        self.assertEqual(frontier.body_shape([LOAD_RA, JR_RA, FREE]), "tail")


class SignatureTests(unittest.TestCase):
    def test_quadword_saves(self):
        sq_s0 = (0x1F << 26) | (29 << 21) | (16 << 16) | 0x10
        sq_a0 = (0x1F << 26) | (29 << 21) | (4 << 16) | 0x10
        self.assertEqual(frontier.blocker_signatures([ALLOC, sq_s0]), ["sq_saves"])
        self.assertEqual(frontier.blocker_signatures([ALLOC, sq_a0]), [])

    def test_ti_zero_and_cop2(self):
        por_zero = 0x700004A9 | (2 << 11)
        sq_v0 = (0x1F << 26) | (4 << 21) | (2 << 16)
        self.assertEqual(frontier.blocker_signatures([por_zero, sq_v0]), ["ti_zero"])
        self.assertEqual(frontier.blocker_signatures([por_zero]), [])
        self.assertEqual(frontier.blocker_signatures([0x4842D000]), ["cop2"])


class FrontierTests(unittest.TestCase):
    def test_groups_by_masked_body_and_requires_done_callees(self):
        entries = {
            ("A.REL", 0x100): {"masked": "leaf", "size": 8},
            ("B.REL", 0x200): {"masked": "leaf", "size": 8},
            ("A.REL", 0x300): {"masked": "caller", "size": 16},
            ("A.REL", 0x400): {"masked": "blocked", "size": 16},
            ("A.REL", 0x500): {"masked": "open", "size": 8},
            ("A.REL", 0x600): {"masked": "done", "size": 8},
            ("B.REL", 0x700): {"masked": "done", "size": 8},
        }
        calls = {("A.REL", 0x300): {("A.REL", 0x600)}, ("A.REL", 0x400): {("A.REL", 0x500)}}
        done = {("A.REL", 0x600)}
        groups = sorted(frontier.frontier(entries, calls, done))
        self.assertEqual(groups, [[("A.REL", 0x100), ("B.REL", 0x200)],
                                  [("A.REL", 0x300)], [("A.REL", 0x500)]])

    def test_accepted_twin_counts_as_done(self):
        entries = {("A.REL", 0x10): {"masked": "x", "size": 8},
                   ("B.REL", 0x10): {"masked": "x", "size": 8},
                   ("A.REL", 0x20): {"masked": "y", "size": 8}}
        calls = {("A.REL", 0x20): {("B.REL", 0x10)}}
        self.assertEqual(frontier.frontier(entries, calls, {("A.REL", 0x10)}), [[("A.REL", 0x20)]])


if __name__ == "__main__":
    unittest.main()
