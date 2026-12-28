#!/usr/bin/env python3
"""Generate a scoped RAC5 progress snapshot from private gate receipts.

The public snapshot contains metadata, hashes and qualified C coverage only.
It is not an objdiff/ByteMatch report: level function boundaries and unique
shared-code accounting are not yet qualified.

The same snapshot renders the summary table this tool prints. The README shows
only ByteMatch badges, so progress never needs a README commit.
"""

from __future__ import annotations

import argparse
import csv
import hashlib
import json
from collections import defaultdict
from pathlib import Path

import data_in_c
from boot_assembly import TEXT_SIZE
from boot_c_campaign import accepted_replacements, source_path
from boot_trial_gate import accepted_matches
from boot_zero_padding import OUTPUT as BOOT_ZERO_PADDING
from boot_zero_padding import interior_alignment
from boot_zero_padding import read as boot_zero_padding
from bytematch_estimate import report as bytematch_report
from fakematch import TABLE as FAKEMATCH_TABLE
from fakematch import marked_sources, read_usa_table as read_fakematch
from handwritten_asm import TABLE as ORIGINAL_ASSEMBLY
from handwritten_asm import summary as original_assembly
from level_context_translation import check_summary as check_context_summary
from level_role_graph import check_summary as check_role_summary
from level_program_gate import MEASURED_LOADS
from level_shape_scenario import check_summary as check_shape_summary
from level_accepted_shapes import OUTPUT as ACCEPTED_SHAPES
from level_accepted_shapes import check_summary as check_accepted_shapes
from level_switch_bodies import check_summary as check_switch_summary
from linker_residue import BOOT_TABLE as BOOT_LINKER_RESIDUE
from linker_residue import boot_residue_bytes

ROOT = Path(__file__).resolve().parent.parent
OUTPUT = ROOT / "progress/status.json"
BOOT_GATE = ROOT / "build/boot-trial-gate/report.json"
LEVEL_GATE = ROOT / "build/level-program-gate/report.json"
LEVEL_C_GATE = ROOT / "build/level-c-gate/report.json"
BODIES = ROOT / "config/levels/bodies.tsv"
BODY_SOURCES = ROOT / "config/levels/body_sources.tsv"
CODE_CATALOGUE = ROOT / "config/levels/code_intervals.tsv"
MODULE_CATALOGUE = ROOT / "config/levels/modules.tsv"
PROFILE = ROOT / "config/boot/compiler_trial.json"
CFLAGS = ROOT / "config/cflags.txt"
LEVEL_PROFILE = ROOT / "config/levels/compiler_trial.json"
FUNCTION_INVENTORY = ROOT / "config/levels/function_inventory_summary.json"
GHIDRA_CROSSCHECK = ROOT / "config/levels/ghidra_crosscheck_summary.json"
TRANSLATION_FAMILIES = ROOT / "config/levels/translation_families_summary.json"
FLOW_RANGES = ROOT / "config/levels/flow_range_summary.json"
FULL_MODULE_FLOW = ROOT / "config/levels/full_module_flow_summary.json"
SPLIT_DEDUPE = ROOT / "config/levels/split_dedupe_summary.json"
SHAPE_SCENARIO = ROOT / "config/levels/shape_scenario_summary.json"
SWITCH_BODY = ROOT / "config/levels/switch_body_summary.json"
CONTEXT_TRANSLATION = ROOT / "config/levels/context_translation_summary.json"
ROLE_GRAPH = ROOT / "config/levels/role_graph_summary.json"
TARGET = ROOT / "config/target.json"


