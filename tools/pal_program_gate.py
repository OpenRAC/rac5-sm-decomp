#!/usr/bin/env python3
"""Reassemble the European programs, insert checked C sections and compare complete files."""
import argparse
import json
import struct
from pathlib import Path

import carry
import snr2_assembly as sn
import windows_runner
from compile_boot_trial import digest, normalized_digest, require_private_output
from elf import inspect_elf
from level_program_gate import sha
from r5900_assembly import ASSEMBLER_SHA256, LINKER_SHA256, check_tool, render_assembly, run_tool

BOOT = carry.BOOT
OUTPUT = carry.ROOT / "build/pal/programs"


def text(path, address, size):
    section, = [s for s in inspect_elf(path)["sections"] if s["name"] == ".text"]
    if int(section["virtual_address"], 16) != address or section["size"] != size:
        raise ValueError(f"{path}: wrong linked text extent")
    start = section["file_offset"]
    return path.read_bytes()[start:start + size]


def boot_text(image, directory, args):
    layout = json.loads((carry.CONFIG / "boot_layout.json").read_text(encoding="utf-8"))
    if sha(image) != layout["sha256"]:
        raise ValueError("wrong European boot executable")
    section, = [s for s in layout["sections"] if s["name"] == ".text"]
    offset, size = section["file_offset"], section["size"]
    start = int(section["virtual_address"], 16)
    words = struct.unpack_from(f"<{size // 4}I", image, offset)
    source, _ = render_assembly(words, start, symbol="boot_text_start", raw_cop1_branches=True)
    directory.mkdir(parents=True, exist_ok=True)
    (directory / "boot.s").write_text(source, encoding="ascii", newline="\n")
    (directory / "boot.ld").write_text(
        f"SECTIONS {{ . = {start:#x}; .text : {{ *(.text) }} }}\n", encoding="ascii")
    run_tool([str(args.assembler.resolve()), "-o", "boot.o", "boot.s"], directory, directory / "as.log")
    run_tool([str(args.linker.resolve()), "-T", "boot.ld", "-o", "boot.elf", "boot.o"],
             directory, directory / "ld.log")
    rebuilt = text(directory / "boot.elf", start, size)
    if rebuilt != image[offset:offset + size]:
        raise ValueError("boot assembly differs")
    return offset, rebuilt


def read_linked(path, record):
    content = path.read_bytes()
    if sha(content) != record["sha256"]:
        raise ValueError(f"{path}: stale linked sections")
    at = 0
    pieces = []
    for _ in range(record["sections"]):
        start, length = struct.unpack_from("<II", content, at)
        at += 8
        if length == 0 or at + length > len(content):
            raise ValueError("invalid linked section length")
        pieces.append((start, content[at:at + length]))
        at += length
    if at != len(content):
        raise ValueError("unclaimed linked sections")
    return pieces


def rebuild(image, offset, assembly, pieces, expected):
    candidate = bytearray(image)
    candidate[offset:offset + len(assembly)] = assembly
    previous = 0
    for start, body in sorted(pieces):
        if start < previous or not body or start + len(body) > len(image):
            raise ValueError("overlapping or invalid linked section")
        previous = start + len(body)
        candidate[start:previous] = body
    if not expected.issubset({(a, len(b)) for a, b in pieces}):
        raise ValueError("missing linked C body")
    if candidate != image:
        raise ValueError("complete program differs")
    return candidate


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--version", choices=["pal"], required=True)
    parser.add_argument("--assembler", required=True, type=Path)
    parser.add_argument("--linker", required=True, type=Path)
    parser.add_argument("--output", type=Path, default=OUTPUT)
    parser.add_argument("--levels", type=Path, default=carry.ROOT / "build/pal/levels")
    parser.add_argument("--boot-objects", type=Path, default=carry.ROOT / "build/boot-compiled-objects")
    parser.add_argument("--assembly-only", action="store_true")
    windows_runner.add_argument(parser)
    args = parser.parse_args()
    check_tool(args.assembler, ASSEMBLER_SHA256)
    check_tool(args.linker, LINKER_SHA256)
    windows_runner.configure(args.windows_runner, json.loads(
        (carry.ROOT / "config/boot/compiler_trial.json").read_text(encoding="utf-8")))
    out = require_private_output(args.output)
    out.mkdir(parents=True, exist_ok=True)
    report = out / "programs.json"
    report.write_text('{"status":"incomplete"}\n', encoding="utf-8")
    results = {}
    image = BOOT.read_bytes()
    offset, code = boot_text(image, out / "boot", args)
    pieces, expected = [], set()
    if not args.assembly_only:
        from pal_boot_gate import link_boot
        pieces, expected = link_boot(BOOT, args.boot_objects, out / "boot", args.linker)
    (out / BOOT.name).write_bytes(rebuild(image, offset, code, pieces, expected))
    results[BOOT.name] = {"sha256": sha(image), "placements": len(expected)}
    print(BOOT.name, results[BOOT.name], flush=True)
    bodies = {}
    if not args.assembly_only:
        carry.carry(True)
        levels = json.loads((args.levels / "levels.json").read_text(encoding="utf-8"))
        if levels["status"] != "linked" or levels["bodies"] != digest(carry.LEVELS / "bodies.tsv"):
            raise ValueError("stale level gate")
        variants = {r["source"] for group in carry.overrides().values() for r in group}
        if variants and levels.get("settings") != carry.settings():
            raise ValueError("stale PAL compiler settings or local names")
        if levels.get("variants", {}) != {s: normalized_digest(carry.ROOT / s) for s in variants}:
            raise ValueError("stale European variant objects")
        for row in carry.rows(carry.LEVELS / "bodies.tsv"):
            bodies.setdefault(row["module"], set()).add((int(row["offset"], 0), int(row["size"])))
    for name, checksum in sorted(carry.modules("pal").items()):
        image = carry.read_module("pal", name, checksum)
        end = sn.verify_module(image, name, checksum, args.assembler, args.linker,
                               output_dir=out, anchors={})[1]
        code = text(out / Path(name).stem.lower() / "module.elf", sn.CODE_START, end - sn.CODE_START)
        pieces = [] if args.assembly_only else read_linked(args.levels / (name + ".linked"),
                                                          levels["modules"][name])
        expected = bodies.get(name, set())
        result = rebuild(image, sn.CODE_START, code, pieces, expected)
        (out / name).write_bytes(result)
        results[name] = {"sha256": sha(result), "placements": len(expected)}
    status = "assembly" if args.assembly_only else "exact"
    from pal_progress import pins
    report.write_text(json.dumps({"status": status, "programs": results, "inputs": pins()}, indent=2) + "\n",
                      encoding="utf-8", newline="\n")


if __name__ == "__main__":
    main()
