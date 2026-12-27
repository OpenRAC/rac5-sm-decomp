"""Link European boot placements against the checked USA compiler outputs."""
import argparse
import json
import shutil
import re
from pathlib import Path

import boot_c_campaign as boot
import carry
import compile_boot_trial as compiler
import windows_runner
from compile_boot_trial import digest, normalized_digest
from elf import inspect_elf
from level_body_link import read_object
from r5900_assembly import run_tool

CONFIG = carry.CONFIG / "boot"


def symbols():
    names = {}
    for row in carry.rows(carry.ROOT / "config/boot/symbols.tsv"):
        names.setdefault(row["symbol"], int(row["address"], 16))
    for line in boot.LINKER_SYMBOLS:
        name, value = line.rstrip(";").split(" = ")
        names.setdefault(name, int(value, 16))
    for item in boot.REPLACEMENTS:
        names.setdefault(item.name, item.start)
    return names


def resolve(name, names, addresses):
    if re.fullmatch(r"(?:D|func)_PAL_[0-9A-Fa-f]{8}", name):
        return int(name[-8:], 16)
    value = names.get(name)
    if value is None and re.search(r"_[0-9A-Fa-f]{6,8}$", name):
        value = int(name.rsplit("_", 1)[1], 16)
    if value not in addresses:
        raise ValueError(f"unmapped boot symbol {name}")
    return addresses[value]


def variant(row):
    if row["state"] == "same":
        return None
    path = Path(row["source"]).name if row["source"] else "BinkSetSoundTrack.c"
    return carry.ROOT / "src/pal/boot" / path


def link_boot(path, objects, work, linker, *, variants=None):
    boot.check_inputs(objects)
    image = path.read_bytes()
    load, = [s for s in inspect_elf(path)["programs"] if s["type"] == 1]
    base = int(load["virtual_address"], 16) - load["file_offset"]
    names = symbols()
    addresses = {int(r["usa_address"], 16): int(r["pal_address"], 16)
                 for r in carry.rows(CONFIG / "addresses.tsv")}
    sizes = {int(r["start"], 0): int(r["body_bytes"]) for r in
             carry.rows(carry.ROOT / "config/boot/witness_boundaries.tsv")}
    owners = {item.start: item for item in boot.REPLACEMENTS}
    pieces, expected = {}, set()
    variants = variants or objects / "pal"
    pins = None
    for row in carry.rows(CONFIG / "bodies.tsv"):
        at, size = int(row["pal_address"], 16), int(row["pal_size"])
        item = owners[int(row["usa_address"], 16)] if row["usa_address"] else None
        if item and (boot.source_path(item.name) != carry.ROOT / row["source"]
                     or addresses[item.start] != at or sizes[item.start] != int(row["size"])):
            raise ValueError(f"incorrect boot counterpart at {at:#x}")
        source = variant(row)
        if source:
            if not source.is_file():
                continue
            obj = variants / (source.stem + ".o")
            if pins is None:
                pins = json.loads((variants / "manifest.json").read_text(encoding="utf-8"))
            if pins[source.name] != [normalized_digest(source), digest(obj)]:
                raise ValueError(f"{source.name}: stale PAL compilation")
        else:
            obj = objects / (boot.artifact_stem(item.name) + ".o")
        (work / "body.o").write_bytes(obj.read_bytes())
        parsed = read_object(work / "body.o")
        funcs = [s for s in parsed["symbols"] if s["type"] == 2 and s["shndx"]
                 and s["shndx"] < len(parsed["sections"])
                 and parsed["sections"][s["shndx"]]["name"] == ".text"]
        if (not funcs or min(s["value"] for s in funcs) != 0
                or max(s["value"] + s["size"] for s in funcs) != size
                or any(s["shndx"] == 0xfff2 for s in parsed["symbols"])):
            raise ValueError(f"{obj.name}: boot object extent or ownership differs")
        lines = []
        for symbol in parsed["symbols"]:
            name = symbol["name"]
            if name and not symbol["shndx"]:
                lines.append(f"{name} = 0x{resolve(name, names, addresses):08X};")
        locations = {".text": at}
        for section in parsed["sections"]:
            key = section["name"]
            if not section["size"] or key not in (".rodata", ".data", ".sdata", ".bss", ".sbss"):
                continue
            if key == ".data" and item and item.unwind:
                boot.require_retail_unwind(parsed, item.name, boot.retail_unwind(
                    lambda a, n: image[a - base:a - base + n],
                    addresses[names["module_frame_table"]], at))
            elif key == ".rodata" and item and item.pool:
                locations[key] = addresses[item.pool]
            elif key == ".data" and item and item.data:
                locations[key] = addresses[item.data]
            elif key != ".rodata" or source:
                raise ValueError(f"{obj.name}: unplaced {key}")
        lines.append("SECTIONS {")
        lines.extend(f"{k} 0x{v:08X} : {{ body.o({k}) }}" for k, v in locations.items())
        lines.append("}")
        (work / "body.ld").write_text("\n".join(lines) + "\n", encoding="ascii", newline="\n")
        run_tool([str(linker.resolve()), "-T", "body.ld", "-o", "body.elf", "body.o"],
                 work, work / "body.log")
        elf = work / "body.elf"
        linked = elf.read_bytes()
        sections = inspect_elf(elf)["sections"]
        for key, address in locations.items():
            section, = [s for s in sections if s["name"] == key]
            length = size if key == ".text" else section["size"]
            start = section["file_offset"]
            body = linked[start:start + length]
            off = address - base
            if (int(section["virtual_address"], 16) != address or section["size"] < length
                    or body != image[off:off + length]):
                raise ValueError(f"{obj.name}: PAL boot {key} differs at {address:#x}")
            if key == ".text":
                if (off, size) in expected:
                    raise ValueError("duplicate boot body")
                expected.add((off, size))
            if off in pieces and pieces[off] != body:
                raise ValueError(f"conflicting boot sections at {address:#x}")
            pieces[off] = body
    return list(pieces.items()), expected


