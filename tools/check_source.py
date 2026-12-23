#!/usr/bin/env python3
"""Run the repository's offline source and progress checks from one command."""
import argparse
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
CHECKS = (
    ("-m", "unittest", "discover", "-s", "tests", "-v"),
    ("tools/progress_status.py", "--check"),
    ("tools/boot_promotion_audit.py", "--check"),
    ("tools/boot_zero_padding.py", "--check"),
    ("tools/linker_residue.py", "--check"),
    ("tools/handwritten_asm.py",),
    ("tools/bytematch_estimate.py", "--write"),
    ("tools/bytematch_estimate.py", "--check"),
    ("tools/level_function_inventory.py", "--check"),
    ("tools/function_roles.py", "--check"),
    ("tools/level_function_names.py", "--check"),
    ("tools/level_class_callbacks.py", "--check"),
    ("tools/level_accepted_shapes.py", "--check"),
    ("tools/level_ghidra_crosscheck.py", "--check"),
    ("tools/level_translation_families.py", "--check"),
    ("tools/level_flow_ranges.py", "--check"),
    ("tools/level_full_module_flow.py", "--check"),
    ("tools/level_boundary_coverage.py", "--check"),
    ("tools/level_called_boundaries.py", "--check"),
    ("tools/level_family_identity.py", "--check"),
    ("tools/level_split_dedupe.py", "--check"),
    ("tools/check_doc_figures.py",),
    ("tools/check_doc_links.py",),
    ("tools/check_text_encoding.py",),
    ("tools/check_repository.py",),
    ("tools/fakematch.py", "--check"),
    ("tools/gen_progress_report.py", "--check"),
)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--list", action="store_true", help="print the checks without running them")
    args = parser.parse_args()
    for check in CHECKS:
        print("python " + " ".join(check), flush=True)
        if not args.list:
            result = subprocess.run([sys.executable, "-B", *check], cwd=ROOT, check=False)
            if result.returncode:
                return result.returncode
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
