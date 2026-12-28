#!/usr/bin/env python3
"""Describe initialised data in C and compare compiled objects with both releases."""
from __future__ import annotations

import argparse
import csv
import hashlib
import json
import math
import re
import struct
import subprocess
import sys
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass
from pathlib import Path
from typing import NamedTuple

import elf
import tool_pins
import versions
import windows_runner
from level_body_link import BodyLinkError, read_object
from level_source_layout import COPIES, MODULE_DIRS

ROOT = Path(__file__).resolve().parents[1]
TABLE = "config/data_in_c.tsv"
PROGRESS = "progress/data.tsv"
IDENT = r"[A-Za-z_][A-Za-z_0-9]*"
KEYWORDS = set("""auto break case char const continue default do double else enum extern float
for goto if int long register return short signed sizeof static struct switch typedef union
unsigned void volatile while asm inline restrict typeof __asm__ __attribute__ __typeof__""".split())
SCALARS = {"s8": "b", "u8": "B", "char": "b", "s16": "h", "u16": "H",
           "s32": "i", "u32": "I", "f32": "f"}
BUILTINS = {"signed char": "s8", "unsigned char": "u8", "short": "s16",
            "unsigned short": "u16", "int": "s32", "unsigned": "u32",
            "unsigned int": "u32", "float": "f32", "signed int": "s32"}
PREAMBLE = """typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
"""


class Place(NamedTuple):
    version: str
    program: str
    offset: int
    size: int


class Block(NamedTuple):
    label: str
    kind: str
    source: str
    name: str


def rows(path):
    with path.open(encoding="utf-8") as stream:
        for line in stream:
            if line.strip() and not line.startswith("#"):
                yield line.rstrip("\n").split("\t")


def save(path, text):
    path.parent.mkdir(parents=True, exist_ok=True)
    if not path.exists() or path.read_text(encoding="utf-8") != text:
        path.write_text(text, encoding="utf-8", newline="\n")


def number(value):
    return int(value, 16) if isinstance(value, str) and value.startswith("0x") else int(value)


def folder(program):
    return MODULE_DIRS.get(COPIES.get(program, program), "boot")


def placements():
    result = defaultdict(list)
    ends = {}
    for version, base in (("us", "config"), ("pal", "config/versions/pal")):
        for area in ("levels", "boot"):
            path = ROOT / base / area / "data_blocks.tsv"
            for program, offset, size, label in rows(path):
                if program == "program":
                    continue
                allowed = MODULE_DIRS if area == "levels" else (versions.get(version).exe,)
                if program not in allowed or not re.fullmatch(IDENT, label):
                    raise ValueError(f"{path}: invalid program or label {program} {label}")
                p = Place(version, program, int(offset, 16), int(size))
                key = version, program
                if p.size <= 0 or p.offset < ends.get(key, 0):
                    raise ValueError(f"overlap or invalid size at {p}")
                ends[key] = p.offset + p.size
                if any(q[:2] == key for q in result[label]):
                    raise ValueError(f"duplicate {label} in {program}")
                result[label].append(p)
                # The repeated code interval has the same layout but different data.
                for copy, owner in COPIES.items():
                    if program == owner:
                        result[label].append(p._replace(program=copy))
    if not result:
        raise ValueError("empty placement tables")
    return result


def sections_and_image(version, program):
    v = versions.get(version)
    boot = folder(program) == "boot"
    key = "boot" if boot else "LVL/" + program
    path = v.exe_path if boot else v.modules_dir / program
    image = path.read_bytes()
    pins = ROOT / "config/versions" / version / "programs.tsv"
    expected, = [r[-1] for r in rows(pins) if r[:2] == [key, "-"]]
    if hashlib.sha1(image).hexdigest() != expected:
        raise ValueError(f"{path}: disc hash mismatch")
    if boot:
        sections = []
        for s in elf.inspect_elf(path)["sections"]:
            if s["name"] in (".data", ".rodata", ".gcc_except_table"):
                start = number(s["virtual_address"])
                sections.append((s["name"], start, start + s["size"], s["file_offset"]))
        return sections, image
    return [(".data", 0, struct.unpack_from("<I", image, 4)[0], 0)], image


