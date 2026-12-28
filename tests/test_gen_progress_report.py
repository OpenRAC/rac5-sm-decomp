"""Tests for ByteMatch multi-version progress report generation and validation."""

from __future__ import annotations

import json
import sys
import unittest
from pathlib import Path
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import boot_trial_gate  # noqa: E402
import gen_progress_report  # noqa: E402
import versions  # noqa: E402
from level_source_layout import MODULE_DIRS  # noqa: E402
from boot_zero_padding import interior_alignment, read as boot_zero_padding  # noqa: E402
from fakematch import read_usa_table as read_fakematch  # noqa: E402
from handwritten_asm import summary as assembly_summary  # noqa: E402
from linker_residue import Residue, boot_residue_bytes  # noqa: E402


def code(item: dict) -> tuple[int, int]:
    return int(item["measures"]["total_code"]), int(item["measures"]["matched_code"])


class BootIntervalTests(unittest.TestCase):
    def test_accepted_bodies_inside_a_label_keep_the_unmatched_bytes(self) -> None:
        units = gen_progress_report.boot_interval_units(
            "labeled", 0x100, 0x140, [
                (0x108, "first", {"symbol": "first", "body_bytes": 16, "source_path": "src/boot/first.c"}),
                (0x124, "second_owner", {"symbol": "second", "body_bytes": 20, "source_path": "src/levels/shared/second_owner.c"}),
            ])
        self.assertEqual([row["name"] for row in units], [
            "boot/labeled", "boot/first", "boot/first.unlabeled_tail",
            "boot/second", "boot/second.unlabeled_tail",
        ])
        self.assertEqual([code(row) for row in units],
                         [(8, 0), (16, 16), (12, 0), (20, 20), (8, 0)])
        self.assertEqual(units[3]["metadata"]["source_path"], "src/levels/shared/second_owner.c")

    def test_body_cannot_overlap_another_body_or_the_interval_end(self) -> None:
        match = {"symbol": "overlap", "body_bytes": 16, "source_path": "src/boot/overlap.c"}
        for bodies in ([(0x108, "first", match), (0x114, "second", match)],
                       [(0x118, "late", match)]):
            with self.subTest(bodies=bodies):
                with self.assertRaisesRegex(ValueError, "overlaps or exceeds"):
                    gen_progress_report.boot_interval_units("labeled", 0x100, 0x120, bodies)

    def test_verified_alignment_inside_a_label_leaves_the_code_map(self) -> None:
        units = gen_progress_report.boot_interval_units("labeled", 0x100, 0x128, [
            (0x108, "body", {"symbol": "body", "body_bytes": 12, "interior_alignment": 4, "source_path": "src/boot/body.c"}),
        ])
        self.assertEqual([code(row) for row in units], [(8, 0), (12, 12), (16, 0)])

    def test_linker_residue_leaves_the_code_map(self) -> None:
        body = (0x108, "body", {"symbol": "body", "body_bytes": 12, "source_path": "src/boot/body.c"})
        # Behind the body only residue: no tile. Behind the residue code: that code.
        for residue, tail in (((Residue(0x114, 0x130, 2),), []),
                              ((Residue(0x114, 0x120, 1),), [(8, 0)]), ((), [(20, 0)])):
            units = gen_progress_report.boot_interval_units("labeled", 0x100, 0x128, [body], residue)
            self.assertEqual([code(row) for row in units], [(8, 0), (12, 12), *tail])
        units = gen_progress_report.boot_interval_units(
            "labeled", 0x100, 0x128, [], (Residue(0x118, 0x130, 2),))
        self.assertEqual([code(row) for row in units], [(24, 0)])
        # A gap that begins with residue starts at the code behind it.
        spans = gen_progress_report.boot_interval_spans(
            "labeled", 0x100, 0x128, [body], (Residue(0x114, 0x120, 1),))
        self.assertEqual([span[:3] for span in spans], [
            ("boot/labeled", 0x100, 8), ("boot/body", 0x108, 12), ("boot/body.unlabeled_tail", 0x120, 8)])


