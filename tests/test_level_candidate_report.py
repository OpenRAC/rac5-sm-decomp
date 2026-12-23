import io
import json
import sys
import tempfile
import unittest
from contextlib import redirect_stderr, redirect_stdout
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import level_candidate_report as report
from level_accepted_shapes import units_text


def shape(name, size, modules=1, copies=1, matched=0, symbol="", kind="function"):
    functions = copies if kind == "function" else 0
    return {"home": "shared" if modules > 1 else "frontend", "name": name,
            "kind": kind, "size": size, "copies": copies, "matched_copies": matched,
            "functions": functions, "matched_functions": matched if functions else 0,
            "modules": modules, "source": f"src/{name}.c" if matched else "", "symbol": symbol, "file": "",
            "fakematch_copies": 0}


class CandidateReportTests(unittest.TestCase):
    def setUp(self):
        scratch = tempfile.TemporaryDirectory()
        self.addCleanup(scratch.cleanup)
        directory = Path(scratch.name)
        self.catalogue = directory / "shape_units.tsv"
        self.status = directory / "status.json"
        self.catalogue.write_text(units_text([
            shape("LEVEL_01_000100", 200, modules=19, copies=3, matched=1, symbol="Name"),
            shape("LEVEL_01_000200", 64, modules=20),
            shape("FRONTEND_000300", 400, matched=1),
            shape("FRONTEND_000400", 12, kind="fragment"),
            shape("alignment_padding", 4, kind="padding"),
            shape("code_without_function_bounds", 8, kind="unbounded"),
        ]), encoding="utf-8")

    def run_report(self, *args):
        with patch.object(report, "UNITS", self.catalogue), redirect_stdout(io.StringIO()) as out:
            report.main(["--json", *args])
        return json.loads(out.getvalue())["selected"]

    def test_partial_shape_and_exclusions(self):
        selected = self.run_report()
        self.assertEqual([row["name"] for row in selected], ["LEVEL_01_000100", "LEVEL_01_000200"])
        self.assertEqual(selected[0]["remaining_functions"], 2)
        self.assertEqual(selected[0]["unmatched_shape_bytes"], 400)
        self.assertEqual(selected[0]["modules"], 19)

    def test_filters_sort_and_limit(self):
        self.assertEqual(self.run_report("--sort", "modules", "--limit", "1")[0]["size"], 64)
        self.assertEqual(self.run_report("--named", "--min-modules", "19")[0]["size"], 200)
        self.assertEqual(self.run_report("--named", "--max-size", "100"), [])
        self.assertEqual(self.run_report("--min-size", "65")[0]["size"], 200)

    def test_text_flags_the_accepted_representative(self):
        with patch.object(report, "UNITS", self.catalogue), redirect_stdout(io.StringIO()) as out:
            report.main(["--named"])
        row = out.getvalue().splitlines()[-1].split()
        self.assertEqual(row, ["LEVEL_01_000100", "200", "19", "2", "400", "yes", "Name"])

    def test_status_checks_the_unfiltered_catalogue(self):
        levels = {"level_map_bytes": 1084, "accepted_level_map_bytes": 600,
                  "level_map_functions": 5, "accepted_level_map_functions": 2}
        self.status.write_text(json.dumps({"levels": levels}), encoding="utf-8")
        self.assertEqual(len(self.run_report("--check-status", str(self.status), "--limit", "1")), 1)
        levels["level_map_bytes"] += 1
        self.status.write_text(json.dumps({"levels": levels}), encoding="utf-8")
        with self.assertRaises(SystemExit) as error, redirect_stderr(io.StringIO()) as stderr:
            self.run_report("--check-status", str(self.status))
        self.assertEqual(error.exception.code, 2)
        self.assertIn("disagree on level_map_bytes", stderr.getvalue())


if __name__ == "__main__":
    unittest.main()