def read_program(version, program, places):
    sections, image = sections_and_image(version, program)
    for p in places:
        for name, start, end, at in sections:
            if start <= p.offset and p.offset + p.size <= end:
                pos = at + p.offset - start
                data = image[pos:pos + p.size]
                if len(data) == p.size:
                    yield p, name, data
                    break
        else:
            raise ValueError(f"outside initialised data: {p}")


def programs(groups):
    result = defaultdict(dict)
    for label, places in groups.items():
        for p in places:
            result[p[:2]][p] = label
    return result


def inputs(groups, evidence=False):
    data, uses = {}, defaultdict(list)
    for (version, program), places in programs(groups).items():
        data.update((p, raw) for p, _, raw in read_program(version, program, places))
        if evidence and program not in COPIES:
            path = ROOT / "build/data/places" / version / (program + ".json")
            info = json.loads(path.read_text(encoding="utf-8"))
            declarations = {number(k): v for k, v in info["evidence"].items()}
            for p, label in places.items():
                uses[label].extend(declarations.get(p.offset, ()))
    return data, uses


@dataclass(frozen=True)
class Layout:
    size: int
    align: int
    scalar: str = ""
    fields: tuple = ()
    pointer: str = ""

    def literal(self, raw, start):
        if self.scalar:
            value, = struct.unpack_from("<" + SCALARS[self.scalar], raw, start)
            if self.scalar == "f32":
                if not sensible(value):
                    raise ValueError("unsuitable float")
                text = format(value, ".9g")
                return text + ("f" if "." in text or "e" in text else ".0f")
            if self.scalar == "u32":
                cast = f"({self.pointer})" if self.pointer else ""
                return f"{cast}0x{value:X}U"
            return "0x80000000" if value == -2147483648 else str(value)
        return "{" + ", ".join(field.literal(raw, start + at) for at, field in self.fields) + "}"

    def fits(self, p, raw=None):
        if p.offset % self.align or p.size % self.size:
            return False
        if raw is None:
            return True
        if self.scalar:
            return self.scalar != "f32" or all(sensible(x) for x, in struct.iter_unpack("<f", raw))
        # Implicit C padding must reproduce zeros, including nested tail padding.
        for base in range(0, p.size, self.size):
            end = base
            for at, field in self.fields:
                pos = base + at
                if any(raw[end:pos]) or not field.fits(Place("", "", pos, field.size),
                                                       raw[pos:pos + field.size]):
                    return False
                end = pos + field.size
            if any(raw[end:base + self.size]):
                return False
        return True


def sensible(x):
    return math.isfinite(x) and (x == 0 or 1e-30 <= abs(x) <= 1e30)


def align(n, boundary):
    return (n + boundary - 1) // boundary * boundary


def layouts():
    """Read the plain EE struct declarations and emit them in dependency order."""
    types = {k: Layout(struct.calcsize("<" + fmt), struct.calcsize("<" + fmt), k)
             for k, fmt in SCALARS.items()}
    pending = {}
    preamble = PREAMBLE
    for path in sorted((ROOT / "include/data").glob("*.h")):
        text = re.sub(r"/\*.*?\*/|//[^\n]*", "", path.read_text(encoding="utf-8"), flags=re.S)
        text = re.sub(r"^\s*#.*$", "", text, flags=re.M)
        pattern = rf"(typedef\s+)?struct\s*({IDENT})?\s*\{{([^{{}}]*)\}}\s*({IDENT})?\s*;"
        for m in re.finditer(pattern, text):
            typedef, tag, body, alias = m.groups()
            name = alias if typedef else "struct " + (tag or "")
            if not name or name in pending or name in types:
                raise ValueError(f"{path}: invalid or duplicate type {name}")
            pending[name] = (tag, body, m.group())
        if re.sub(pattern, "", text).strip():
            raise ValueError(f"{path}: unsupported declaration")
    while pending:
        before = len(pending)
        for name, (tag, body, definition) in list(pending.items()):
            size, alignment, fields = 0, 1, []
            for item in body.strip().rstrip(";").split(";"):
                match = re.fullmatch(rf"(.+?[\s*])({IDENT})((?:\s*\[\s*\d+\s*\])*)", item.strip(), re.S)
                if not match:
                    raise ValueError(f"{name}: unsupported field {item}")
                base, _, dims = match.groups()
                kind = scalar_type(base) or base.strip()
                if kind not in types:
                    break
                field = Layout(4, 4, "u32", pointer=base.strip()) if "*" in base else types[kind]
                for n in reversed(list(map(int, re.findall(r"\d+", dims)))):
                    if not 0 < n * field.size <= 16_777_216:
                        raise ValueError(f"{name}: invalid array extent")
                    field = Layout(n * field.size, field.align, fields=tuple(
                        (i * field.size, field) for i in range(n)))
                alignment = max(alignment, field.align)
                size = align(size, field.align)
                fields.append((size, field))
                size += field.size
            else:
                types[name] = Layout(align(size, alignment), alignment, fields=tuple(fields))
                if tag:
                    types["struct " + tag] = types[name]
                preamble += definition + "\n"
                del pending[name]
        if len(pending) == before:
            raise ValueError(f"unknown or recursive field type in {list(pending)}")
    return types, preamble