class GenProgressReportTests(unittest.TestCase):
    def test_data_is_in_the_sums_and_has_no_unit(self):
        for version, path in gen_progress_report.REPORTS.items():
            with self.subTest(version=version):
                report = json.loads(path.read_text(encoding="utf-8"))
                rows = gen_progress_report.data_in_c.by_program(version)
                self.assertEqual(set(rows), {*MODULE_DIRS, versions.get(version).exe})
                self.assertFalse([u["name"] for u in report["units"] if u["name"].startswith("data/")])
                self.assertEqual(report["measures"]["total_units"], len(report["units"]))
                sums = {c["id"]: c["measures"] for c in report["categories"]}
                boot = rows[versions.get(version).exe]
                for field in ("total_data", "matched_data"):
                    everything = sum(int(r[field]) for r in rows.values())
                    self.assertEqual(int(report["measures"][field]), everything)
                    self.assertEqual(int(sums["boot"][field]), int(boot[field]))
                    self.assertEqual(int(sums["levels"][field]), everything - int(boot[field]))

    def test_program_data_keeps_code_and_weights_by_bytes(self):
        boot = [gen_progress_report.unit("boot/start", 20, 12, 1, 0, ["boot"])]
        levels = []
        figures = gen_progress_report.data_in_c.measures
        gen_progress_report.add_data(boot, levels, {"boot": figures(8, 4),
                                                    "LEVEL_01.REL": figures(12, 12)}, True)
        self.assertEqual(levels[0]["metadata"]["progress_categories"], ["level01_pokitaru", "levels"])
        self.assertEqual(boot[-1]["name"], "data/boot")
        totals = gen_progress_report.totals(boot + levels)
        self.assertEqual((totals["total_code"], totals["matched_code"]), ("20", "12"))
        self.assertEqual(totals["matched_data_percent"], 80)
        self.assertEqual(totals["total_data"], "20")
        self.assertEqual(totals["matched_data"], "16")

    @classmethod
    def setUpClass(cls) -> None:
        cls.us = gen_progress_report.generate_report(versions.get("us"))
        cls.summary = json.loads(gen_progress_report.ACCEPTED_SHAPES.read_text(encoding="utf-8"))
        cls.shape = json.loads(gen_progress_report.SHAPE.read_text(encoding="utf-8"))

    def test_generate_report_us(self) -> None:
        report = self.us
        self.assertEqual(report["version"], 2)
        m = report["measures"]
        self.assertEqual(m["total_code"], "5138984")
        self.assertEqual(m["matched_code"], "5138984")
        self.assertAlmostEqual(m["matched_code_percent"], 100.0000, places=4)
        self.assertEqual((m["matched_functions"], m["total_functions"]), (13301, 13301))
        self.assertEqual(m["total_units"], len(report["units"]))

        # The headline is the boot .text plus the level code map, which
        # already holds FRONTEND.REL, and the accepted C they cover. The map
        # splits every retained candidate interval byte and can only shrink the
        # optimistic shape scenario.
        boot = boot_trial_gate.accepted_body_bytes()
        trailing = boot_zero_padding()
        padding = sum(trailing.values()) + sum(interior_alignment(trailing).values())
        self.assertEqual(padding, 4032)
        self.assertEqual(int(m["total_code"]), 498900 - padding - boot_residue_bytes()
                         + self.summary["map_bytes"])
        self.assertEqual(self.summary["map_raw_bytes"],
                         self.shape["retained_candidate_interval_bytes"])
        self.assertLessEqual(self.summary["map_bytes"],
                             self.shape["masked_max_per_module_scenario_bytes"])
        # Finished code is that C and the original assembly, which is never C.
        assembly = assembly_summary()
        c_bytes = boot + self.summary["map_matched_bytes"]
        self.assertEqual(int(m["matched_code"]),
                         c_bytes + assembly["boot_bytes"] + assembly["level_bytes"])
        part = gen_progress_report.split(report)
        self.assertEqual(part["c_bytes"], c_bytes)
        self.assertEqual(part["c_functions"], len(boot_trial_gate.accepted_matches())
                         + self.summary["map_matched_functions"])
        self.assertIn(f"exact C alone {100 * c_bytes / part['total_bytes']:.2f}%",
                      gen_progress_report.split_line(report))
        # The C with a FAKEMATCH mark is a part of that C; the line names it too.
        self.assertIn(f"of these {part['fakematch_functions']:,} functions with a FAKEMATCH mark "
                      f"({part['fakematch_bytes']:,} bytes, {len(read_fakematch()):,} sites)",
                      gen_progress_report.split_line(report))
        self.assertLessEqual(part["fakematch_bytes"], part["c_bytes"])
        status = json.loads(gen_progress_report.STATUS.read_text(encoding="utf-8"))["fakematch"]
        self.assertEqual(part["fakematch_functions"], status["boot_functions"] + status["level_functions"])
        self.assertEqual(part["fakematch_bytes"], status["boot_bytes"] + status["level_bytes"])

        # The accepted tables still agree with the scoped snapshot.
        _by_module, unique_bytes, unique_sources = gen_progress_report.accepted_us_level_bodies(
            json.loads(gen_progress_report.STATUS.read_text(encoding="utf-8"))
        )
        self.assertEqual(unique_bytes, 31649804)
        self.assertEqual(unique_sources, 86888)

    def test_map_tiles_follow_the_source_tree_and_sum_to_the_headline(self) -> None:
        units = self.us["units"]
        names = [item["name"] for item in units]
        self.assertEqual(len(set(names)), len(names))
        homes = {f"levels/{d}" for d in MODULE_DIRS.values()} | {"levels/shared"}
        for name in names:
            # boot/<symbol>, or levels/<home>/[<original file folders>/]<label>.
            self.assertTrue(name.count("/") == 1 and name.startswith("boot/")
                            or "/".join(name.split("/")[:2]) in homes, name)
        # Boot twins name their tiles; cited source files group them.
        self.assertIn("levels/shared/Quat_Slerp__FP4QUATPC4QUATT1f", names)
        acidbomb = next(item for item in units if item["name"] ==
                        "levels/shared/Acidbomb_activate.LEVEL_01_1366F0")
        self.assertEqual(acidbomb["functions"][0]["name"], "func_1366F0")
        self.assertEqual(acidbomb["metadata"]["source_path"],
                         "src/levels/shared/LEVEL_01_1366F0.c")
        self.assertTrue(any(name.startswith("levels/shared/CORE/Breakable/") for name in names))
        self.assertEqual(sum(code(item)[0] for item in units),
                         int(self.us["measures"]["total_code"]))
        self.assertEqual(sum(code(item)[1] for item in units),
                         int(self.us["measures"]["matched_code"]))
        # Matched tiles are whole functions with their source; the map has
        # matched, unmatched and only a few partly matched tiles.
        whole = [item for item in units if code(item)[0] == code(item)[1] > 0]
        self.assertGreater(len(whole), 4000)
        partial = [item for item in units if 0 < code(item)[1] < code(item)[0]]
        self.assertLess(len(partial), 100)
        for item in whole:
            if item["measures"]["total_functions"]:
                source = item["metadata"]["source_path"]
                self.assertTrue((ROOT / source).is_file(), source)
                self.assertTrue(item["functions"][0]["name"])

    def test_categories_partition_the_map(self) -> None:
        categories = {c["id"]: c for c in self.us["categories"]}
        self.assertEqual(code(categories["boot"])[0] + code(categories["levels"])[0],
                         int(self.us["measures"]["total_code"]))
        assembly = categories[gen_progress_report.ASSEMBLY]
        self.assertEqual(code(assembly)[0], code(assembly)[1])
        self.assertIn("not C", assembly["name"])
        marked = categories[gen_progress_report.FAKEMATCH]
        self.assertEqual(code(marked)[0], code(marked)[1])
        self.assertIn("part of the C", marked["name"])
        parts = [c for key, c in categories.items()
                 if key not in ("boot", "levels", gen_progress_report.ASSEMBLY,
                                gen_progress_report.FAKEMATCH)]
        self.assertEqual(len(parts), len(MODULE_DIRS) + 1)
        self.assertEqual(sum(code(c)[0] for c in parts), code(categories["levels"])[0])
        self.assertEqual(sum(code(c)[1] for c in parts), code(categories["levels"])[1])
        self.assertIn("LEVEL_21.REL", categories["level15_giant_clank_metalis"]["name"])
        self.assertNotIn("level21_giant_clank_space", categories)

    def test_a_marked_source_puts_its_unit_into_the_category(self) -> None:
        match = {"symbol": "body", "body_bytes": 12, "source_path": "src/boot/body.c"}
        for marked, wanted in (({}, ["boot"]), ({"src/boot/body.c": 2}, ["boot", "fakematch"])):
            with patch.object(gen_progress_report, "marked_sources", return_value=marked):
                units = gen_progress_report.boot_interval_units("body", 0x100, 0x114, [(0x100, "body", match)])
            self.assertEqual(units[0]["metadata"]["progress_categories"], wanted)
            self.assertEqual(units[1]["metadata"]["progress_categories"], ["boot"])

    def test_original_assembly_is_a_whole_unit_without_accepted_c(self) -> None:
        units = [gen_progress_report.unit("boot/a", 16, 0, 1, 0, ["boot"]),
                 gen_progress_report.unit("boot/a.unlabeled_tail", 8, 0, 0, 0, ["boot"]),
                 gen_progress_report.unit("boot/c", 4, 4, 1, 1, ["boot"], "src/boot/c.c")]
        out = gen_progress_report.assembly_units(units, {"boot/a", "boot/a.unlabeled_tail"})
        self.assertEqual([code(item) for item in out], [(16, 16), (8, 8), (4, 4)])
        self.assertEqual([item["metadata"]["progress_categories"] for item in out],
                         [["boot", "original_assembly"]] * 2 + [["boot"]])
        self.assertEqual(out[0]["metadata"]["source_path"], "config/handwritten_asm.tsv")
        self.assertEqual(out[0]["functions"][0]["name"], "a")
        self.assertNotIn("functions", out[1])
        with self.assertRaisesRegex(ValueError, "accepted C lies"):
            gen_progress_report.assembly_units(units, {"boot/c"})
        with self.assertRaisesRegex(ValueError, "without a report unit"):
            gen_progress_report.assembly_units(units, {"boot/b"})

    def test_level_unit_names_use_symbols_and_original_files(self) -> None:
        def row(name: str, symbol: str = "", file: str = "", kind: str = "function",
                home: str = "shared") -> dict[str, object]:
            return {"home": home, "name": name, "kind": kind, "symbol": symbol, "file": file}

        table = [row("FRONTEND_000100", "Twin__Fv", "CORE/Breakable.cpp"),
                 row("LEVEL_01_000200", "Same__Fv"), row("LEVEL_01_000300", "Same__Fv"),
                 row("LEVEL_01_000400", file="CORE/Player/grindrail.cpp"),
                 row("LEVEL_01_000500", file="CORE/header.h"),
                 row("alignment_padding", kind="padding", home="01_pokitaru"),
                 row("code_without_function_bounds", kind="unbounded", home="01_pokitaru")]
        self.assertEqual(gen_progress_report.level_unit_names(table), [
            "levels/shared/CORE/Breakable/Twin__Fv",
            "levels/shared/Same__Fv.LEVEL_01_000200",
            "levels/shared/Same__Fv.LEVEL_01_000300",
            "levels/shared/CORE/Player/grindrail/LEVEL_01_000400",
            "levels/shared/LEVEL_01_000500",
            "levels/01_pokitaru/code_without_function_bounds"])
        # A label may not also be a folder of another tile.
        with self.assertRaisesRegex(ValueError, "unique leaves"):
            gen_progress_report.level_unit_names(
                [row("LEVEL_01_000100", "CORE"), row("LEVEL_01_000200", file="CORE/x.cpp")])

    def test_function_names_come_from_definitions(self) -> None:
        self.assertEqual(gen_progress_report.definition_start("int f(int (*g)(int))"), 4)
        self.assertIsNone(gen_progress_report.definition_start("int x[] ="))
        self.assertIsNone(gen_progress_report.definition_start("struct s"))

    def test_generate_report_pal(self) -> None:
        pal_v = versions.get("pal")
        report = gen_progress_report.generate_report(pal_v)
        self.assertEqual(report["version"], 2)
        m = report["measures"]
        directory = gen_progress_report.ROOT / "config/versions/pal"
        if (directory / "status.json").is_file():
            self.assertGreater(m["total_functions"], 0)
            self.assertGreater(m["matched_functions"], 0)
            # The units have the code; the data is in the sums alone.
            self.assertEqual({k: v for k, v in m.items() if "data" not in k},
                             gen_progress_report.totals(report["units"]))
            return
        self.assertEqual(m["total_code"], str(499156 + self.summary["map_bytes"]))
        self.assertEqual(m["matched_code"], "0")
        self.assertEqual(m["matched_code_percent"], 0)
        self.assertEqual((m["matched_functions"], m["total_functions"]), (0, 0))
        self.assertTrue(all(u["measures"]["matched_code"] == "0" for u in report["units"]))

    def test_committed_reports_are_json_and_current(self) -> None:
        for path in gen_progress_report.REPORTS.values():
            json.loads(path.read_text(encoding="utf-8"))
        self.assertTrue(gen_progress_report.check_reports())


if __name__ == "__main__":
    unittest.main()
