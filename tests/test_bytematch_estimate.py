"""The public dashboard counts accepted C and, apart from it, original assembly against a labelled estimate."""

from __future__ import annotations

import copy
import json
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import boot_trial_gate  # noqa: E402
from bytematch_estimate import report  # noqa: E402


class ByteMatchEstimateTests(unittest.TestCase):
    def setUp(self) -> None:
        self.status = json.loads((ROOT / "progress/status.json").read_text())
        self.shape = json.loads((ROOT / "config/levels/shape_scenario_summary.json").read_text())

    def test_report_counts_verified_c_once_and_labels_estimate(self) -> None:
        result = report(self.status, self.shape)
        self.assertEqual(result["version"], 2)
        accepted = boot_trial_gate.accepted_body_bytes()
        levels = int(self.status["levels"]["accepted_level_map_bytes"])
        original = self.status["original_assembly"]
        assembly = original["boot_bytes"] + original["level_bytes"]
        self.assertEqual(result["measures"]["matched_code"], str(accepted + levels + assembly))
        self.assertEqual(result["categories"][-1]["id"], "original_assembly")
        self.assertEqual(result["categories"][-1]["measures"]["matched_code"], str(assembly))
        # The level denominator already holds FRONTEND.REL: no separate frontend term.
        # Zero alignment padding and linker residue are not code: they leave both totals.
        self.assertEqual(result["measures"]["total_code"],
                         str(498900 - self.status["boot"]["zero_padding_bytes"]
                             - self.status["boot"]["linker_residue_bytes"]
                             + self.status["levels"]["level_map_bytes"]))
        self.assertEqual(result["measures"]["total_units"], 2)
        self.assertEqual([u["measures"]["matched_code"] for u in result["units"]],
                         [str(accepted + original["boot_bytes"]),
                          str(levels + original["level_bytes"])])
        self.assertIn("optimistic", result["units"][1]["name"])
        self.assertFalse(self.status["bytematch_objdiff_ready"])

    def test_marked_c_is_a_category_inside_the_accepted_c(self) -> None:
        status = copy.deepcopy(self.status)
        status["fakematch"].update(sites=3, boot_functions=1, boot_bytes=40, level_functions=1, level_bytes=60)
        result = report(status, self.shape)
        plain = copy.deepcopy(status)
        plain["fakematch"].update(boot_bytes=0, level_bytes=0)
        self.assertEqual(result["measures"], report(plain, self.shape)["measures"])
        mark = next(item for item in result["categories"] if item["id"] == "fakematch")
        self.assertEqual(mark["measures"]["matched_code"], "100")
        self.assertIn("3 sites; part of the C", mark["name"])
        status["fakematch"]["boot_bytes"] = status["boot"]["accepted_c_bytes"] + 4
        with self.assertRaisesRegex(ValueError, "part of the accepted C"):
            report(status, self.shape)

    def test_stale_or_promoted_scope_is_rejected(self) -> None:
        changed = copy.deepcopy(self.shape)
        changed["masked_max_per_module_scenario_bytes"] += 4
        with self.assertRaisesRegex(ValueError, "disagree"):
            report(self.status, changed)
        changed_status = copy.deepcopy(self.status)
        changed_status["bytematch_objdiff_ready"] = True
        with self.assertRaisesRegex(ValueError, "provisional"):
            report(changed_status, self.shape)
        changed_status = copy.deepcopy(self.status)
        changed_status["original_assembly"]["counted_as_c"] = True
        with self.assertRaisesRegex(ValueError, "may not count as C"):
            report(changed_status, self.shape)


if __name__ == "__main__":
    unittest.main()