def scalar_type(text):
    if "*" in text:
        return "u32"
    text = re.sub(r"\b(?:extern|static|const|volatile|register)\b|\[[^]]*\]", "", text)
    text = " ".join(text.split())
    return text if text in SCALARS else BUILTINS.get(text)


def infer(places, uses, data, types):
    declared = {scalar_type(t) for _, _, t in uses}
    declared.discard(None)
    strings = all(re.fullmatch(rb"[\t\n\r -~]+\x00+", data[p]) for p in places)
    candidates = list(declared) if len(declared) == 1 else []
    if strings:
        candidates.append("char")
    for kind in candidates + ["u32", "u16", "u8"]:
        if kind == "char" and not strings:
            continue
        if all(types[kind].fits(p, data[p]) for p in places):
            return kind


def catalog():
    result = {}
    for row in rows(ROOT / TABLE):
        block = Block(*row)
        if block.label in result:
            raise ValueError(f"duplicate row {block.label}")
        result[block.label] = block
    return result


def validate(blocks, groups, types, data=None):
    if blocks.keys() != groups.keys():
        raise ValueError(f"labels differ: {sorted(blocks.keys() ^ groups.keys())[:5]}")
    names = set(KEYWORDS) | set(types)
    files = Counter()
    for label, block in blocks.items():
        if not re.fullmatch(IDENT, block.name) or block.name in names or (
                block.name in groups and block.name != label):
            raise ValueError(f"invalid or taken name: {block.name}")
        names.add(block.name)
        if not re.fullmatch(r"src/data/[a-z0-9_]+/[a-z0-9_]+\.c", block.source):
            raise ValueError(f"invalid source path {block.source}")
        homes = {folder(p.program) for p in groups[label]}
        expected = next(iter(homes)) if len(homes) == 1 else "shared"
        if block.source.split("/")[2] != expected:
            raise ValueError(f"{label} belongs in src/data/{expected}/")
        files[block.source] += 1
        if files[block.source] > 400:
            raise ValueError(f"too many blocks in {block.source}")
        for p in groups[label]:
            if block.kind not in types or not types[block.kind].fits(p, data[p] if data else None):
                raise ValueError(f"{label}: {block.kind} does not fit {p}")


def declaration(block, places, types, zero):
    counts = {p.size // types[block.kind].size for p in places}
    extent = str(next(iter(counts))) if len(counts) == 1 else ""
    head = f"{block.kind} {block.name}[{extent}] = "
    if zero:
        # A shared zero array with a different size per program needs a private bound.
        if not extent:
            head = f"{block.kind} {block.name}[SIZE_{block.label}] = "
        return head + "{0}; /* " + block.label + " */"
    return head + '{\n#include "data_inc/' + block.label + '.inc"\n};'


def check_note(note):
    if (re.search(r"(?<![A-Za-z_])\d|0[xX]|[A-Fa-f0-9]{8}", note)
            or "\\" in note or "??" in note or "\0" in note):
        raise ValueError("use words only in data comments")


DEFINITION = re.compile(
    rf"((?:struct )?{IDENT}) ({IDENT})\[(?:\d*|SIZE_{IDENT})\] = "
    rf'(?:\{{\n#include "data_inc/({IDENT})\.inc"\n\}};|\{{0\}}; /\* ({IDENT}) \*/)')
COMMENT = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)
SPACE = re.compile(r"\s*")