def compile_variants(args):
    """Use the USA compiler, flags and assembler selected for each counterpart."""
    profile = compiler.check_profile(args.cpp, args.cc1, args.gnu_as)
    windows_runner.configure(args.windows_runner, profile)
    work = compiler.require_private_output(args.output_dir)
    export = compiler.require_private_output(args.boot_objects) / "pal"
    work.mkdir(parents=True, exist_ok=True)
    export.mkdir(parents=True, exist_ok=True)
    flags = compiler.cflags.load()
    owners = {item.start: item for item in boot.REPLACEMENTS}
    manifest = {}
    for row in carry.rows(CONFIG / "bodies.tsv"):
        path = variant(row)
        if not path or not path.is_file():
            continue
        route = row["source"] or "src/boot/BinkSetSoundSystem.c"
        original = carry.ROOT / route
        item = (owners[int(row["usa_address"], 16)] if row["usa_address"] else
                next(i for i in owners.values() if boot.source_path(i.name) == original))
        entry = compiler.cflags.for_source(flags, original)
        flags[path.relative_to(carry.ROOT).as_posix()] = entry
        compiler.require_source(path.read_text(encoding="utf-8"), path, path.stem)
        compiler.cflags.require_accepted_source(original, entry.compiler, profile)
        shutil.copyfile(path, work / path.name)
        if entry.pinned:
            for name, content in compiler.pinned_headers(original, path.read_bytes()).items():
                (work / name).write_bytes(content)
            compiler.compile_pinned(profile, flags, path, work, args.cpp, args.cc1, item)
        else:
            extra = compiler.check_extra_compiler(profile, entry.compiler,
                                                  dict(args.extra_bin).get(entry.compiler),
                                                  dict(args.extra_stage).get(entry.compiler), work)
            compiler.compile_extra(extra, flags, path, work, item)
        assembler, options = args.gnu_as, ()
        if not entry.assembler_pinned:
            selected = compiler.check_extra_assembler(profile, entry.assembler,
                                                       dict(args.as_bin).get(entry.assembler))
            assembler, options = selected["binary"], selected["flags"]["as"]
        assembly = work / (boot.artifact_stem(item.name) + ".s")
        if "-g" in entry.flags:
            assembly.write_bytes(compiler.without_build_directory(assembly.read_bytes()))
        stage = work
        if assembler.suffix.lower() == ".exe" and not windows_runner.serves(assembler):
            # Native Windows tools need a Windows-visible directory under WSL.
            stage = export / "assembler"
            stage.mkdir(exist_ok=True)
            shutil.copyfile(assembly, stage / assembly.name)
        obj = stage / (path.stem + ".o")
        compiler.run([str(assembler.resolve()), *options, "-o", obj.name, assembly.name],
                     stage, stage / (path.stem + ".as.log"))
        shutil.copyfile(obj, export / obj.name)
        manifest[path.name] = [normalized_digest(path), digest(obj)]
    (export / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"{len(manifest)} PAL boot variants compiled")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--version", required=True, choices=["pal"])
    parser.add_argument("--cpp", type=Path, required=True)
    parser.add_argument("--cc1", type=Path, required=True)
    parser.add_argument("--as", dest="gnu_as", type=Path, required=True)
    parser.add_argument("--output-dir", type=Path, required=True)
    parser.add_argument("--boot-objects", type=Path, default=carry.ROOT / "build/boot-compiled-objects")
    compiler.add_extra_arguments(parser)
    options = parser.parse_args()
    if options.unpinned_tools:
        parser.error("PAL requires pinned tools")
    compile_variants(options)
