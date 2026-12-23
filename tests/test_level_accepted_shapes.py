"""Accepted level bodies are counted by the level denominator's own shape rule."""

from __future__ import annotations

import copy
import json
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from level_accepted_shapes import (OUTPUT, PADDING, RESIDUE, UNBOUNDED,  # noqa: E402
                                   accepted_counts, check_summary, covering_source, map_totals,
                                   outside_units,
                                   residual_pieces, shape_unit_rows, whole_units)


class LevelAcceptedShapesTests(unittest.TestCase):
    def test_address_variants_of_one_shape_count_once_per_module(self) -> None:
        keys = [("A", 8, "shape_x"), ("B", 8, "shape_x"), ("C", 8, "shape_x"),
                ("A", 12, "shape_y"), ("A", 12, "shape_y")]
        self.assertEqual(accepted_counts(keys), {
            "accepted_masked_shape_groups": 2,
            "accepted_masked_max_per_module_bytes": 8 + 2 * 12,
            "accepted_masked_max_per_module_units": 3,
        })

    def test_committed_summary_matches_tables_and_stays_within_denominator(self) -> None:
        summary = json.loads(OUTPUT.read_text(encoding="utf-8"))
        check_summary(summary)
        self.assertLessEqual(summary["accepted_unit_masked_max_per_module_units"],
                             summary["candidate_masked_max_per_module_units"])
        stale = copy.deepcopy(summary)
        stale["bodies_table_sha256"] = "0" * 64
        with self.assertRaisesRegex(ValueError, "stale or exceeds"):
            check_summary(stale)
        inflated = copy.deepcopy(summary)
        inflated["accepted_masked_max_per_module_units"] = (
            summary["candidate_masked_max_per_module_units"] + 1)
        inflated["accepted_unit_masked_max_per_module_units"] = (
            summary["candidate_masked_max_per_module_units"] + 1)
        with self.assertRaisesRegex(ValueError, "stale or exceeds"):
            check_summary(inflated)
        for change in (summary["accepted_placements_by_module"]["LEVEL_01.REL"] + 1, -1, None):
            wrong = copy.deepcopy(summary)
            beyond = wrong["accepted_placements_outside_units_by_module"]
            if change is None:
                del beyond["LEVEL_01.REL"]
            else:
                beyond["LEVEL_01.REL"] = change
            with self.subTest(change=change), self.assertRaisesRegex(ValueError, "stale or exceeds"):
                check_summary(wrong)
        # Placements inside the units may not outnumber them, whatever lies outside.
        crowded = copy.deepcopy(summary)
        crowded["candidate_units_by_module"]["LEVEL_01.REL"] = (
            summary["accepted_placements_by_module"]["LEVEL_01.REL"]
            - summary["accepted_placements_outside_units_by_module"]["LEVEL_01.REL"] - 1)
        crowded["candidate_units_by_module"]["LEVEL_02.REL"] += (
            summary["candidate_units_by_module"]["LEVEL_01.REL"]
            - crowded["candidate_units_by_module"]["LEVEL_01.REL"])
        with self.assertRaisesRegex(ValueError, "stale or exceeds"):
            check_summary(crowded)

    def test_accepted_code_beside_the_units_is_counted_apart(self) -> None:
        units = [(0x00, 0x20), (0x40, 0x60), (0x60, 0x80)]
        accepted = [(0x00, 0x20, "src/a.c"), (0x20, 0x30, "src/b.c"), (0x40, 0x80, "src/c.c"),
                    (0x88, 0x90, "src/d.c")]
        self.assertEqual(outside_units(accepted, units), {0x20, 0x88})
        self.assertEqual(outside_units(accepted, []), {0x00, 0x20, 0x40, 0x88})
        self.assertEqual(outside_units([], units), set())

    def test_code_outside_units_splits_into_pieces_padding_and_unbounded(self) -> None:
        data = bytearray(b"\x27" * 0xA0)   # addiu words, no branch
        data[0x18:0x20] = bytes(8)
        data[0x38:0x40] = bytes(8)
        static = [{"start": "0x00", "limit": "0x20", "status": "bounded_candidate"},
                  {"start": "0x20", "limit": "0x40", "status": "no_return"},
                  {"start": "0x40", "limit": "0x60", "status": "nonzero_tail"},
                  {"start": "0x60", "limit": "0x80", "status": "no_return"},
                  {"start": "0x80", "limit": "0xA0", "status": "bounded_candidate"}]
        units = [(0x00, 0x18), (0x40, 0x50), (0x80, 0x98)]
        pieces, padding, unbounded = residual_pieces(
            bytes(data), static, units, [(0x60, 0x70, "src/x.c")], [(0x80, 0x98)], set())
        # A no_return entry is a candidate function, the code after a last return
        # a fragment, also after a whole function; accepted C is its own piece;
        # zeros are padding. Every byte lands in exactly one place.
        self.assertEqual(pieces, [(0x20, 0x18, True, ""), (0x50, 0x10, False, ""),
                                  (0x60, 0x10, True, "src/x.c"), (0x70, 0x10, False, ""),
                                  (0x98, 0x08, False, "")])
        self.assertEqual((padding, unbounded), (16, 0))
        self.assertEqual(sum(b - a for a, b in units) + sum(p[1] for p in pieces)
                         + padding + unbounded, len(data))
        # Linker residue is taken out like a unit; the code around it stays.
        pieces, padding, unbounded = residual_pieces(
            bytes(data), static, sorted([*units, (0x20, 0x28), (0x50, 0x60)]),
            [(0x60, 0x70, "src/x.c")], [(0x80, 0x98)], set())
        self.assertEqual(pieces, [(0x28, 0x10, False, ""), (0x60, 0x10, True, "src/x.c"),
                                  (0x70, 0x10, False, ""), (0x98, 0x08, False, "")])

    def test_a_whole_function_replaces_the_units_cut_at_its_labels(self) -> None:
        # The last label's unit runs on into the code after the function.
        units = [(0x00, 0x18), (0x40, 0x48), (0x48, 0x50), (0x50, 0x70), (0x80, 0x98)]
        self.assertEqual(whole_units(units, [(0x40, 0x60)]),
                         [(0x00, 0x18), (0x40, 0x60), (0x80, 0x98)])
        self.assertEqual(whole_units(units, []), units)
        with self.assertRaisesRegex(ValueError, "runs into the function at 0x000010"):
            whole_units(units, [(0x10, 0x60)])

    def test_map_rows_count_each_shape_once_at_its_largest_multiplicity(self) -> None:
        front = "src/levels/frontend/FRONTEND_000108.c"
        level = "src/levels/01_pokitaru/LEVEL_01_000300.c"
        placements = [("FRONTEND.REL", 0x100, 8, "x", True, ""),
                      ("FRONTEND.REL", 0x108, 8, "x", True, front),
                      ("LEVEL_01.REL", 0x200, 8, "x", True, ""),
                      ("LEVEL_01.REL", 0x300, 12, "y", True, level),
                      ("LEVEL_01.REL", 0x30C, 4, "z", False, level)]
        evidence = {("FRONTEND.REL", 0x100): ("Twin__Fv", "CORE/a.cpp"),
                    ("FRONTEND.REL", 0x108): ("Twin__Fv", ""),
                    ("LEVEL_01.REL", 0x200): ("Twin__Fv", "CORE/b.cpp"),
                    ("LEVEL_01.REL", 0x300): ("", "CORE/c.cpp")}

        def labels(module: str, offset: int) -> tuple[str, str]:
            return evidence.get((module, offset), ("", ""))

        rows = shape_unit_rows(placements, {"FRONTEND.REL": (0, 0), "LEVEL_01.REL": (8, 4)},
                               ["FRONTEND.REL", "LEVEL_01.REL"], labels)
        common = {"modules": 1, "matched_functions": 0, "symbol": "", "file": "", "fakematch_copies": 0}
        self.assertEqual(rows, [
            {"home": "01_pokitaru", "name": "LEVEL_01_000300", "kind": "function", "size": 12,
             "copies": 1, "matched_copies": 1, "functions": 1, "matched_functions": 1,
             "modules": 1, "source": level, "symbol": "", "file": "CORE/c.cpp", "fakematch_copies": 0},
            {**common, "home": "01_pokitaru", "name": "LEVEL_01_00030C", "kind": "fragment",
             "size": 4, "copies": 1, "matched_copies": 1, "functions": 0, "source": level},
            {**common, "home": "01_pokitaru", "name": PADDING, "kind": "padding", "size": 8,
             "copies": 1, "matched_copies": 0, "functions": 0, "source": ""},
            {**common, "home": "01_pokitaru", "name": UNBOUNDED, "kind": "unbounded",
             "size": 4, "copies": 1, "matched_copies": 0, "functions": 0, "source": ""},
            # Every placement names the same twin; the cited files disagree.
            {"home": "shared", "name": "FRONTEND_000108", "kind": "function", "size": 8,
             "copies": 2, "matched_copies": 1, "functions": 2, "matched_functions": 1,
             "modules": 2, "source": front, "symbol": "Twin__Fv", "file": "", "fakematch_copies": 0},
        ])
        unlabelled = shape_unit_rows(placements, {"FRONTEND.REL": (0, 0), "LEVEL_01.REL": (8, 4)},
                                     ["FRONTEND.REL", "LEVEL_01.REL"])
        self.assertEqual([(row["symbol"], row["file"]) for row in unlabelled], [("", "")] * 5)
        totals = map_totals(rows)
        # Zero alignment padding is not code: 44 bytes of rows, 36 of code.
        self.assertEqual((totals["map_bytes"], totals["map_matched_bytes"]), (36, 24))
        self.assertEqual(totals["map_padding_bytes"], 8)
        self.assertEqual((totals["map_functions"], totals["map_matched_functions"]), (3, 2))
        # The residue of removed functions keeps its row and leaves the code.
        left = shape_unit_rows(placements, {"FRONTEND.REL": (0, 0, 0), "LEVEL_01.REL": (8, 4, 16)},
                               ["FRONTEND.REL", "LEVEL_01.REL"], labels)
        self.assertEqual([row for row in left if row not in rows], [
            {**common, "home": "01_pokitaru", "name": RESIDUE, "kind": "residue", "size": 16,
             "copies": 1, "matched_copies": 0, "functions": 0, "source": ""}])
        self.assertEqual(map_totals(left), {**totals, "map_rows": 6, "map_residue_bytes": 16})
        spans = {"LEVEL_01.REL": [(0x304, 0x310, "src/levels/01_pokitaru/LEVEL_01_000304.c")]}
        with self.assertRaisesRegex(ValueError, "part of a candidate unit"):
            covering_source(spans, {"LEVEL_01.REL": [0x304]}, "LEVEL_01.REL", 0x300, 12)

    def test_a_mark_of_any_copy_counts_the_whole_unit(self) -> None:
        a, b = "LEVEL_01.REL", "LEVEL_02.REL"
        plain, marked = "src/levels/shared/LEVEL_01_000100.c", "src/levels/02_ryllus/LEVEL_02_000200.c"
        placements = [(a, 0x100, 8, "x", True, plain), (a, 0x108, 8, "x", True, plain),
                      (b, 0x200, 8, "x", True, marked), (b, 0x300, 12, "y", True, plain)]
        rows = shape_unit_rows(placements, {a: (0, 0, 0), b: (0, 0, 0)}, [a, b], marked=frozenset({marked}))
        self.assertEqual({row["name"]: (row["source"], row["fakematch_copies"]) for row in rows},
                         {"LEVEL_01_000100": (plain, 1), "LEVEL_02_000300": (plain, 0)})
        totals = map_totals(rows)
        self.assertEqual((totals["map_fakematch_functions"], totals["map_fakematch_bytes"]), (2, 16))

    def test_callback_roles_require_all_copies_to_agree(self) -> None:
        a, b = "LEVEL_01.REL", "LEVEL_02.REL"
        sites = [(a, 0x100, 32, "shared", True, ""), (b, 0x200, 32, "shared", True, "")]
        extras = {a: (0, 0), b: (0, 0)}
        order = [a, b]
        role = ("Acidbomb", "update")
        good = {(a, 0x100): role, (b, 0x200): role}
        base = shape_unit_rows(sites, extras, order)
        named = shape_unit_rows(sites, extras, order, callbacks=good)
        self.assertEqual(named[0]["callback_role"], role)
        self.assertEqual(map_totals(base), map_totals(named))
        for roles in ({(a, 0x100): role}, {**good, (b, 0x200): ("Other", "update")}):
            self.assertEqual(shape_unit_rows(sites, extras, order, callbacks=roles), base)
        twin = shape_unit_rows(sites, extras, order, labels=lambda *_: ("Original__Fv", ""),
                               callbacks=good)
        self.assertNotIn("callback_role", twin[0])

    def test_committed_map_closes_on_the_denominator(self) -> None:
        summary = json.loads(OUTPUT.read_text(encoding="utf-8"))
        broken = copy.deepcopy(summary)
        broken["map_matched_bytes"] += 4
        with self.assertRaisesRegex(ValueError, "does not close"):
            check_summary(broken)


if __name__ == "__main__":
    unittest.main()