def sources():
    """Read only the two public definition forms. Preserve leading comments by label."""
    blocks, notes, zeros, definitions = {}, {}, set(), {}
    for path in sorted((ROOT / "src/data").rglob("*")):
        if path.is_dir():
            continue
        source = path.relative_to(ROOT).as_posix()
        if path.suffix != ".c":
            raise ValueError(f"unexpected data file {source}")
        text = path.read_text(encoding="utf-8").strip()
        pos = 0
        while True:
            start = pos
            while m := COMMENT.match(text, pos):
                check_note(m.group())
                pos = SPACE.match(text, m.end()).end()
            match = DEFINITION.match(text, pos)
            if not match:
                raise ValueError(f"{source}: unexpected data source at character {pos}")
            kind, name, include, zero = match.groups()
            label = include or zero
            if label in blocks:
                raise ValueError(f"duplicate definition {label}")
            blocks[label] = Block(label, kind, source, name)
            notes[label] = text[start:pos].strip()
            definitions[label] = match.group()
            if zero:
                zeros.add(label)
            pos = SPACE.match(text, match.end()).end()
            while "\n" not in text[match.end():pos] and (tail := COMMENT.match(text, pos)):
                check_note(tail.group())
                notes[label] = (notes[label] + "\n" + tail.group()).strip()
                pos = SPACE.match(text, tail.end()).end()
            if pos == len(text):
                break
    return blocks, notes, zeros, definitions


def check(groups, types):
    blocks = catalog()
    validate(blocks, groups, types)
    found, _, zeros, definitions = sources()
    if found != blocks:
        raise ValueError("data catalogue and source definitions disagree")
    for label, block in blocks.items():
        if declaration(block, groups[label], types, label in zeros) != definitions[label]:
            raise ValueError(f"wrong extent for {label}")
    return blocks, definitions, zeros


def write(blocks, groups, types, notes, zeros):
    validate(blocks, groups, types)
    files = defaultdict(list)
    table = ["# label\ttype\tsource file\tname"]
    for label, block in sorted(blocks.items()):
        table.append("\t".join(block))
        note = notes.get(label, "")
        body = declaration(block, groups[label], types, label in zeros)
        files[block.source].append((note + "\n" if note else "") + body)
    old = {p.relative_to(ROOT).as_posix() for p in (ROOT / "src/data").rglob("*.c")}
    if old - files.keys():
        raise ValueError("move obsolete source files out of src/data before rewriting")
    for source, items in files.items():
        save(ROOT / source, "\n\n".join(items) + "\n")
    save(ROOT / TABLE, "\n".join(table) + "\n")


def topic_map():
    with (ROOT / "config/function_roles.tsv").open(encoding="utf-8") as f:
        return {r["source"]: re.sub("[^a-z0-9]+", "_", r["subsystem"].lower()).strip("_")[:50]
                for r in csv.DictReader(f, delimiter="\t")}


def boot_names(groups, types):
    """Use an unambiguous retail name at a boot block's exact start."""
    path = ROOT / "config/boot/symbols.tsv"
    if not path.exists():
        return {}
    names = defaultdict(set)
    for name, address, _, section in rows(path):
        if (section in (".data", ".rodata", ".gcc_except_table")
                and re.fullmatch(IDENT, name) and name not in KEYWORDS
                and name not in types and name not in groups):
            names[int(address, 16)].add(name)
    result = {}
    for label, places in groups.items():
        for p in places:
            if p.version == "us" and folder(p.program) == "boot" and len(names[p.offset]) == 1:
                result[label] = next(iter(names[p.offset]))
    counts = Counter(result.values())
    return {label: name for label, name in result.items() if counts[name] == 1}


