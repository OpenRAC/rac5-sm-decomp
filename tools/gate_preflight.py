#!/usr/bin/env python3
"""Check workspace capacity and tool pins before a private RAC5 gate."""
from __future__ import annotations

import argparse
import csv
import json
import os
from pathlib import Path
import shutil
import subprocess
import tempfile
from types import SimpleNamespace

import cflags
import compile_boot_trial as boot
import level_c_gate as levels
import tool_pins
import windows_runner
from r5900_assembly import check_tool

ROOT = Path(__file__).resolve().parents[1]
SN_LEVEL_CONTROL = "src/levels/01_pokitaru/LEVEL_01_0023B0.c"
GIB = 1024 ** 3


def rows(path: Path) -> list[dict[str, str]]:
    with path.open(encoding="utf-8", newline="") as stream:
        return list(csv.DictReader(stream, delimiter="\t"))


def capacity_requirements(scratch: Path, exported: Path, sources: int,
                          placements: int, gib: float) -> list[tuple[Path, int, float]]:
    estimates = [(scratch, 8 * sources + 1024, gib),
                 (exported, sources + 3 * placements + 1024, 0)]
    if scratch.stat().st_dev == exported.stat().st_dev:
        return [(scratch, estimates[0][1] + estimates[1][1], gib)]
    return estimates


def check_capacity(scratch: Path, exported: Path, sources: int, placements: int,
                   gib: float) -> None:
    """Budget compiler intermediates and unbatched linking on their actual volumes."""
    for path, min_entries, min_gib in capacity_requirements(
            scratch, exported, sources, placements, gib):
        used = shutil.disk_usage(path)
        print(f"{path} has {used.free / GIB:.2f} GiB free.")
        if used.free < min_gib * GIB:
            raise ValueError(f"{path} has less than the requested {min_gib:g} GiB free")
        statvfs = getattr(os, "statvfs", None)
        if statvfs is None:
            print("This host does not expose a free inode count.")
            continue
        volume = statvfs(path)
        if not volume.f_files:
            print("This volume does not expose a free inode count.")
            continue
        print(f"{volume.f_favail:,} inodes available, {min_entries:,} estimated for the gate.")
        if volume.f_favail < min_entries:
            raise ValueError(f"{path} has too few free inodes for the estimated gate output")


def check_boot(args: argparse.Namespace, scratch: Path) -> None:
    profile = boot.check_profile(args.cpp, args.cc1, args.gnu_as)
    if args.assembler is None:
        raise ValueError("the boot preflight needs --assembler")
    check_tool(args.assembler, profile["tools"]["sn_assembler_sha256"])
    check_tool(args.linker, profile["tools"]["sn_linker_sha256"])
    entries = cflags.load().values()
    compilers = dict(args.extra_bin)
    stages = dict(args.extra_stage)
    assemblers = dict(args.as_bin)
    for selector in sorted({item.compiler for item in entries if not item.pinned}):
        boot.check_extra_compiler(profile, selector, compilers.get(selector), stages.get(selector), scratch)
    for selector in sorted({item.assembler for item in entries if not item.assembler_pinned}):
        boot.check_extra_assembler(profile, selector, assemblers.get(selector))


