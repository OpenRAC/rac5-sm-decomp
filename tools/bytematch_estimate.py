"""Publish a clearly labelled, provisional objdiff v2 ByteMatch report.

The finished code is the accepted C and, as a category of its own, the original
assembly of config/handwritten_asm.tsv, which OpenRAC/rac1-decomp, rac2-decomp and
rac3-decomp count as finished too; the tool prints the exact C alone next to it, and
how many of its functions have a FAKEMATCH mark (config/fakematch.tsv).
The level denominator is the public optimistic masked-shape scenario and must be
revised as the role and boundary audits resolve its false equivalences.
"""

from __future__ import annotations

import argparse
import json
from pathlib import Path

from boot_trial_gate import accepted_body_bytes

ROOT = Path(__file__).resolve().parents[1]
STATUS = ROOT / "progress/status.json"
SHAPE = ROOT / "config/levels/shape_scenario_summary.json"
OUTPUT = ROOT / "build/bytematch/SCUS_976.15/report.json"


def _measures(total: int, matched: int, units: int = 1) -> dict:
    if total <= 0 or not 0 <= matched <= total:
        raise ValueError("invalid progress byte counts")
    percent = 100 * matched / total
    return {
        "total_code": str(total),
        "matched_code": str(matched),
        "matched_code_percent": percent,
        "fuzzy_match_percent": percent,
        "total_units": units,
    }


def report(status: dict, shape: dict) -> dict:
    if (status.get("format") != "rac5-scoped-progress-v1"
            or status.get("target") != "SCUS_976.15"
            or status.get("status") != "partial_verified"
            or status.get("overall_percent") is not None
            or status.get("bytematch_objdiff_ready") is not False):
        raise ValueError("expected the scoped, provisional RAC5 snapshot")
    if (shape.get("status") != "optimistic_masked_shapes_only"
            or shape.get("module_count") != 20
            or shape.get("bytematch_ready") is not False
            or shape.get("overall_percent") is not None):
        raise ValueError("expected the provisional 20-level shape audit")
    level_total = status["levels"]["level_map_bytes"]
    if (status["optimistic_shape_scenario"]["masked_max_per_module_bytes"]
            != shape["masked_max_per_module_scenario_bytes"]
            or not 0 < level_total <= shape["masked_max_per_module_scenario_bytes"]
            or status["levels"]["accepted_c_bytes_per_unique_source"] != 80
            or status["levels"]["accepted_c_bytes_by_placement"] != 1600
            or len(status["levels"]["placements"]) != 21):
        raise ValueError("progress and shape audit disagree")
    # Zero alignment padding and the residue of removed functions are not code
    # (config/boot/zero_padding.tsv, config/boot/linker_residue.tsv).
    boot_total = (status["boot"]["code_bytes"] - status["boot"]["zero_padding_bytes"]
                  - status["boot"]["linker_residue_bytes"])
    boot_matched = status["boot"]["accepted_c_bytes"]
    if (status["levels"]["accepted_frontend_c_bytes"] != 476
            or status["levels"]["accepted_frontend_functions"] != ["func_00002F80"]):
        raise ValueError("frontend C scope changed")
    # The 20 retained level modules include FRONTEND.REL, so the frontend's
    # candidate code is already inside the level total: every candidate interval
    # byte split into candidate functions, fragments, padding and unbounded code,
    # each relocation-masked shape counted once at its largest per-module
    # multiplicity (config/levels/shape_units.tsv). A piece counts as matched
    # when accepted C covers all of its bytes; the shared and frontend C
    # functions are placements of that table like any other accepted body.
    level_matched = status["levels"]["accepted_level_map_bytes"]
    # Linker alignment following a complete C body earns no matching credit.
    boot_accepted = accepted_body_bytes()
    if (status["boot"]["code_bytes"] != 498900
            or not 0 <= status["boot"]["zero_padding_bytes"] < 498900
            or boot_matched != boot_accepted):
        raise ValueError("accepted boot scope changed")
    if (shape["masked_max_per_module_bytes"]
            + shape["unrepresented_bytes_kept_unique"]
            != shape["masked_max_per_module_scenario_bytes"]):
        raise ValueError("optimistic level accounting does not close")

    # Original assembly is finished code, but never C (tools/handwritten_asm.py).
    original = status["original_assembly"]
    if original["counted_as_c"] is not False:
        raise ValueError("original assembly may not count as C")
    boot_finished = boot_matched + original["boot_bytes"]
    level_finished = level_matched + original["level_bytes"]
    assembly = original["boot_bytes"] + original["level_bytes"]

    # The C with a FAKEMATCH mark is a part of the accepted C.
    mark = status["fakematch"]
    marked = mark["boot_bytes"] + mark["level_bytes"]
    if (mark["counted_as_c"] is not True or mark["boot_bytes"] > boot_matched
            or mark["level_bytes"] > level_matched):
        raise ValueError("C with a FAKEMATCH mark must be a part of the accepted C")

    boot = _measures(boot_total, boot_finished)
    levels = _measures(level_total, level_finished)
    units = [
        {"name": "Boot .text code (measured scope, zero padding excluded)", "measures": boot,
         "metadata": {"progress_categories": ["boot_measured"]}},
        {"name": "Levels and frontend (optimistic masked-shape estimate; accepted "
                 "C by covered candidate shape, and original assembly)",
         "measures": levels,
         "metadata": {"progress_categories": ["levels_optimistic"]}},
    ]
    return {
        "version": 2,
        "measures": _measures(boot_total + level_total, boot_finished + level_finished,
                              units=2),
        "units": units,
        "categories": [
            {"id": "boot_measured", "name": "Boot .text code (measured scope, zero padding excluded)",
             "measures": boot},
            {"id": "levels_optimistic",
             "name": "Levels and frontend (optimistic masked-shape estimate)",
             "measures": levels},
            *([{"id": "fakematch",
                "name": f"Exact C with a FAKEMATCH mark ({mark['sites']:,} sites; part of the C)",
                "measures": _measures(marked, marked)}] if marked else []),
            {"id": "original_assembly", "name": "Original assembly (finished, not C)",
             "measures": _measures(assembly, assembly)},
        ],
    }


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--write", action="store_true")
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    if args.write == args.check:
        parser.error("choose exactly one of --write or --check")
    status = json.loads(STATUS.read_text(encoding="utf-8"))
    payload = report(status,
                     json.loads(SHAPE.read_text(encoding="utf-8")))
    content = json.dumps(payload, indent=2) + "\n"
    if args.write:
        OUTPUT.parent.mkdir(parents=True, exist_ok=True)
        OUTPUT.write_text(content, encoding="utf-8")
    elif not OUTPUT.is_file() or OUTPUT.read_text(encoding="utf-8") != content:
        raise SystemExit("ByteMatch estimate is missing or stale")
    total, finished = (int(payload["measures"][key]) for key in ("total_code", "matched_code"))
    assembly = next(int(item["measures"]["matched_code"]) for item in payload["categories"]
                    if item["id"] == "original_assembly")
    mark = status["fakematch"]
    print(f"ByteMatch provisional estimate: {finished} / {total} code bytes finished; "
          f"exact C alone {finished - assembly} ({100 * (finished - assembly) / total:.2f}%), "
          f"of these {mark['boot_functions'] + mark['level_functions']} functions with a "
          f"FAKEMATCH mark ({mark['boot_bytes'] + mark['level_bytes']} bytes, {mark['sites']} sites), "
          f"original assembly {assembly}")


if __name__ == "__main__":
    main()