def split(groups, types):
    data, uses = inputs(groups, True)
    roles = topic_map()
    blocks = catalog() if (ROOT / TABLE).exists() else {}
    found, notes, _, _ = sources()
    if found.keys() - groups.keys():
        raise ValueError("source labels missing from placements")
    counts = Counter(b.source for b in {**found, **blocks}.values())
    names = boot_names(groups, types)
    taken = {b.name for b in [*blocks.values(), *found.values()]}
    zeros = set()
    for label, places in sorted(groups.items()):
        if all(not any(data[p]) for p in places):
            zeros.add(label)
        kind = infer(places, uses[label], data, types)
        name = names.get(label, label)
        if label in blocks or label in found:
            left = blocks.get(label, found.get(label))
            right = found.get(label, left)
            merged = []
            for a, b, default in zip(left, right, (label, kind, None, name)):
                if a != b and default not in (a, b):
                    raise ValueError(f"conflicting edits for {label}: {a}, {b}")
                merged.append(b if a == default else a)
            blocks[label] = Block(*merged)
            continue
        homes = {folder(p.program) for p in places}
        home = next(iter(homes)) if len(homes) == 1 else "shared"
        topics = Counter(roles[path] for _, path, _ in uses[label] if roles.get(path))
        topic = min(topics, key=lambda t: (-topics[t], t)) if topics else "unnamed"
        stem = f"src/data/{home}/{topic}"
        source = stem + ".c"
        index = 1
        while counts[source] >= 400:
            index += 1
            source = f"{stem}_{index}.c"
        counts[source] += 1
        blocks[label] = Block(label, kind, source, label if name in taken else name)
    validate(blocks, groups, types, data)
    write(blocks, groups, types, notes, zeros)


def edit(args, groups, types):
    found, notes, zeros, _ = sources()
    blocks = catalog()
    if found.keys() != blocks.keys():
        raise ValueError("run split to reconcile missing labels")
    if args.command == "set":
        check(groups, types)
        if not args.labels or not (args.type or args.name or args.comment):
            raise ValueError("set needs labels and a change")
        if args.comment:
            check_note(args.comment)
            if any(x in args.comment for x in ("*/", "/*", "\n", "\r")):
                raise ValueError("invalid comment")
        for label in args.labels:
            b = blocks[label]
            blocks[label] = b._replace(kind=args.type or b.kind, name=args.name or b.name)
            if args.comment:
                notes[label] = (notes[label] + "\n/* " + args.comment + " */").strip()
        selected = {k: groups[k] for k in args.labels}
        data, _ = inputs(selected)
        validate({k: blocks[k] for k in selected}, selected, types, data)
    write(blocks, groups, types, notes, zeros)


def compiler(args):
    tool_pins.allow(False)
    level = json.loads((ROOT / "config/levels/compiler_trial.json").read_text(encoding="utf-8"))
    profile = json.loads((ROOT / level["base_profile"]).read_text(encoding="utf-8"))
    cc = profile["extra_compilers"]["prodg2953"]["tools"]
    pins = [(args.cpp, profile["tools"]["cpp_sha256"]), (args.cc1, cc["cc1_sha256"]),
            (args.assembler, profile["tools"]["as_sha256"])]
    prefix = []
    if args.wsl:
        # Keep the many small include file writes on the native filesystem.
        prefix = ["wsl.exe", "-d", args.wsl]
        if args.wsl_user:
            prefix += ["-u", args.wsl_user]
        prefix.append("--")
        if args.windows_runner:
            pins.append((args.windows_runner, profile["windows_runner"]["sha256"]))
        paths = [p.as_posix() for p, _ in pins]
        if not all(p.startswith("/") for p in paths):
            raise ValueError("supply absolute Linux tool paths with --wsl")
        hashes = subprocess.check_output([*prefix, "sha256sum", "--", *paths], text=True)
        for (path, pin), line in zip(pins, hashes.splitlines(), strict=True):
            tool_pins.check(path.name, path, line.split()[0], pin, f"wrong tool: {path}")
        cpp, cc1, assembler = paths[:3]
        compile_cmd = paths[3:] + [cc1]
    else:
        for path, pin in pins:
            tool_pins.check(path.name, path, hashlib.sha256(path.read_bytes()).hexdigest(), pin,
                            f"{path} differs from its compiler trial")
        windows_runner.configure(args.windows_runner, profile)
        cpp, cc1, assembler = (str(p.resolve()) for p, _ in pins)
        compile_cmd = windows_runner.command([cc1])
    flags = profile["flags"]
    return [[*prefix, cpp, *flags["cpp"]],
            [*prefix, *compile_cmd, *flags["cc1"], "blocks.i", "-o", "blocks.s"],
            [*prefix, assembler, *flags["as"], "-o", "blocks.o", "blocks.s"]]


