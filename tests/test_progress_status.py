"""A partial progress snapshot must never become a guessed game-wide score."""

from __future__ import annotations

import copy
import json
import sys
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import boot_c_campaign  # noqa: E402
import progress_status  # noqa: E402
from boot_trial_gate import accepted_body_bytes  # noqa: E402
from progress_status import (  # noqa: E402
    OUTPUT, ROOT, public_evidence, snapshot, summary_table)


class ProgressStatusTests(unittest.TestCase):
    def test_data_summary(self):
        programs = {"boot": {"total_data": "8", "matched_data": "4"},
                    "LEVEL_01.REL": {"total_data": "12", "matched_data": "12"}}
        self.assertIn("16/20 bytes in 2 programs", progress_status.data_summary(programs))

    def test_committed_snapshot_is_reproducible_and_scoped(self) -> None:
        report = json.loads(OUTPUT.read_text(encoding="utf-8"))
        self.assertEqual(snapshot(report["evidence"]), report)
        self.assertIsNone(report["overall_percent"])
        self.assertFalse(report["bytematch_objdiff_ready"])
        self.assertEqual(report["boot"]["accepted_c_bytes"],
                         accepted_body_bytes())
        self.assertEqual(report["boot"]["accepted_functions"][0], "_exit")
        self.assertEqual(len(report["boot"]["accepted_functions"]),
                         len(boot_c_campaign.ACCEPTED_SOURCES))
        self.assertEqual(report["levels"]["accepted_c_bytes_per_unique_source"], 80)
        self.assertEqual(report["levels"]["accepted_c_bytes_by_placement"], 1600)
        self.assertEqual(report["levels"]["accepted_frontend_c_bytes"], 476)
        self.assertEqual(report["levels"]["accepted_frontend_functions"],
                         ["func_00002F80"])
        self.assertEqual(report["levels"]["accepted_shared_functions"],
                         ["func_00000100", "func_shared_zero_buffer"])

    def test_summary_table_restates_the_snapshot(self) -> None:
        report = json.loads(OUTPUT.read_text(encoding="utf-8"))
        block = summary_table(report)
        self.assertIn(f"{report['boot']['accepted_c_bytes']:,}", block)
        self.assertIn(f"{report['levels']['accepted_frontend_c_bytes']:,}", block)
        self.assertIn("`overall_percent` stays `null`", block)
        c_bytes = report["boot"]["accepted_c_bytes"] + report["levels"]["accepted_level_map_bytes"]
        self.assertIn(f"Exact C alone is {c_bytes:,} bytes", block)
        mark = report["fakematch"]
        functions = mark["boot_functions"] + mark["level_functions"]
        self.assertIn(f"of these {functions:,} functions "
                      f"({mark['boot_bytes'] + mark['level_bytes']:,} bytes) with a FAKEMATCH mark", block)
        self.assertIn(f"lists the {mark['sites']:,} sites in {mark['sources']:,} sources", block)

    def test_marked_functions_are_a_part_of_the_accepted_c(self) -> None:
        report = json.loads(OUTPUT.read_text(encoding="utf-8"))
        mark = report["fakematch"]
        self.assertIs(mark["counted_as_c"], True)
        self.assertEqual(sum(mark["sites_by_kind"].values()), mark["sites"])
        self.assertLessEqual(mark["boot_functions"], len(report["boot"]["accepted_functions"]))
        self.assertLessEqual(mark["boot_bytes"], report["boot"]["accepted_c_bytes"])
        self.assertLessEqual(mark["level_functions"], report["levels"]["accepted_level_map_functions"])
        self.assertLessEqual(mark["level_bytes"], report["levels"]["accepted_level_map_bytes"])
        self.assertGreaterEqual(mark["sites"], mark["sources"])
        first = ("src/boot/_exit.c", "_exit", "ordinary", "a dead write")
        with patch.object(progress_status, "read_fakematch", return_value=[first]), \
                patch.object(progress_status, "marked_sources", return_value={first[0]: 1}):
            changed = progress_status.fakematch_summary({"map_fakematch_functions": 0,
                                                         "map_fakematch_bytes": 0})
        self.assertEqual((changed["sites"], changed["boot_functions"]), (1, 1))
        self.assertGreater(changed["boot_bytes"], 0)

    def test_readme_takes_progress_from_bytematch(self) -> None:
        # The README shows ByteMatch's badges. Its own number is the count of marked functions
        # beside them, which tools/check_doc_figures.py --write keeps current.
        readme = (ROOT / "README.md").read_text(encoding="utf-8")
        self.assertIn("bytematch.dev/OpenRAC/rac5-sm-decomp.svg", readme)
        self.assertNotIn("<!-- progress", readme)

    def test_rejects_a_gate_run_with_unpinned_tools(self) -> None:
        with self.assertRaisesRegex(ValueError, "boot gate ran with --unpinned-tools"):
            public_evidence({"qualifying_tools": False}, {}, {})
        with self.assertRaisesRegex(ValueError, "level C gate ran with --unpinned-tools"):
            public_evidence({"qualifying_tools": True}, {}, {"qualifying_tools": False})

    def test_rejects_unproven_match_and_relocated_image(self) -> None:
        evidence = json.loads(OUTPUT.read_text(encoding="utf-8"))["evidence"]
        changed = copy.deepcopy(evidence)
        changed["boot"]["counted_bytes"] = 32
        with self.assertRaisesRegex(ValueError, "qualified scope"):
            snapshot(changed)
        changed = copy.deepcopy(evidence)
        changed["levels"][0]["relocated_sha256"] = "0" * 64
        with self.assertRaisesRegex(ValueError, "pinned placement"):
            snapshot(changed)
        changed = copy.deepcopy(evidence)
        changed["level_c"]["matched_placement_bytes"] = 2084
        with self.assertRaisesRegex(ValueError, "level C evidence"):
            snapshot(changed)
        changed = copy.deepcopy(evidence)
        changed["level_c"]["frontend_accepted"]["body_bytes"] = 472
        with self.assertRaisesRegex(ValueError, "frontend C evidence|level C evidence"):
            snapshot(changed)


if __name__ == "__main__":
    unittest.main()
