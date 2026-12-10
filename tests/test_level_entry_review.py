import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from level_candidate_report import shortlist
from level_entry_review import classify


class LevelEntryReviewTests(unittest.TestCase):
    def test_switch_case_is_owned_but_conflicting_called_entry_is_flagged(self):
        rows = [{"start": start, "body_end": None} for start in (0x80, 0x90, 0xA0)]
        result = classify(b"", rows, [], [(0x80, 0xB0)], {}, {}, {}, {0x80, 0xA0})
        self.assertEqual(result[0x80][:2], ("confirmed_entry", 0xB0))
        self.assertEqual(result[0x90], ("interior", None, "reviewed_switch_owner", 0x80))
        self.assertEqual(result[0xA0][0], "ownership_conflict")

    def test_verified_c_body_owns_interior_and_keeps_its_extent(self):
        rows = [{"start": start, "body_end": None} for start in (0x80, 0x84)]
        result = classify(b"", rows, [(0x80, 0xB0, "source.c")], [], {}, {}, {}, set())
        self.assertEqual(result[0x80][:2], ("accepted", 0xB0))
        self.assertEqual(result[0x84][0], "interior")

    def test_pointer_without_internal_edges_is_unresolved(self):
        rows = [{"start": 0x84, "body_end": None}, {"start": 0x88, "body_end": None}]
        result = classify(b"", rows, [], [], {0x80: 0x90}, {0x84: [0x80]}, {}, {0x80})
        self.assertEqual(result[0x84][0], "interior")
        self.assertEqual(result[0x88][0], "unresolved")

    def test_shortlist_excludes_interiors_and_extent_mismatches(self):
        rows = [{"name": f"FRONTEND_{start:06X}", "home": "frontend", "kind": "function",
                 "functions": 1, "matched_functions": 0, "size": 8, "modules": 1,
                 "copies": 1, "matched_copies": 0, "symbol": ""}
                for start in (0x80, 0x90, 0xA0, 0xB0)]
        inventory = {("FRONTEND.REL", start): {
            "status": status, "start": hex(start), "end_exclusive": hex(start + size),
            "evidence": "test"} for start, status, size in (
                (0x80, "confirmed_entry", 8), (0x90, "interior", 8),
                (0xA0, "confirmed_entry", 12), (0xB0, "unresolved", 8))}
        settings = dict(min_size=1, max_size=None, min_modules=1, named=False,
                        order="bytes", limit=20, inventory=inventory)
        self.assertEqual([row["name"] for row in shortlist(rows, **settings)], ["FRONTEND_000080"])
        self.assertEqual([row["name"] for row in shortlist(rows, include_unresolved=True, **settings)],
                         ["FRONTEND_000080", "FRONTEND_0000B0"])


if __name__ == "__main__":
    unittest.main()