def compiled(path):
    obj = read_object(path)
    result = {}
    for sym in obj["symbols"]:
        if sym["bind"] != 1 or sym["type"] != 1:
            continue
        name, at, size = sym["name"], sym["value"], sym["size"]
        section = obj["sections"][sym["shndx"]]
        if (name in result or at + size > section["size"] or section.get("relocs")
                or section["type"] not in (1, 8)):
            raise ValueError(f"invalid or relocatable data symbol {name}")
        result[name] = bytes(size) if section["type"] == 8 else section["contents"][at:at + size]
    return result


def verify_program(key, places, blocks, definitions, types, preamble, commands, failed=None):
    version, program = key
    work = ROOT / "build/data" / version / program
    inc = work / "data_inc"
    inc.mkdir(parents=True, exist_ok=True)
    source = [preamble]
    includes = {}
    expected = {}
    for p, section, raw in read_program(version, program, places):
        label = places[p]
        b = blocks[label]
        layout = types[b.kind]
        if not layout.fits(p, raw):
            raise ValueError(f"{label}: {b.kind} cannot represent {p}")
        if "#include" in definitions[label]:
            values = [layout.literal(raw, i) for i in range(0, p.size, layout.size)]
            text = "".join(", ".join(values[i:i + 12]) + ",\n" for i in range(0, len(values), 12))
            filename = label + ".inc"
            path = inc / filename
            try:
                previous = path.read_bytes()
            except FileNotFoundError:
                previous = None
            if previous != text.encode("ascii"):
                path.write_text(text, encoding="ascii", newline="\n")
            includes[filename] = text
        elif f"[SIZE_{label}]" in definitions[label]:
            source.append(f"#define SIZE_{label} {p.size // layout.size}")
        source.extend([definitions[label],
                       f"typedef char check_{label}[(sizeof({b.kind}) == {layout.size} && "
                       f"sizeof({b.name}) == {p.size}) ? 1 : -1];"])
        expected[b.name] = section, raw, label
    unit = "\n".join(source) + "\n"
    save(work / "blocks.c", unit)
    # Old 32-bit cpp cannot stat large inode numbers on some mounted filesystems.
    # Expand the sole permitted include form and give cpp the text on stdin.
    text = re.sub(r'#include "data_inc/(\w+\.inc)"', lambda m: includes[m[1]], unit)
    with (work / "blocks.i").open("wb") as out:
        subprocess.run(commands[0], cwd=work, input=text.encode(), stdout=out, check=True)
    for cmd in commands[1:]:
        subprocess.run(cmd, cwd=work, check=True)
    actual = compiled(work / "blocks.o")
    if expected.keys() != actual.keys():
        raise ValueError(f"{program}: unexpected symbol set {sorted(expected.keys() ^ actual.keys())[:5]}")
    totals, matched = Counter(), Counter()
    for name, (section, raw, label) in expected.items():
        totals[section] += len(raw)
        if actual[name] == raw:
            matched[section] += len(raw)
        else:
            if failed is not None:
                failed.add(label)
            print(f"{version} {program}: mismatch in {name}", file=sys.stderr)
    print(version, program, sum(matched.values()), "/", sum(totals.values()), flush=True)
    return [(version, program, s, size, matched[s]) for s, size in totals.items()]


def progress():
    path = ROOT / PROGRESS
    result = {}
    if path.exists():
        for version, program, section, total, matched in rows(path):
            key = version, program, section
            if (key in result or version not in ("us", "pal") or int(total) <= 0
                    or not 0 <= int(matched) <= int(total)):
                raise ValueError(f"invalid data progress for {key}")
            result[key] = int(total), int(matched)
    return result


def measures(total, matched):
    return {"total_data": str(total), "matched_data": str(matched),
            "matched_data_percent": 100.0 * matched / total if total else 0.0}