def check_levels(args: argparse.Namespace, scratch: Path, body_sources: list[dict[str, str]]) -> None:
    profile, _ = levels.profile_and_sources(args.cpp, args.cc1, args.gnu_as)
    base = json.loads(levels.BASE_PROFILE.read_text(encoding="utf-8"))
    check_tool(args.linker, levels.LINKER_SHA256)
    compilers = levels.extra_cc1_paths(args.extra_cc1)
    assemblers = levels.extra_as_paths(args.extra_as)
    for selector in sorted({row["profile"] for row in body_sources} - {"pinned"}):
        if selector not in compilers:
            raise ValueError(f"pass --extra-cc1 {selector}=PATH")
    for selector in sorted({row["as"] for row in body_sources} - {levels.BODY_ASSEMBLER}):
        if selector not in assemblers:
            raise ValueError(f"pass --extra-as {selector}=PATH")
    for selector, path in compilers.items():
        if selector not in base["extra_compilers"]:
            raise ValueError(f"unknown level compiler selector {selector}")
        expected = base["extra_compilers"][selector]["tools"]["cc1_sha256"]
        tool_pins.check(f"{selector} cc1", path, levels.digest(path), expected,
                        f"{selector} cc1 differs from the measured tool")
    levels.check_extra_as(assemblers, profile)
    if args.probe_sn:
        control, = (row for row in body_sources if row["source"] == SN_LEVEL_CONTROL)
        if control["as"] != "ps2eeas":
            raise ValueError("the recorded level object no longer uses Ps2EeAs")
        alternatives = profile.get("object_sha256_alternates", {})
        profile["object_sha256_alternates"] = {
            key: value for key, value in alternatives.items() if key == SN_LEVEL_CONTROL
        }
        with tempfile.TemporaryDirectory(prefix="rac5-sn-probe-", dir=scratch) as temporary:
            probe = Path(temporary)
            options = SimpleNamespace(output_dir=probe / "compile", cpp=args.cpp, cc1=args.cc1,
                                      gnu_as=args.gnu_as, jobs=1, refresh_bodies=False)
            levels.compile_body_sources([control], options, compilers, assemblers, base, profile,
                                        export_dir=probe / "objects")
        print("The Ps2EeAs control reproduces a recorded complete object hash.")


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(description=__doc__)
    targets = parser.add_subparsers(dest="target", required=True)
    for target, default_gib in (("boot", 1), ("levels", 4)):
        stage = targets.add_parser(target)
        stage.add_argument("--scratch", type=Path, required=True, help="compiler output directory")
        stage.add_argument("--min-free-gib", type=float, default=default_gib)
        stage.add_argument("--capacity-only", action="store_true")
        for flag, dest in (("cpp", "cpp"), ("cc1", "cc1"), ("as", "gnu_as"), ("linker", "linker")):
            stage.add_argument(f"--{flag}", dest=dest, type=Path)
        if target == "boot":
            stage.add_argument("--assembler", type=Path, help="SN EE assembler for the final link")
            boot.add_extra_arguments(stage)
        else:
            stage.add_argument("--extra-cc1", action="append", default=[], metavar="SELECTOR=PATH")
            stage.add_argument("--extra-as", action="append", default=[], metavar="SELECTOR=PATH")
            stage.add_argument("--unpinned-tools", action="store_true")
            windows_runner.add_argument(stage)
            stage.add_argument("--probe-sn", action="store_true", help="rebuild one recorded level object")
    return parser.parse_args()


def main() -> None:
    args = parse_args()
    if not 0 <= args.min_free_gib < float("inf"):
        raise ValueError("--min-free-gib must be finite and nonnegative")
    scratch = boot.require_private_output(args.scratch)
    exported = ROOT / "build"
    scratch.mkdir(parents=True, exist_ok=True)
    exported.mkdir(exist_ok=True)
    if args.target == "boot":
        count = json.loads(boot.PROFILE.read_text(encoding="utf-8"))["expected_objects"]
        check_capacity(scratch, exported, count, count, args.min_free_gib)
    else:
        body_sources = rows(levels.BODY_SOURCES)
        check_capacity(scratch, exported, len(body_sources), len(rows(levels.BODIES)),
                       args.min_free_gib)
    if args.capacity_only:
        return
    if not all((args.cpp, args.cc1, args.gnu_as, args.linker)):
        raise ValueError("tool checks need --cpp, --cc1, --as and --linker")
    tool_pins.allow(args.unpinned_tools)
    windows_runner.configure(args.windows_runner,
                             json.loads(boot.PROFILE.read_text(encoding="utf-8")))
    if args.target == "boot":
        check_boot(args, scratch)
    else:
        check_levels(args, scratch, body_sources)
    unpinned = tool_pins.report_fields()["unpinned_tools"]
    if unpinned:
        print("Tools outside the recorded pins:")
        for item in unpinned:
            print(f"  {item['tool']}: {item['sha256']} (expected {item['pinned_sha256']})")
    print("Preflight passed. Run the complete gate to establish qualification.")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.SubprocessError) as error:
        raise SystemExit(f"Gate preflight failed: {error}") from None