def digest(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def normalized_source_digest(path: Path) -> str:
    return hashlib.sha256(path.read_text(encoding="utf-8")
                          .replace("\r\n", "\n").encode("utf-8")).hexdigest()


def records(path: Path) -> list[dict[str, str]]:
    with path.open(encoding="utf-8", newline="") as file:
        return list(csv.DictReader((line for line in file if not line.startswith("#")),
                                   delimiter="\t"))


def fakematch_summary(accepted_shapes: dict[str, object]) -> dict[str, object]:
    """The accepted C with a FAKEMATCH mark, by the units that the C itself is counted in."""
    rows = read_fakematch()
    marked = marked_sources()
    sources = {item.name: source_path(item.name).relative_to(ROOT).as_posix()
               for item in accepted_replacements()}
    boot = [row for row in accepted_matches() if sources[row["owner"]] in marked]
    kinds: dict[str, int] = defaultdict(int)
    for _file, _function, kind, _reason in rows:
        kinds[kind] += 1
    return {
        "counted_as_c": True,
        "sites": len(rows),
        "sites_by_kind": dict(sorted(kinds.items())),
        "sources": len(marked),
        "boot_functions": len(boot),
        "boot_bytes": sum(row["body_bytes"] for row in boot),
        "level_functions": accepted_shapes["map_fakematch_functions"],
        "level_bytes": accepted_shapes["map_fakematch_bytes"],
    }


def public_evidence(boot: dict[str, object], level: dict[str, object],
                    level_c: dict[str, object]) -> dict[str, object]:
    # A gate run with --unpinned-tools checks a change but qualifies nothing.
    for name, report in (("boot", boot), ("shared-level C", level_c)):
        if report.get("qualifying_tools") is False:
            raise ValueError(f"private {name} gate ran with --unpinned-tools; "
                             "rerun it with the pinned tools")
    matches = accepted_matches()
    if (boot.get("status") != "passed_boot_only"
            or boot.get("raw_load_and_header_exact") is not True
            or boot.get("whole_elf_exact") is not True
            or boot.get("counted_matches") != len(matches)
            or boot.get("counted_bytes") != sum(row["body_bytes"] for row in matches)
            or boot.get("accepted_functions") != [row["symbol"] for row in matches]):
        raise ValueError("private boot gate has no qualifying accepted result")
    if (level.get("status") != "passed_assembly_only"
            or level.get("counted_matches") != 0
            or not isinstance(level.get("modules"), list)):
        raise ValueError("private level-program gate is incomplete")
    if (level_c.get("status") != "passed_shared_frontend_and_level_bodies"
            or level_c.get("accepted_functions") !=
            ["func_00000100", "func_shared_zero_buffer", "func_00002F80"]
            or level_c.get("counted_matches") != 3
            or level_c.get("unique_body_bytes") != 556
            or level_c.get("matched_placement_bytes") != 2076
            or level_c.get("frontend_accepted") != {
                "module": "FRONTEND.REL", "offset": 0x2F80,
                "body_bytes": 476, "direct_callers": 4,
                "module_sha256": next(row["sha256"] for row in records(MODULE_CATALOGUE)
                                      if row["path"] == "LVL/FRONTEND.REL")}
            or not isinstance(level_c.get("placements"), list)
            or not isinstance(level_c.get("bodies"), dict)):
        raise ValueError("private shared-level C gate is incomplete")
    keys = ("module", "size", "sha256", "code_interval_bytes",
            "code_interval_sha256", "measured_base", "relocated_sha256",
            "missing_imports_resolved_to_zero", "counted_matches")
    checked_modules = []
    for row in level["modules"]:
        if not isinstance(row, dict) or any(key not in row for key in keys):
            raise ValueError("level gate receipt lacks measured fields")
        checked_modules.append({key: row[key] for key in keys})
    return {
        "boot": {key: boot[key] for key in
                 ("status", "raw_load_and_header_exact", "whole_elf_exact",
                  "profile", "boot_sha256", "raw_load_size", "raw_load_sha256",
                  "whole_elf_size", "whole_elf_sha256", "counted_matches",
                  "counted_bytes", "accepted_functions")},
        "level_gate_status": level["status"],
        "levels": checked_modules,
        "level_c": {key: level_c[key] for key in
                    ("status", "profile", "accepted_functions", "counted_matches",
                     "unique_body_bytes", "matched_placement_bytes", "placements",
                     "frontend_accepted", "bodies",
                     "provisional_controls", "runtime_measured_placements")},
    }


def snapshot(evidence: dict[str, object]) -> dict[str, object]:
    target = json.loads(TARGET.read_text(encoding="utf-8"))
    profile = json.loads(PROFILE.read_text(encoding="utf-8"))
    level_profile = json.loads(LEVEL_PROFILE.read_text(encoding="utf-8"))
    boot = evidence["boot"]
    accepted = accepted_replacements()
    matches = accepted_matches()
    accepted_paths = sorted(source_path(item.name).relative_to(ROOT).as_posix()
                            for item in accepted)
    if (boot["status"] != "passed_boot_only"
            or boot["raw_load_and_header_exact"] is not True
            or boot["whole_elf_exact"] is not True
            or evidence["level_gate_status"] != "passed_assembly_only"
            or boot["profile"] != profile["id"] or boot["boot_sha256"] != target["boot_sha256"]
            or boot["whole_elf_sha256"] != target["boot_sha256"]
            or boot["whole_elf_size"] != target["boot_size"]
            or boot["raw_load_size"] != 809872
            or boot["raw_load_sha256"] !=
            "4f4fb8fe218317dbd7a2f65ca4e64934d743d03e673dbd75220937cfc6fd47fb"
            or boot["counted_matches"] != len(matches)
            or boot["counted_bytes"] != sum(row["body_bytes"] for row in matches)
            or boot["accepted_functions"] != [row["symbol"] for row in matches]
            or profile["status"] != "qualified_boot_only"
            or profile["accepted_sources"] != accepted_paths):
        raise ValueError("boot evidence differs from pinned qualified scope")
    for owner in accepted:
        if normalized_source_digest(source_path(owner.name)) != owner.source_sha256:
            raise ValueError("accepted C source changed")
    level_c = evidence["level_c"]
    level_source = ROOT / level_profile["accepted"]["source"]
    additional = level_profile["additional_accepted"]
    additional_source = ROOT / additional["source"]
    frontend_profile = level_profile["frontend_accepted"]
    frontend_source = ROOT / frontend_profile["source"]
    if (level_c["status"] != "passed_shared_frontend_and_level_bodies"
            or level_c["profile"] != level_profile["id"]
            or level_c["accepted_functions"] !=
            ["func_00000100", "func_shared_zero_buffer", "func_00002F80"]
            or level_c["counted_matches"] != 3
            or level_c["unique_body_bytes"] != 556
            or level_c["matched_placement_bytes"] != 2076
            or level_profile["status"] != "qualified_two_shared_functions_and_frontend_only"
            or level_profile["accepted"]["source"] !=
            "src/levels/shared/func_00000100.c"
            or normalized_source_digest(level_source) !=
            level_profile["accepted"]["source_sha256_lf"]
            or additional["source"] !=
            "src/levels/shared/func_shared_zero_buffer.c"
            or additional["body_bytes"] != 72
            or normalized_source_digest(additional_source) !=
            additional["source_sha256_lf"]
            or frontend_profile["source"] != "src/levels/frontend/func_00002F80.c"
            or frontend_profile["module"] != "FRONTEND.REL"
            or frontend_profile["offset"] != 0x2F80
            or frontend_profile["body_bytes"] != 476
            or normalized_source_digest(frontend_source) !=
            frontend_profile["source_sha256_lf"]):
        raise ValueError("accepted level C evidence differs from pinned scope")
    intervals = records(CODE_CATALOGUE)
    modules = records(MODULE_CATALOGUE)
    by_name = {Path(row["path"]).name: row for row in modules}
    if (len(intervals) != 21 or len(by_name) != 21
            or {row["module"] for row in intervals} != set(by_name)):
        raise ValueError("level placement catalogues disagree")
    rows = []
    groups: dict[str, list[str]] = defaultdict(list)
    for row in intervals:
        module = row["module"]
        size = int(row["interval_bytes"])
        if (int(row["start"], 16) != 0x80
                or int(row["end_exclusive"], 16) - 0x80 != size
                or size <= 0 or size % 4):
            raise ValueError(f"invalid candidate code interval: {module}")
        groups[row["sha256"]].append(module)
        rows.append({"module": module, "module_sha256": by_name[module]["sha256"],
                     "candidate_code_bytes_by_placement": size,
                     "candidate_code_sha256": row["sha256"],
                     "accepted_c_bytes": 80 if module.startswith("LEVEL_") else 476})
    if level_c["frontend_accepted"] != {
            "module": "FRONTEND.REL", "offset": 0x2F80,
            "body_bytes": 476, "direct_callers": 4,
            "module_sha256": by_name["FRONTEND.REL"]["sha256"]}:
        raise ValueError("frontend C evidence differs from pinned placement")
    source_rows = {row["source"]: row for row in records(BODY_SOURCES)}
    body_rows = records(BODIES)
    body_sizes: dict[str, int] = {}
    body_profiles: dict[str, int] = {}
    body_assemblers: dict[str, int] = {}
    for row in body_rows:
        source = source_rows.get(row["source"])
        if source is None:
            raise ValueError(
                f"level body source is not in the source table: {row['source']}")
        body_sizes.setdefault(row["source"], int(row["size"]))
        selector = source["profile"]
        body_profiles[selector] = body_profiles.get(selector, 0) + 1
        assembler = source["as"]
        body_assemblers[assembler] = body_assemblers.get(assembler, 0) + 1
        if not (ROOT / row["source"]).is_file():
            raise ValueError(f"level body source is missing: {row['source']}")
    body_modules = sorted({row["module"] for row in body_rows})
    body_summary = level_c["bodies"]
    if (body_summary["table"] != "config/levels/bodies.tsv"
            or body_summary["table_sha256"] != digest(BODIES)
            or body_summary["sources_table"] != "config/levels/body_sources.tsv"
            or body_summary["sources_table_sha256"] != digest(BODY_SOURCES)
            or body_summary["placements"] != len(body_rows)
            or body_summary["unique_sources"] != len(body_sizes)
            or body_summary["placement_bytes"] !=
            sum(int(row["size"]) for row in body_rows)
            or body_summary["unique_source_bytes"] != sum(body_sizes.values())
            or body_summary["profiles"] != body_profiles
            or body_summary["assembler_profiles"] != body_assemblers
            or body_summary["cc1_sha256"] != {
                selector: (profile["tools"]["cc1_sha256"]
                           if selector == "pinned" else
                           profile["extra_compilers"][selector]["tools"]["cc1_sha256"])
                for selector in sorted(body_profiles)}
            or body_summary["as_sha256"] != {
                selector: (profile["tools"]["as_sha256"]
                           if selector == "gnu-ee-trial" else
                           level_profile["extra_assemblers"][selector]["tools"]["as_sha256"])
                for selector in sorted(body_assemblers)}
            or body_summary["modules"] != body_modules
            or body_summary["module_sha256"] !=
            {module: by_name[module]["sha256"] for module in body_modules}):
        raise ValueError("level body evidence differs from bodies.tsv")
    measured = {row["module"]: row for row in evidence["levels"]}
    if set(measured) != set(MEASURED_LOADS) or len(evidence["levels"]) != len(measured):
        raise ValueError("level gate receipt lacks the two measured placements")
    for module, row in measured.items():
        catalogue = next(item for item in rows if item["module"] == module)
        base, loaded_sha, missing = MEASURED_LOADS[module]
        if (row["size"] != int(by_name[module]["size"])
                or row["sha256"] != catalogue["module_sha256"]
                or row["code_interval_bytes"] != catalogue["candidate_code_bytes_by_placement"]
                or row["code_interval_sha256"] != catalogue["candidate_code_sha256"]
                or row["measured_base"] != f"0x{base:08X}"
                or row["relocated_sha256"] != loaded_sha
                or tuple(row["missing_imports_resolved_to_zero"]) != missing
                or row["counted_matches"] != 0):
            raise ValueError(f"level gate evidence differs from pinned placement: {module}")
    duplicates = [names for names in groups.values() if len(names) > 1]
    inventory = json.loads(FUNCTION_INVENTORY.read_text(encoding="utf-8"))
    crosscheck = json.loads(GHIDRA_CROSSCHECK.read_text(encoding="utf-8"))
    translation = json.loads(TRANSLATION_FAMILIES.read_text(encoding="utf-8"))
    flow = json.loads(FLOW_RANGES.read_text(encoding="utf-8"))
    full_flow = json.loads(FULL_MODULE_FLOW.read_text(encoding="utf-8"))
    split = json.loads(SPLIT_DEDUPE.read_text(encoding="utf-8"))
    shape = json.loads(SHAPE_SCENARIO.read_text(encoding="utf-8"))
    check_shape_summary(shape)
    accepted_shapes = json.loads(ACCEPTED_SHAPES.read_text(encoding="utf-8"))
    check_accepted_shapes(accepted_shapes)
    switch = json.loads(SWITCH_BODY.read_text(encoding="utf-8"))
    check_switch_summary(switch)
    context = json.loads(CONTEXT_TRANSLATION.read_text(encoding="utf-8"))
    check_context_summary(context)
    role = json.loads(ROLE_GRAPH.read_text(encoding="utf-8"))
    check_role_summary(role)
    if (inventory["status"] != "candidate_inventory_only"
            or inventory["module_count"] != 21
            or inventory["candidate_code_bytes_by_placement"] !=
            sum(row["candidate_code_bytes_by_placement"] for row in rows)
            or inventory["overall_percent"] is not None
            or inventory["bytematch_ready"] is not False):
        raise ValueError("level function inventory is not a qualified denominator")
    if (crosscheck["status"] != "independent_candidate_crosscheck"
            or crosscheck["inventory_sha256"] != digest(FUNCTION_INVENTORY)
            or crosscheck["module_count"] != 21
            or crosscheck["overall_percent"] is not None
            or crosscheck["bytematch_ready"] is not False
            or translation["status"] != "structural_translation_leads"
            or translation["inventory_sha256"] != digest(FUNCTION_INVENTORY)
            or translation["ghidra_crosscheck_sha256"] != digest(GHIDRA_CROSSCHECK)
            or translation["module_count"] != 21
            or translation["overall_percent"] is not None
            or translation["bytematch_ready"] is not False):
        raise ValueError("independent boundaries or shared-code leads are stale")
    if (flow["status"] != "flow_range_candidates_only"
            or flow["inventory_sha256"] != digest(FUNCTION_INVENTORY)
            or flow["crosscheck_sha256"] != digest(GHIDRA_CROSSCHECK)
            or flow["module_count"] != 21
            or flow["overall_percent"] is not None
            or flow["bytematch_ready"] is not False):
        raise ValueError("Ghidra flow-range review is stale")
    if (full_flow["status"] != "full_module_flow_leads_only"
            or full_flow["flow_range_sha256"] != digest(FLOW_RANGES)
            or full_flow["module_catalogue_sha256"] != digest(MODULE_CATALOGUE)
            or full_flow["code_catalogue_sha256"] != digest(CODE_CATALOGUE)
            or full_flow["module_count"] != 21
            or full_flow["candidate_entries"] != flow["candidate_internal_block_leads"]
            or full_flow["overall_percent"] is not None
            or full_flow["bytematch_ready"] is not False):
        raise ValueError("full-module flow review is stale or overclaims")
    if (split["status"] != "split_structural_leads_only"
            or split["inventory_sha256"] != digest(FUNCTION_INVENTORY)
            or split["translation_sha256"] != digest(TRANSLATION_FAMILIES)
            or split["flow_sha256"] != digest(FLOW_RANGES)
            or split["full_flow_sha256"] != digest(FULL_MODULE_FLOW)
            or split["module_count"] != 21
            or split["previous_conditional_bytes"] !=
            translation["template_lead_upper_bound_bytes"]
            or split["overall_percent"] is not None
            or split["bytematch_ready"] is not False):
        raise ValueError("split-body dedupe review is stale or overclaims")
    level_placements = {row["module"]: row for row in level_c["placements"]}
    level_names = {name for name in by_name if name.startswith("LEVEL_")}
    if (set(level_placements) != level_names
            or set(additional["placements"]) != level_names
            or len(level_c["placements"]) != len(level_names)
            or level_c["provisional_controls"] != ["LEVEL_01.REL:0x190:24",
                                                     "FRONTEND.REL:0x2CD8:12"]
            or level_c["runtime_measured_placements"] !=
            ["FRONTEND.REL", "LEVEL_01.REL"]):
        raise ValueError("shared C placement list differs from pinned levels")
    for module, row in level_placements.items():
        if (row["sha256"] != by_name[module]["sha256"]
                or row["size"] != int(by_name[module]["size"])
                or row["body_offset"] != 0x100 or row["body_bytes"] != 8
                or row["shared_buffer_offset"] !=
                additional["placements"][module]
                or row["shared_buffer_bytes"] != 72):
            raise ValueError(f"shared C placement differs from pinned module: {module}")
    boot_padding = boot_zero_padding()
    boot_padding_bytes = sum(boot_padding.values()) + sum(interior_alignment(boot_padding).values())
    return {
        "format": "rac5-scoped-progress-v1",
        "target": target["serial"],
        "status": "partial_verified",
        "overall_percent": None,
        "bytematch_objdiff_ready": False,
        "boot": {"code_bytes": TEXT_SIZE,
                 "zero_padding_bytes": boot_padding_bytes,
                 "linker_residue_bytes": boot_residue_bytes(),
                 "accepted_c_bytes": boot["counted_bytes"],
                 "accepted_functions": boot["accepted_functions"],
                 "scoped_code_percent":
                     round(100 * boot["counted_bytes"] / TEXT_SIZE, 8)},
        "levels": {"placements": rows,
                   "candidate_code_bytes_by_placement": sum(
                       row["candidate_code_bytes_by_placement"] for row in rows),
                   "full_program_gates": sorted(measured),
                   "accepted_shared_functions": ["func_00000100",
                                                 "func_shared_zero_buffer"],
                   "accepted_frontend_functions": ["func_00002F80"],
                   "accepted_frontend_c_bytes": 476,
                   "accepted_c_bytes_per_unique_source": 80,
                   "accepted_c_bytes_by_placement": 1600,
                   "accepted_level_body_placements": body_summary["placements"],
                   "accepted_level_body_unique_sources": body_summary["unique_sources"],
                   "accepted_level_body_placement_bytes":
                       body_summary["placement_bytes"],
                   "accepted_level_body_unique_source_bytes":
                       body_summary["unique_source_bytes"],
                   "accepted_level_body_masked_shape_bytes":
                       accepted_shapes["accepted_masked_max_per_module_bytes"],
                   "accepted_level_body_masked_shape_units":
                       accepted_shapes["accepted_masked_max_per_module_units"],
                   "level_map_bytes": accepted_shapes["map_bytes"],
                   "level_map_zero_padding_bytes": accepted_shapes["map_padding_bytes"],
                   "level_map_linker_residue_bytes": accepted_shapes["map_residue_bytes"],
                   "level_map_functions": accepted_shapes["map_functions"],
                   "accepted_level_map_bytes": accepted_shapes["map_matched_bytes"],
                   "accepted_level_map_functions":
                       accepted_shapes["map_matched_functions"],
                   "accepted_level_body_profiles": body_summary["profiles"],
                   "accepted_level_body_assembler_profiles":
                       body_summary["assembler_profiles"],
                   "accepted_level_body_modules": body_summary["modules"],
                   "known_identical_full_intervals": duplicates},
        "original_assembly": original_assembly(),
        "fakematch": fakematch_summary(accepted_shapes),
        "function_inventory": {
            "candidate_entry_intervals": inventory["entry_intervals"],
            "bounded_candidate_intervals":
                inventory["boundary_status_counts"]["bounded_candidate"],
            "unresolved_or_pointer_only_intervals": inventory["entry_intervals"] -
                inventory["boundary_status_counts"]["bounded_candidate"],
            "bounded_candidate_body_bytes_by_placement":
                inventory["bounded_candidate_body_bytes_by_placement"],
            "raw_exact_distinct_candidate_bytes":
                inventory["raw_exact_distinct_candidate_bytes"],
            "relocation_masked_conservative_lead_bytes":
                inventory["relocation_masked_conservative_lead_bytes"],
            "exact_byte_dedupe_upper_bound":
                inventory["exact_byte_dedupe_upper_bound"],
            "identical_full_interval_groups":
                inventory["identical_full_interval_groups"],
            "qualified_unique_denominator": None,
        },
        "independent_boundary_crosscheck": {
            "corroborated_candidate_boundaries": crosscheck["corroborated_boundaries"],
            "corroborated_body_bytes_by_placement":
                crosscheck["corroborated_body_bytes_by_placement"],
            "ghidra_only_entries": sum(row["ghidra_only_entries"]
                                       for row in crosscheck["modules"]),
            "static_only_entries": sum(row["static_only_entries"]
                                       for row in crosscheck["modules"]),
            "no_return_cross_limit_or_noncontiguous": sum(
                row["no_return_cross_limit_or_noncontiguous"]
                for row in crosscheck["modules"]),
        },
        "structural_shared_code_leads": {
            "families": translation["group_count"],
            "placement_body_bytes": translation["placement_body_bytes"],
            "template_body_bytes": translation["template_body_bytes"],
            "local_callgraph_resolved_families":
                translation["callgraph_resolved_groups"],
            "candidate_upper_bound_after_translation":
                translation["template_lead_upper_bound_bytes"],
            "qualified_unique_denominator": None,
        },
        "flow_range_review": {
            "ghidra_body_bytes_by_placement": flow["ghidra_body_bytes_by_placement"],
            "possible_internal_block_entries": flow["candidate_internal_block_leads"],
            "with_same_body_direct_edge":
                flow["internal_block_with_same_body_direct_edge"],
            "qualified_unique_denominator": None,
        },
        "full_module_flow_review": {
            "code_only_inside_body_candidates": full_flow["candidate_entries"],
            "categories": full_flow["categories"],
            "ignored_noncode_auto_functions":
                full_flow["ignored_noncode_auto_functions"],
            "qualified_unique_denominator": None,
        },
        "split_boundary_review": {
            "parent_candidate_intervals": split["split_parent_intervals"],
            "corroborated_segments": split["split_segments"],
            "selected_span_bytes": split["selected_span_bytes"],
            "uncollapsed_parent_bytes": split["residual_parent_bytes"],
            "closed_structural_groups": split["closed_split_groups"],
            "newly_closed_static_groups": split["newly_closed_static_groups"],
            "accepted_target_graph_groups": split["accepted_target_graph_groups"],
            "accepted_target_graph_placement_bytes":
                split["accepted_target_graph_placement_bytes"],
            "closed_partial_groups": split["closed_partial_groups"],
            "closed_partial_placement_bytes":
                split["closed_partial_placement_bytes"],
            "conditional_candidate_bytes": split["conditional_candidate_bytes"],
            "qualified_unique_denominator": None,
        },
        "optimistic_shape_scenario": {
            "masked_max_per_module_bytes":
                shape["masked_max_per_module_scenario_bytes"],
            "masked_one_per_shape_bytes":
                shape["masked_one_per_shape_scenario_bytes"],
            "masked_max_per_module_units":
                accepted_shapes["candidate_masked_max_per_module_units"],
            "unrepresented_bytes_kept_unique":
                shape["unrepresented_bytes_kept_unique"],
            "qualified_unique_denominator": None,
        },
        "switch_body_review": {
            "reviewed_placements": switch["reviewed_placements"],
            "shared_masked_groups": switch["shared_masked_groups"],
            "optimistic_shared_shape_savings":
                switch["optimistic_shared_shape_savings"],
            "qualified_unique_denominator": None,
        },
        "context_structural_review": {
            "reference_modules": context["reference_modules"],
            "families": context["context_families"],
            "full_module_call_placements":
                context["full_module_call_placements"],
            "semantic_hi_sites": context["semantic_hi_sites"],
            "switch_context_families": context["switch_context_families"],
            "collision_rejected_families": context["collision_rejected_families"],
            "callee_removed_pairs": context["callee_removed_pairs"],
            "callee_prune_rounds": context["callee_prune_rounds"],
            "dependency_closed_pairs": context["dependency_closed_pairs"],
            "additional_candidate_savings":
                context["additional_candidate_savings"],
            "conditional_candidate_bytes":
                context["conditional_candidate_bytes"],
            "qualified_unique_denominator": None,
        },
        "role_mapped_structural_review": {
            "reference_modules": role["reference_modules"],
            "families_by_pair": role["global_role_pairs"],
            "variant_role_edges": role["variant_role_edges"],
            "scatter_role_edges": role["scatter_role_edges"],
            "additional_candidate_savings": role["additional_candidate_savings"],
            "conditional_candidate_bytes": role["conditional_candidate_bytes"],
            "qualified_unique_denominator": None,
        },
        "remaining_for_gamewide_report": [
            "review Ghidra-only and static-only entries and unbounded function spans",
            "validate masked code/data relocation target equivalence beyond the structural leads",
            "complete-program C gates for accepted level functions",
        ],
        "evidence": evidence,
        "public_inputs_sha256": {
            "target": digest(TARGET), "compiler_profile": digest(PROFILE),
            "per_source_cflags": digest(CFLAGS),
            "level_code_catalogue": digest(CODE_CATALOGUE),
            "level_module_catalogue": digest(MODULE_CATALOGUE),
            "accepted_boot_c_sources_lf": hashlib.sha256(json.dumps(
                {item.name: item.source_sha256 for item in accepted},
                sort_keys=True).encode()).hexdigest(),
            "level_compiler_profile": digest(LEVEL_PROFILE),
            "accepted_level_c_source_lf": level_profile["accepted"]["source_sha256_lf"],
            "accepted_shared_buffer_c_source_lf":
                level_profile["additional_accepted"]["source_sha256_lf"],
            "accepted_frontend_c_source_lf":
                level_profile["frontend_accepted"]["source_sha256_lf"],
            "level_function_inventory": digest(FUNCTION_INVENTORY),
            "level_ghidra_crosscheck": digest(GHIDRA_CROSSCHECK),
            "level_translation_families": digest(TRANSLATION_FAMILIES),
            "level_flow_ranges": digest(FLOW_RANGES),
            "level_full_module_flow": digest(FULL_MODULE_FLOW),
            "level_split_dedupe": digest(SPLIT_DEDUPE),
            "level_shape_scenario": digest(SHAPE_SCENARIO),
            "level_accepted_shapes": digest(ACCEPTED_SHAPES),
            "boot_zero_padding": digest(BOOT_ZERO_PADDING),
            "boot_linker_residue": digest(BOOT_LINKER_RESIDUE),
            "level_switch_body": digest(SWITCH_BODY),
            "level_context_translation": digest(CONTEXT_TRANSLATION),
            "level_role_graph": digest(ROLE_GRAPH),
            "original_assembly": digest(ORIGINAL_ASSEMBLY),
            "fakematch": digest(FAKEMATCH_TABLE),
        },
    }


def summary_table(status: dict[str, object]) -> str:
    """Render the scoped progress table this tool prints.

    The table restates the generated snapshot and the labelled ByteMatch
    estimate; it never claims more than either of them holds.
    """
    boot = status["boot"]
    levels = status["levels"]
    frontend = next(row for row in levels["placements"]
                    if row["module"] == "FRONTEND.REL")
    shape = json.loads(SHAPE_SCENARIO.read_text(encoding="utf-8"))
    estimate = bytematch_report(status, shape)["measures"]
    original = status["original_assembly"]
    mark = status["fakematch"]
    total, finished = int(estimate["total_code"]), int(estimate["matched_code"])
    assembly = original["boot_bytes"] + original["level_bytes"]
    c_functions = len(boot["accepted_functions"]) + levels["accepted_level_map_functions"]
    return "\n".join([
        "| Scope | Code scope | Accepted C | Accepted functions "
        "| Of these with a FAKEMATCH mark | Original assembly (finished, not C) |",
        "| --- | --- | ---: | ---: | ---: | ---: |",
        f"| Boot `.text` | {boot['code_bytes']:,} bytes measured "
        f"| {boot['accepted_c_bytes']:,} bytes "
        f"({boot['scoped_code_percent']:.2f}%) "
        f"| {len(boot['accepted_functions']):,} "
        f"| {mark['boot_functions']:,} functions ({mark['boot_bytes']:,} bytes) "
        f"| {original['boot_bytes']:,} bytes in {original['boot_units']:,} units |",
        f"| Frontend (`FRONTEND.REL`) "
        f"| {frontend['candidate_code_bytes_by_placement']:,} candidate bytes "
        f"| {frontend['accepted_c_bytes']:,} bytes "
        f"| {len(levels['accepted_frontend_functions']):,} | by shape, below | by shape, below |",
        f"| Levels (20 `LEVEL_*.REL`) "
        f"| {levels['candidate_code_bytes_by_placement']:,} candidate bytes by placement "
        f"| {levels['accepted_c_bytes_per_unique_source']:,} bytes "
        f"({levels['accepted_c_bytes_by_placement']:,} by placement) "
        f"| {len(levels['accepted_shared_functions']):,} | by shape, below | by shape, below |",
        f"| Level code (by masked shape, as the denominator) "
        f"| {levels['level_map_bytes']:,} candidate bytes, "
        f"{levels['level_map_functions']:,} candidate functions "
        f"| {levels['accepted_level_map_bytes']:,} bytes "
        f"({levels['accepted_level_body_placement_bytes']:,} by placement, "
        f"{levels['accepted_level_body_unique_source_bytes']:,} by source) "
        f"| {levels['accepted_level_map_functions']:,} functions "
        f"({levels['accepted_level_body_placements']:,} placements) "
        f"| {mark['level_functions']:,} functions ({mark['level_bytes']:,} bytes) "
        f"| {original['level_bytes']:,} bytes in {original['level_units']:,} shapes "
        f"({original['level_placements']:,} placements) |",
        "",
        "Original assembly is the retail code `config/handwritten_asm.tsv` lists by "
        "the rule of OpenRAC/rac1-decomp: a body that holds an instruction no pinned "
        "C chain emits, nothing but syscall trampolines, or a routine that a sister "
        "project keeps as original assembly. No C source reproduces it, so the accepted C "
        "columns never count it. The ByteMatch estimate counts it as finished code, as "
        "rac1-decomp, rac2-decomp and rac3-decomp do.",
        "",
        "A FAKEMATCH mark names C that matches retail but is probably not what the authors "
        "wrote (working rule 6 in AGENTS.md). Such a function is accepted C. "
        f"`config/fakematch.tsv` lists the {mark['sites']:,} sites in {mark['sources']:,} sources, "
        "address copies included; the table above counts their functions once per shape, "
        "like all C.",
        "",
        f"The ByteMatch estimate divides **{finished:,}** finished bytes by a provisional "
        f"**{total:,}**-byte denominator: "
        f"**{estimate['matched_code_percent']:.2f}%**. **Exact C alone is "
        f"{finished - assembly:,} bytes ({100 * (finished - assembly) / total:.2f}%) in "
        f"{c_functions:,} functions**, of these "
        f"{mark['boot_functions'] + mark['level_functions']:,} functions "
        f"({mark['boot_bytes'] + mark['level_bytes']:,} bytes) with a FAKEMATCH mark; the other {assembly:,} bytes are original assembly. "
        f"That denominator combines "
        f"the {boot['code_bytes'] - boot['zero_padding_bytes'] - boot['linker_residue_bytes']:,} "
        f"boot `.text` code bytes (the {boot['code_bytes']:,} measured bytes less "
        f"{boot['zero_padding_bytes']:,} bytes of zero alignment padding and "
        f"{boot['linker_residue_bytes']:,} bytes that the linker left of removed "
        "functions) and the "
        f"{levels['level_map_bytes']:,} candidate code bytes of the 20 retained "
        "level modules, `FRONTEND.REL` included: every candidate interval byte "
        "split into candidate functions, fragments and a few unbounded bytes, each "
        "relocation-masked shape counted once at its largest per-module "
        f"multiplicity, less {levels['level_map_zero_padding_bytes']:,} bytes of "
        f"zero alignment padding and {levels['level_map_linker_residue_bytes']:,} bytes "
        "of removed functions. A piece counts as matched when accepted C "
        "reproduces all of its bytes at its own placement, so the address-variant "
        "copies of one function in several levels count once. "
        "It is an estimate over candidate code intervals, not a qualified "
        "unique-code size; the snapshot's `overall_percent` stays `null`.",
    ])


def data_summary(programs):
    total = sum(int(m["total_data"]) for m in programs.values())
    matched = sum(int(m["matched_data"]) for m in programs.values())
    return f"Initialised data from disc: {matched:,}/{total:,} bytes in {len(programs)} programs"


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument("--write", action="store_true", help="use private local gate receipts")
    mode.add_argument("--check", action="store_true", help="check committed snapshot metadata")
    parser.add_argument("--version", choices=("us", "pal"), default="us")
    parser.add_argument("--programs", type=Path, default=ROOT / "build/pal/programs")
    parser.add_argument("--pal-dir", type=Path, default=ROOT / "config/versions/pal")
    args = parser.parse_args()
    if args.version == "pal":
        from pal_progress import status as pal_status
        measured = pal_status(args.pal_dir, args.programs, args.write)
        print(json.dumps(measured["levels"], indent=2))
        print("Boot C bodies:", sum(bool(row[3]) for row in measured["boot"]))
        print(data_summary(measured["data"]))
        return
    if args.write:
        boot = json.loads(BOOT_GATE.read_text(encoding="utf-8"))
        level = json.loads(LEVEL_GATE.read_text(encoding="utf-8"))
        level_c = json.loads(LEVEL_C_GATE.read_text(encoding="utf-8"))
        evidence = public_evidence(boot, level, level_c)
    else:
        current = json.loads(OUTPUT.read_text(encoding="utf-8"))
        evidence = current["evidence"]
    status = snapshot(evidence)
    content = json.dumps(status, indent=2) + "\n"
    if args.write:
        OUTPUT.write_text(content, encoding="utf-8", newline="\n")
    else:
        if OUTPUT.read_text(encoding="utf-8") != content:
            raise ValueError("progress snapshot is stale; rerun private gates and --write")
    print(summary_table(status))
    print(data_summary(data_in_c.by_program("us")))
    print()
    boot = json.loads(content)["boot"]
    levels = json.loads(content)["levels"]
    print(f"scoped progress: boot {boot['accepted_c_bytes']}/{TEXT_SIZE} C bytes "
          f"in {len(boot['accepted_functions'])} accepted functions, "
          f"{status['fakematch']['boot_functions']} of them with a FAKEMATCH mark; frontend 476 "
          "bytes; two shared level C functions (8+72 bytes) at 20 placements; "
          f"{levels['accepted_level_body_placements']} level body "
          "placements counted separately; "
          "no qualified game-wide percentage")


if __name__ == "__main__":
    main()