def by_program(version):
    totals, matches = Counter(), Counter()
    for (v, program, _), (total, matched) in progress().items():
        if v == version:
            totals[program] += total
            matches[program] += matched
    return {p: measures(n, matches[p]) for p, n in totals.items()}


def check_progress(groups):
    sizes = Counter()
    boot = {}
    for version in ("us", "pal"):
        path = ROOT / "config/versions" / version / "programs.tsv"
        boot[version] = [(s, int(a, 16), int(a, 16) + int(n))
                         for name, s, a, n, *_ in rows(path)
                         if name == "boot" and s in (".data", ".rodata", ".gcc_except_table")]
    for places in groups.values():
        for p in places:
            if p.program in COPIES:
                continue
            section = ".data"
            if folder(p.program) == "boot":
                section, = [s for s, a, b in boot[p.version] if a <= p.offset and p.offset + p.size <= b]
            sizes[p.version, p.program, section] += p.size
    recorded = {key: n for key, (n, _) in progress().items()}
    if sizes != recorded:
        raise ValueError("data progress does not cover the placement tables")


def verify(args, groups, types, preamble):
    blocks, definitions, _ = check(groups, types)
    commands = compiler(args)
    results = [(*k, *v) for k, v in progress().items() if args.version and k[0] != args.version]
    all_places = programs(groups)

    def compare(key):
        version, program = key
        places = all_places[key]
        failed = set()
        measured = verify_program(key, places, blocks, definitions, types, preamble, commands, failed)
        for copy, owner in COPIES.items():
            if owner == program:
                other = version, copy
                verify_program(other, all_places[other], blocks, definitions, types, preamble, commands, failed)
                # Count this module once. Each block must pass in both files.
                row, = measured
                lost = sum(p.size for p, label in places.items() if label in failed)
                measured = [(*row[:4], row[3] - lost)]
        return measured

    keys = [key for key in all_places if key[1] not in COPIES and
            (not args.version or key[0] == args.version)]
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        for measured in pool.map(compare, keys):
            results.extend(measured)
    header = "# version\tprogram\tsection\tbytes\tbytes that match\n"
    save(ROOT / PROGRESS, header + "".join("\t".join(map(str, r)) + "\n" for r in sorted(results)))
    if any(r[3] != r[4] for r in results if not args.version or r[0] == args.version):
        raise ValueError("data mismatch")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("command", choices=("split", "rewrite", "verify", "check", "set"))
    parser.add_argument("labels", nargs="*")
    parser.add_argument("--version", choices=("us", "pal"))
    parser.add_argument("--name")
    parser.add_argument("--type")
    parser.add_argument("--comment")
    parser.add_argument("--cpp", type=Path)
    parser.add_argument("--cc1", type=Path)
    parser.add_argument("--as", dest="assembler", type=Path)
    parser.add_argument("--wsl", metavar="DISTRO", help="run the tools in WSL from Windows")
    parser.add_argument("--wsl-user")
    parser.add_argument("-j", "--jobs", type=int, default=1, help="programs to compile in parallel")
    windows_runner.add_argument(parser)
    args = parser.parse_args()
    if args.jobs < 1:
        parser.error("--jobs must be positive")
    if args.command != "set" and (args.labels or args.type or args.name or args.comment):
        parser.error("labels and edits require set")
    # Refuse gaps and out-of-section input before publishing any coverage.
    import data_places
    for version in ("us", "pal"):
        for path, scope in data_places.tables(version):
            data_places.validate(path.read_text(encoding="utf-8").splitlines(), scope)
    groups = placements()
    types, preamble = layouts()
    if args.command == "split":
        split(groups, types)
    elif args.command == "verify":
        if not all((args.cpp, args.cc1, args.assembler)):
            parser.error("verify requires --cpp, --cc1 and --as")
        verify(args, groups, types, preamble)
    elif args.command == "check":
        check(groups, types)
        check_progress(groups)
    else:
        edit(args, groups, types)
    print(f"{len(groups)} data blocks")


if __name__ == "__main__":
    try:
        main()
    except (ValueError, OSError, KeyError, BodyLinkError, subprocess.CalledProcessError) as error:
        sys.exit(str(error))
