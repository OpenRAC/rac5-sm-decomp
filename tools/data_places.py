#!/usr/bin/env python3
"""Locate initialised data using the two dumps and the level gates' compiler output.

Run with --objects DIR (the level gate's --output-dir, including pal/bodies)
after both gates. The default is the gates' exported build/level-c-gate objects.
--join applies reviewed cuts and joins to the public tables. --check replays them
without writing. Neither operation needs the discs or certifies a C match.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import re
from bisect import bisect_left, bisect_right
from collections import Counter, defaultdict
from functools import lru_cache
from itertools import pairwise
from pathlib import Path

import boot_symbols
import carry
import level_body_link as link
import pal_boot_gate
import pal_level_gate
import rel
from level_source_layout import PINNED_INCLUDE, pinned_headers

ROOT = carry.ROOT
CONFIG = ROOT / "config"
LEVELS = CONFIG / "levels"
BOOT = {"us": "SCUS_976.15", "pal": "SCES_550.19"}
SECTIONS = (".data", ".rodata", ".gcc_except_table")
HEADER = "# program\toffset\tsize\tlabel"
JOIN_HEADER = "# label\tnext label\treason"
CUT_HEADER = "# previous\tfragment\toffset\tlabel\treason"
PARTS = "# interior\t"
# Independent coverage controls for disc-free checks. USA start/end, PAL start/end.
# Each run with the discs measures these again before writing anything.
BOUNDS = {
    "FRONTEND.REL": (0x027D00, 0x10A500, 0x028E00, 0x0CB100),
    "LEVEL_01.REL": (0x1EF180, 0x22B880, 0x1F0600, 0x22CD00),
    "LEVEL_02.REL": (0x203E00, 0x242D80, 0x205300, 0x244200),
    "LEVEL_03.REL": (0x207800, 0x246700, 0x208D80, 0x247C00),
    "LEVEL_04.REL": (0x208300, 0x246080, 0x209800, 0x247580),
    "LEVEL_05.REL": (0x1DE500, 0x217580, 0x1DFA00, 0x218A00),
    "LEVEL_06.REL": (0x1DE080, 0x218600, 0x1DF600, 0x219B00),
    "LEVEL_07.REL": (0x203480, 0x241180, 0x204A00, 0x242680),
    "LEVEL_08.REL": (0x237D00, 0x27AB00, 0x239280, 0x27C000),
    "LEVEL_09.REL": (0x1D8F80, 0x213000, 0x1DA480, 0x214500),
    "LEVEL_10.REL": (0x1F8180, 0x234C80, 0x1F9680, 0x236180),
    "LEVEL_15.REL": (0x143E00, 0x173A00, 0x145500, 0x175100),
    "LEVEL_16.REL": (0x19AC00, 0x1DA580, 0x19BF80, 0x1DB880),
    "LEVEL_17.REL": (0x18E200, 0x1CB880, 0x18F680, 0x1CCC80),
    "LEVEL_18.REL": (0x19C080, 0x1DA900, 0x19D480, 0x1DBC80),
    "LEVEL_19.REL": (0x19BD80, 0x1DA700, 0x19D200, 0x1DBB80),
    "LEVEL_20.REL": (0x0FD300, 0x131F00, 0x0FE500, 0x133080),
    "LEVEL_22.REL": (0x14E500, 0x17D480, 0x14F780, 0x17E700),
    "LEVEL_23.REL": (0x1C2580, 0x1F8D00, 0x1C3980, 0x1FA080),
    "LEVEL_24.REL": (0x1BFE00, 0x1F7780, 0x1C1280, 0x1F8C00),
}


def expected(version):
    offset = 2 if version == "pal" else 0
    sections = {m: [(".data", a[offset], a[offset + 1])] for m, a in BOUNDS.items()}
    boot = []
    for line in (CONFIG / "versions" / version / "programs.tsv").read_text().splitlines():
        if line.startswith("boot\t"):
            _, name, address, size, *_ = line.split("\t")
            if name in SECTIONS:
                start = int(address, 16)
                boot.append((name, start, start + int(size)))
    if [s[0] for s in boot] != list(SECTIONS):
        raise ValueError("missing boot sections")
    sections[BOOT[version]] = boot
    return sections


def tables(version):
    folder = carry.CONFIG if version == "pal" else CONFIG
    for area in ("boot", "levels"):
        yield folder / area / "data_blocks.tsv", {
            m: parts for m, parts in expected(version).items()
            if (area == "boot") == (m == BOOT[version])}


def validate_partition(lines, programs):
    rows = iter(lines)
    if next(rows, None) != HEADER:
        raise ValueError("incorrect data table header")
    for program, parts in programs.items():
        seen = set()
        for section, cursor, end in parts:
            while cursor < end:
                row = next(rows, "").split("\t")
                if len(row) != 4 or row[0] != program or int(row[1], 16) != cursor:
                    raise ValueError(f"missing or unordered {program} {section} at {cursor:#x}")
                size, label = int(row[2]), row[3]
                if size <= 0 or cursor + size > end:
                    raise ValueError(f"{program}: bad extent at {cursor:#x}")
                if label in seen or not re.fullmatch(r"[a-zA-Z_]\w*", label, re.ASCII):
                    raise ValueError(f"{program}: duplicate or invalid label {label}")
                seen.add(label)
                cursor += size
    if next(rows, None) is not None:
        raise ValueError("extra data rows")


def validate(lines, programs):
    """Check each extent and include interior labels in the uniqueness check."""
    validate_partition(fragments(lines), programs)


def read_joins(lines):
    rows = iter(lines)
    if next(rows, None) != JOIN_HEADER:
        raise ValueError("incorrect join table header")
    joins = set()
    for line in rows:
        fields = line.split("\t")
        if len(fields) != 3 or not re.fullmatch("[A-Za-z]+(?: [A-Za-z]+)*", fields[2]):
            raise ValueError(f"expected two labels and a reason in words: {line}")
        first, second, _ = fields
        if not all(re.fullmatch(r"[a-zA-Z_]\w*", name, re.ASCII) for name in (first, second)):
            raise ValueError(f"invalid label in join: {line}")
        if first == second or (first, second) in joins:
            raise ValueError(f"invalid or repeated join: {line}")
        joins.add((first, second))
    return joins


def fragments(lines):
    """Recover the unjoined rows, including the names of interior addresses."""
    rows = iter(lines)
    yield next(rows, "")
    line = next(rows, None)
    while line is not None:
        program, address, size, label = line.split("\t")
        start = int(address, 16)
        end = start + int(size)
        line = next(rows, None)
        if line is not None and line.startswith(PARTS):
            for part in line[len(PARTS):].split("\t"):
                offset, name = part.split(":")
                at = int(offset, 16)
                if not start < at < end:
                    raise ValueError(f"{program}: invalid interior address {part}")
                yield f"{program}\t0x{start:08X}\t{at-start}\t{label}"
                start, label = at, name
            line = next(rows, None)
        yield f"{program}\t0x{start:08X}\t{end-start}\t{label}"


def read_cuts(lines):
    """An interior cut, or an ambiguous fragment distinguished by its predecessor."""
    rows = iter(lines)
    if next(rows, None) != CUT_HEADER:
        raise ValueError("incorrect cut table header")
    cuts = {}
    for line in rows:
        fields = line.split("\t")
        if len(fields) != 5:
            raise ValueError(f"invalid cut: {line}")
        previous, fragment, offset, label, reason = fields
        names = (fragment, label) if previous == "-" else (previous, fragment, label)
        if (not all(re.fullmatch(r"[a-zA-Z_]\w*", name, re.ASCII) for name in names)
                or not re.fullmatch(r"0|[1-9][0-9]*", offset)
                or not re.fullmatch("[A-Za-z]+(?: [A-Za-z]+)*", reason)
                or (offset == "0") != (previous != "-")
                or label in (previous, fragment) or previous == fragment
                or (previous, fragment) in cuts):
            raise ValueError(f"invalid cut: {line}")
        cuts[previous, fragment] = int(offset), label
    return cuts


def refine_fragments(blocks, cuts, replay, unused):
    """Apply reviewed boundaries within a section. Replaying a cut checks its label."""
    result = []
    previous = None
    for i, (at, size, name) in enumerate(blocks):
        key = previous, name
        if key in cuts:
            unused.discard(key)
            name = cuts[key][1]
        elif key in replay:
            unused.discard(replay[key])
        key = "-", name
        if key in cuts:
            unused.discard(key)
            offset, tail = cuts[key]
            if size < offset or (size == offset and
                                 (i + 1 == len(blocks) or blocks[i + 1][2] != tail)):
                raise ValueError(f"{name}: invalid cut at {offset}")
            if size > offset:
                result.append((at, offset, name))
                at, size, name = at + offset, size - offset, tail
        result.append((at, size, name))
        previous = name
    return result


def join_tables(inputs, joins, cuts=None):
    """Refine boundaries and check all edges before collapsing chains."""
    outputs = {}
    unused = joins.copy()
    cuts = cuts or {}
    unused_cuts = set(cuts)
    replay = {(prev, label): (prev, name) for (prev, name), (offset, label) in cuts.items()
              if offset == 0}
    if len(replay) != sum(offset == 0 for offset, _ in cuts.values()) or replay.keys() & cuts.keys():
        raise ValueError("ambiguous cut labels")
    for path, (lines, scope) in inputs.items():
        raw = list(fragments(lines))
        validate_partition(raw, scope)
        rows = iter(raw[1:])
        result = [HEADER]
        for program, sections in scope.items():
            blocks = []
            positions = {}
            for section, at, end in sections:
                pieces = []
                while at < end:
                    _, _, size, name = next(rows).split("\t")
                    pieces.append((at, int(size), name))
                    at += int(size)
                for piece in refine_fragments(pieces, cuts, replay, unused_cuts):
                    name = piece[2]
                    if name in positions:
                        raise ValueError(f"{program}: duplicate fragment {name}")
                    positions[name] = section, len(blocks)
                    blocks.append(piece)
            for a, b in joins:
                if a in positions and b in positions:
                    section, index = positions[a]
                    if positions[b] != (section, index + 1):
                        raise ValueError(f"{path}: {program}: {a} and {b} are not adjacent")
                    unused.discard((a, b))
            i = 0
            while i < len(blocks):
                start, size, first = blocks[i]
                parts = []
                i += 1
                while i < len(blocks) and (blocks[i - 1][2], blocks[i][2]) in joins:
                    at, length, name = blocks[i]
                    parts.append(f"0x{at:08X}:{name}")
                    size += length
                    i += 1
                result.append(f"{program}\t0x{start:08X}\t{size}\t{first}")
                if parts:
                    result.append(PARTS + "\t".join(parts))
        validate_partition((line for line in result if not line.startswith(PARTS)), scope)
        outputs[path] = "\n".join(result) + "\n"
    if unused_cuts:
        raise ValueError(f"unused cut: {min(unused_cuts)}")
    if unused:
        a, b = min(unused)
        raise ValueError(f"no program contains both {a} and {b}")
    return outputs


def reviewed_tables(generated=None):
    inputs = {}
    for version in BOOT:
        for path, scope in tables(version):
            text = generated[path] if generated is not None else path.read_text(encoding="utf-8")
            inputs[path] = text.splitlines(), scope
    joins = read_joins((CONFIG / "data_joins.tsv").read_text(encoding="utf-8").splitlines())
    cuts = read_cuts((CONFIG / "data_cuts.tsv").read_text(encoding="utf-8").splitlines())
    return join_tables(inputs, joins, cuts)


def bss_start(data, names, fields):
    """SNR2 has no BSS header. The name pool follows the zero-filled storage.

    On both discs, the first local target in that tail is exactly the first
    128-byte boundary after the last nonzero byte. Keep preceding alignment.
    Reject a new layout if a fixup writes into this range or the target moves.
    """
    zero = len(data[:names].rstrip(b"\0"))
    start = (zero + 127) & ~127
    first = min((value for _, value in fields.values() if zero <= value < names), default=None)
    if first != start or max(fields, default=0) >= start:
        raise ValueError("ambiguous SNR2 zero tail")
    return start


def object_info(source, directory, pins, alternates):
    path = Path(source)
    variant = source.startswith("src/pal/")
    if directory:
        work = directory / ("pal" if variant else "") / "bodies" / path.name
        obj = work / (path.stem + ".o")
        code = work / path.name
    else:
        prefix = "pal_" if variant else "body_"
        obj = ROOT / "build/level-c-gate" / (prefix + path.stem + ".o")
        code = ROOT / path
    raw = code.read_bytes().replace(b"\r\n", b"\n")
    if not variant:
        pin = pins[source]
        allowed = alternates.get(source, {}).get("alternates", [])
        if (hashlib.sha256(raw).hexdigest() != pin["source_sha256_lf"] or
                hashlib.sha256(obj.read_bytes()).hexdigest() not in [pin["object_sha256"], *allowed]):
            raise ValueError(f"stale gate output for {source}")
    if b"#include" in raw:
        if directory:
            for name, digest in PINNED_INCLUDE.findall(raw):
                header = (work / name.decode("ascii")).read_bytes().replace(b"\r\n", b"\n")
                if hashlib.sha256(header).hexdigest() != digest.decode("ascii"):
                    raise ValueError(f"stale header for {source}")
                raw += b"\n" + header
        else:
            raw += b"\n" + b"\n".join(pinned_headers(code, raw).values())
    parsed = link.read_object(obj)
    refs = defaultdict(list)
    pools = {}
    for fix in parsed["relocs"]:
        symbol = parsed["symbols"][fix["sym"]]
        section = parsed["sections"][symbol["shndx"]] if symbol["shndx"] < len(parsed["sections"]) else None
        if symbol["shndx"] == 0 and fix["type"] in (2, 5, 6):
            at = fix["offset"]
            refs[symbol["name"]].append((at, fix["type"], int.from_bytes(
                parsed["text"][at:at + 2], "little", signed=True)))
        elif section and section["name"] in (".rodata", ".data") and fix["type"] == 5:
            pools[fix["offset"]] = section["size"]
    return raw.decode("utf-8"), dict(refs), pools


# A restricted declarator reader. Unknown layouts remain open. Do not infer a
# record's end from padding fields unless every member has a known EE layout.
COMMENTS = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)
DECL = re.compile(r'\bextern\s+(?:"C"\s+)?([^;{}]+);')
NAME = re.compile(r"([\w$]+)\s*((?:\s*\[[^\]]*\])*)$")
ASM = re.compile(r'\s*__asm__?\s*\(\s*"([^"]+)"\s*\)')
RECORD = re.compile(r"typedef\s+struct(?:\s+\w+)?\s*\{([^{}]+)\}\s*(\w+)\s*;")
WIDTH = {"char": 1, "short": 2, "short int": 2, "int": 4, "float": 4,
         "double": 8, "long long": 8, "long long int": 8}


def declarations(text):
    for match in re.finditer(r'\bextern\s+(?:\"C\"\s+)?(struct(?:\s+\w+)?\s*\{[^{}]+\}\s*\**)\s*([\w$]+)\s*;', text):
        yield match[2], " ".join(match[1].split())
    for match in DECL.finditer(text):
        line = " ".join(match[1].split())
        if "(" in ASM.sub("", line):
            alias = ASM.search(line)
            pointer = re.fullmatch(r"(.+?)\(\s*\*\s*(\w+)(\[\w*\])?\s*\)\s*(\(.*\))",
                                   ASM.sub("", line).strip())
            if pointer:
                kind = pointer[1] + "(*" + (pointer[3] or "") + ")" + pointer[4]
                yield alias[1] if alias else pointer[2], kind
            continue
        base = ""
        for part in line.split(","):
            alias = ASM.search(part)
            part = ASM.sub("", part).strip()
            item = NAME.search(part)
            if not item:
                break
            prefix = part[:item.start()].strip()
            if not base:
                base = prefix.rstrip("* ")
                kind = prefix
            else:
                kind = (base + " " + prefix).strip()
            if kind:
                yield alias[1] if alias else item[1], kind + item[2]


def layout(kind, records):
    base, _, tail = kind.partition("[")
    base = re.sub(r"\b(const|volatile|signed|unsigned)\b", "", base).strip() or "int"
    if kind.startswith("struct ") and "{" in kind and kind.endswith("*"):
        return 4, 4
    if kind.startswith("struct ") and "{" in kind:
        return records_in("typedef " + kind + " Anonymous;").get("Anonymous")
    if "*" in base:
        size = alignment = 4
    elif base in WIDTH:
        size = alignment = WIDTH[base]
    elif base in records:
        size, alignment = records[base]
    else:
        return None
    if tail:
        for dim in re.findall(r"\[([^\]]*)\]", "[" + tail):
            if not re.fullmatch(r"(?:[1-9][0-9]*|0[xX][0-9a-fA-F]+)", dim.strip()):
                return None
            size *= int(dim, 0)
    return size, alignment


def records_in(text):
    records = {}
    for base, name in re.findall(r"\btypedef\s+([\w ]+?)\s+(\w+)\s*;", text):
        if info := layout(base, records):
            records[name] = info
    for body, name in RECORD.findall(text):
        size, align = 0, 1
        for member in body.strip().rstrip(";").split(";"):
            field = NAME.search(member.strip())
            if not field:
                break
            kind = member.strip()[:field.start()].strip() + field[2]
            info = layout(kind, records)
            if not info or "," in member or "(" in member or ":" in member:
                break
            width, a = info
            size = (size + a - 1) // a * a + width
            align = max(align, a)
        else:
            records[name] = ((size + align - 1) // align * align, align)
    return records


def evidence(text):
    text = COMMENTS.sub(" ", text)
    aliases = dict(re.findall(r"(?m)^\s*#\s*define\s+(\w+)\s+([\w$]+)[ \t]*$", text))
    records = records_in(text)
    structs = {name for _, name in RECORD.findall(text)}
    result = {}
    for name, kind in declarations(text):
        info = layout(kind, records)
        result[aliases.get(name, name)] = kind, info[0] if info else None, (
            "[" in kind or kind.endswith("}") or kind.strip() in structs)
    return result


class Program:
    def __init__(self, version, name, sections, data, base=0):
        self.key = version, name
        self.sections = sections
        self.data = data
        self.base = base
        self.starts = {a for _, a, _ in sections}
        self.named = set()
        self.symbols = {}
        self.evidence = defaultdict(set)
        self.sizes = defaultdict(set)
        self.arrays = set()
        self.fixed = {}
        self.links = defaultdict(set)
        self.targets = {}
        self.imports = {}
        self.code = {}

    def contains(self, at):
        return any(a <= at < b for _, a, b in self.sections)

    def mark(self, at, identity=None):
        if self.contains(at):
            self.starts.add(at)
            self.named.add(at)
            if identity:
                self.links[identity].add(at)

    def declare(self, at, source, name, decl):
        if not self.contains(at):
            return
        self.mark(at, ("source", source, name))
        if decl:
            kind, size, aggregate = decl
            self.evidence[at].add((name, source, kind))
            if size:
                self.sizes[at].add(size)
                if aggregate:
                    self.arrays.add(at)

    def content(self, a, b):
        return self.data[a - self.base:b - self.base]

    def split(self):
        self.blocks = {}
        for _, start, end in self.sections:
            points = sorted(a for a in self.starts if start <= a < end) + [end]
            cuts = []
            taken = start
            for a, b in pairwise(points):
                if a < taken:
                    continue
                cuts.append(a)
                widths = self.sizes.get(a, ())
                size = self.fixed.get(a) or (next(iter(widths)) if len(widths) == 1 else 0)
                stop = a + size
                if size and stop <= end:
                    if a in self.arrays or a in self.fixed:
                        taken = stop
                    if a in self.fixed or taken > b or (stop <= b and not any(self.content(stop, b))):
                        cuts.append(stop)
                        continue
                value = self.content(a, b)
                string = re.match(rb"[\x20-\x7e\t\r\n]+\0", value)
                char_array = any(re.fullmatch(r"(?:const )?char\s*\[\]", entry[2])
                                 for entry in self.evidence.get(a, ()))
                if string and not size and (char_array or string.end() >= 3):
                    cuts.append(a + string.end())
            self.blocks.update(pairwise(sorted(set(cuts + [end]))))


def read_boot(version):
    name = BOOT[version]
    path = carry.BOOT if version == "pal" else ROOT / "baserom" / name
    report, symbols = boot_symbols.read_boot(path)
    metadata = (CONFIG / "versions" / version / "programs.tsv").read_text()
    digest, = [line.split("\t")[-1] for line in metadata.splitlines() if line.startswith("boot\t-\t")]
    if hashlib.sha1(path.read_bytes()).hexdigest() != digest:
        raise ValueError(f"{name}: boot hash mismatch")
    parts = [(s["name"], int(s["virtual_address"], 16), s["size"])
             for s in report["sections"] if s["name"] in SECTIONS]
    load, = [s for s in report["programs"] if s["type"] == 1]
    base = int(load["virtual_address"], 16) - load["file_offset"]
    program = Program(version, name, [(n, a, a + size) for n, a, size in parts],
                      path.read_bytes(), base)
    for symbol in symbols:
        program.symbols[symbol.name] = symbol.address
        program.mark(symbol.address, ("boot", symbol.name))
    addresses = {int(r["usa_address"], 16): int(r["pal_address"], 16)
                 for r in carry.rows(carry.CONFIG / "boot/addresses.tsv")}
    names = pal_boot_gate.symbols()
    for raw, value in names.items():
        target = value if version == "us" else addresses.get(value, -1)
        program.symbols.setdefault(raw, target)
        program.mark(target, ("boot", raw))
    for row in carry.rows(carry.CONFIG / "boot/bodies.tsv"):
        source = row["source"]
        if version == "pal" and (variant := pal_boot_gate.variant(row)):
            source = variant.relative_to(ROOT).as_posix()
        if not source:
            continue
        for raw, decl in evidence((ROOT / source).read_text(encoding="utf-8")).items():
            at = program.symbols.get(raw)
            if at is None and re.search(r"_[0-9a-fA-F]{6,8}$", raw):
                at = int(raw.split("_")[-1], 16)
                if version == "pal" and not raw.startswith("D_PAL_"):
                    at = addresses.get(at)
            if at is not None:
                program.declare(at, source, raw, decl)
    for a, b in addresses.items():
        program.mark(a if version == "us" else b, ("boot address", a))
    return program


def grouped(path):
    groups = defaultdict(list)
    for row in carry.rows(path):
        groups[row["module"]].append(row)
    return groups


def local_names():
    result = defaultdict(dict)
    for row in carry.rows(LEVELS / "cxx_runtime.tsv"):
        for key, value in row.items():
            if value.startswith("0x"):
                result[row["module"]][key] = int(value, 0)
    for table, entries in (
        ("frame_registrations", {"module_frame_table": "table", "module_frame_object": "record"}),
        ("exception_handlers", {"__terminate_handler": "terminate_slot",
                                "__unexpected_handler": "unexpected_slot"}),
    ):
        for row in carry.rows(LEVELS / (table + ".tsv")):
            for name, field in entries.items():
                result[row["module"]][name] = int(row[field], 0)
    return result


def translate_base(base, sites, original, fields, translate):
    # As in pal_level_gate.translate, translate the referenced field, then
    # subtract the same addend. A run need not contain the symbol's base.
    bases = set()
    for offset, _, _ in sites:
        if original + offset in fields:
            target = fields[original + offset][1]
            bases.add(translate(target) - (target - base))
    if len(bases) > 1:
        raise ValueError("inconsistent PAL addends")
    return bases.pop() if bases else translate(base)


def check_sites(data, at, sites, base, packed):
    lows = {at + offset: value for offset, kind, value in sites if kind == 6}
    for offset, kind, addend in sites:
        site = at + offset
        fix = packed.get(site)
        if fix is None or fix.kind != {2: 3, 5: 1, 6: 0}[kind]:
            raise ValueError(f"missing local relocation at {site:#x}")
        if kind == 5 and fix.low_site in lows:
            total = base + (addend << 16) + lows[fix.low_site]
            if int.from_bytes(data[site:site+2], "little") != ((total + 32768) >> 16) & 65535:
                raise ValueError(f"wrong high relocation at {site:#x} for {base:#x}")
        if kind == 6 and int.from_bytes(data[site:site+2], "little") != (base + addend) & 65535:
            raise ValueError(f"wrong low relocation at {site:#x} for {base:#x}")


def modules(objects, boots):
    pins = {r["source"]: r for r in carry.rows(LEVELS / "body_sources.tsv")}
    profile = json.loads((LEVELS / "compiler_trial.json").read_text())
    alts = profile["object_sha256_alternates"]

    @lru_cache(maxsize=18000)
    def info(source):
        code, refs, pools = object_info(source, objects, pins, alts)
        return evidence(code), refs, pools

    addresses = pal_level_gate.address_tables()
    aliases = {(r["module"], r["caller_source"], r["symbol"]): int(r["local_symbol"].split("_")[-1], 16)
               for r in carry.rows(LEVELS / "local_c_data.tsv")}
    bindings = {(r["module"], r["source"], r["symbol"]): int(r["offset"], 0)
                for r in carry.rows(carry.LEVELS / "bindings.tsv")}
    runtime = local_names()
    switches = grouped(LEVELS / "switch_tables.tsv")
    versions = {v: carry.modules(v) for v in BOOT}
    bodies = {v: grouped(folder / "bodies.tsv") for v, folder in
              (("us", LEVELS), ("pal", carry.LEVELS))}
    for v, hashes in versions.items():
        if set(hashes) != set(BOUNDS) | {"LEVEL_21.REL"}:
            raise ValueError(f"{v}: module inventory changed")
    copies = {}
    for name in [*BOUNDS, "LEVEL_21.REL"]:
        translate = addresses[name]
        parents = {int(r["offset"], 0): r["source"] for r in bodies["us"][name]}
        for version in BOOT:
            pal = version == "pal"
            data = carry.read_module(version, name, versions[version][name])
            h = rel.HEADER.unpack_from(data)
            masked, fields = carry.fields(data)
            packed = {f.site: f for f in rel.iter_packed_relocations(data, h[13], h[1])}
            names = min(rel.SYMBOL.unpack_from(data, h[3] + i * rel.SYMBOL.size)[0]
                        for i in range(h[4]))
            end = bss_start(data, names, fields)
            start = carry.code_end_from_relocations(data)
            p = Program(version, name, [(".data", start, end)], data[:end])
            imports, exports = pal_level_gate.gate.module_symbols(data)
            p.symbols.update(exports)
            for raw, offset in exports.items():
                p.mark(offset, ("export", raw))
            for field, (kind, target) in fields.items():
                if field >= start and kind == 3:
                    p.targets[field] = target
                    if start <= target < names:
                        p.mark(field)
                        p.starts.add(field + 4)
                    p.mark(target)
            for i in range(h[2]):
                field, kind, index, addend = rel.unpack_relocation(data, h[1] + i * rel.RELOCATION.size)
                if field >= start and kind == 2:
                    pos = rel.SYMBOL.unpack_from(data, h[3] + index * rel.SYMBOL.size)[0]
                    p.imports[field] = data[pos:data.index(b"\0", pos)], addend
                    p.mark(field)
                    p.starts.add(field + 4)
            for r in carry.rows((carry.LEVELS if pal else LEVELS) / "absolute_symbols.tsv"):
                if r["module"] == name:
                    a = int(r["object"], 0)
                    if pal:
                        a = bindings[name, r["source"], r["symbol"].removesuffix("_size")]
                    p.mark(a)
                    p.fixed[a] = int(r["value"], 0)
                    p.links["pal", name, int(r["object"], 0)].add(a)
            if not pal:
                usa_fields = fields
                for r in switches[name]:
                    a = int(r["table_start"], 0)
                    p.mark(a)
                    p.fixed[a] = int(r["table_size"])
            # The original standalone witnesses are also covered by bodies.tsv,
            # under other source names. Preserve both sets of declarations.
            if not pal and name == "FRONTEND.REL":
                witness = profile["frontend_accepted"]
                source = witness["source"]
                for raw, decl in evidence((ROOT / source).read_text()).items():
                    value = witness["linker_symbols"].get(raw, -1)
                    if raw in imports:
                        boot = boots[version]
                        boot.declare(boot.symbols.get(raw, -1), source, raw, decl)
                    else:
                        p.declare(value, source, raw, decl)
            elif not pal:
                witness = profile["additional_accepted"]
                source = witness["source"]
                decls = evidence((ROOT / source).read_text())
                for raw, site in (("level_data_a", 12), ("level_data_b", 4)):
                    value = fields[witness["placements"][name] + site][1]
                    p.declare(value, source, raw, decls[raw])
            for row in bodies[version][name]:
                source, at, size = row["source"], int(row["offset"], 0), int(row["size"])
                original = int(row.get("us_offset") or "0", 0) if pal else at
                parent = parents.get(original)
                decls, refs, pools = info(source)
                shape = hashlib.sha256(masked[at:at + size]).digest()
                p.code[at] = size, shape
                if pools:
                    places = [fields[at + i][1] for i in pools if at + i in fields]
                    if places:
                        a = min(places)
                        p.mark(a, ("pool", source))
                        p.fixed.setdefault(a, max(pools.values()))
                for raw, sites in refs.items():
                    decl = decls.get(raw)
                    if raw in imports:
                        boot = boots[version]
                        boot.declare(boot.symbols.get(raw, -1), source, raw, decl)
                        continue
                    match = link.ADDRESS_IN_NAME.fullmatch(raw)
                    if raw in exports:
                        base = exports[raw]
                    elif pal and (name, source, raw) in bindings:
                        base = bindings[name, source, raw]
                    elif pal and (local := pal_level_gate.PAL_NAME.fullmatch(raw)):
                        base = int(local[2], 16)
                    elif match or raw in runtime[name]:
                        base = aliases.get((name, parent, raw),
                                           int(match[1], 16) if match else runtime[name][raw])
                        if pal:
                            base = (translate_base(base, sites, original, usa_fields, translate)
                                    if parent == source else translate(base))
                    else:
                        continue
                    if start <= base < names:
                        check_sites(data, at, sites, base, packed)
                        p.declare(base, source, raw, decl)
                        if p.contains(base):
                            if parent:
                                p.links["body", name, original, raw].add(base)
                            for i, kind, _ in sites:
                                p.links["twin", shape, i, kind].add(base)
            if not pal:
                us = p
            else:
                for a in sorted(us.starts):
                    try:
                        b = translate(a)
                    except ValueError:
                        continue
                    if p.contains(b):
                        us.links["pal", name, a].add(a)
                        p.starts.add(b)
                        p.links["pal", name, a].add(b)
            print(version, name, f"BSS {end:#x}..{names:#x}, names to {h[1]:#x}", flush=True)
            if name == "LEVEL_15.REL":
                copies[version] = p, fields
            if name == "LEVEL_21.REL":
                # The code and fixups agree, but the two modules have separate
                # sources and differ in data. Use the common refinement.
                owner, original_fields = copies[version]
                if (owner.sections != p.sections or data[:start] != owner.data[:start]
                        or original_fields != fields):
                    raise ValueError("LEVEL_21 no longer shares LEVEL_15's layout")
                owner.named.update(p.named)
                owner.starts.update(p.starts)
                for attr in ("links", "evidence", "sizes"):
                    for key, values in getattr(p, attr).items():
                        getattr(owner, attr)[key].update(values)
                owner.arrays.update(p.arrays)
                owner.fixed.update(p.fixed)
                p.split()
                owner.starts.update(p.blocks)
            else:
                yield p


class Groups:
    """Disjoint sets of placements. No set can contain a program twice."""
    def __init__(self):
        self.parent = {}
        self.members = {}
        self.conflicts = Counter()
        self.rejected = set()
        self.tables = {}

    def find(self, key):
        if key not in self.parent:
            return key
        self.parent[key] = self.find(self.parent[key])
        return self.parent[key]

    def join(self, left, right, reason):
        a, b = self.find(left), self.find(right)
        if a == b:
            return
        x, y = self.members.get(a, {a[0]}), self.members.get(b, {b[0]})
        if x & y:
            self.conflicts[reason] += 1
            return
        if len(x) < len(y):
            a, b, x, y = b, a, y, x
        self.parent[b] = a
        x.update(y)
        self.members[a] = x
        self.members.pop(b, None)


def subsequence(left, right):
    """Longest common subsequence as index pairs (sparse repeated-key LIS)."""
    positions = defaultdict(list)
    for j, key in enumerate(right):
        positions[key].append(j)
    ends, paths = [], []
    for i, key in enumerate(left):
        for j in reversed(positions.get(key, ())):
            n = bisect_left(ends, j)
            node = (i, j, paths[n - 1] if n else None)
            if n == len(ends):
                ends.append(j)
                paths.append(node)
            elif ends[n] != j:
                ends[n], paths[n] = j, node
    result = []
    tail = paths[-1] if paths else None
    while tail:
        i, j, tail = tail
        result.append((i, j))
    return result[::-1]


class Section:
    """A section indexed by block, with local pointers separate from their bytes."""
    def __init__(self, p, start, end):
        self.p = p
        self.points = [a for a in p.blocks if start <= a < end] + [end]
        self.places = [(p.key, a) for a in self.points[:-1]]
        self.sites = sorted(p.targets.keys() | p.imports.keys())
        code = sorted(p.code)
        self.kinds = {}
        for site in self.sites:
            if site in p.imports:
                kind = ("import", *p.imports[site])
            else:
                target = p.targets[site]
                if target >= end:
                    kind = ("bss",)
                elif target >= start:
                    kind = ("data",)
                else:
                    i = bisect_right(code, target) - 1
                    kind = ("unknown", p.key, target)
                    if i >= 0:
                        size, shape = p.code[code[i]]
                        if target - code[i] < size:
                            kind = ("code", shape, target - code[i])
            self.kinds[site] = kind
        self.keys = [self.signature(a, b) for a, b in pairwise(self.points)]
        self.counts = Counter(self.keys)
        self.strong = [len(raw) >= 8 and bool(sites or any(raw)) for raw, sites in self.keys]
        # Code and BSS targets participate in the alias check, but never
        # receive data labels. Equal code shapes can occur at several addresses.
        self.refs = [[(p.key, p.targets[a + offset]) for offset, kind in sites
                      if kind[0] in ("data", "bss", "code")]
                     for (_, a), (_, sites) in zip(self.places, self.keys)]

    def signature(self, a, b):
        lo, hi = bisect_left(self.sites, a), bisect_left(self.sites, b)
        raw = self.p.content(a, b)
        if lo == hi:
            return raw, ()
        masked = bytearray(raw)
        sites = []
        for site in self.sites[lo:hi]:
            if site + 4 > b:
                # A partial field cannot be compared as a pointer.
                return raw, ((site - a, ("partial", self.p.key)),)
            masked[site-a:site-a+4] = bytes(4)
            sites.append((site - a, self.kinds[site]))
        return bytes(masked), tuple(sites)


def unite(groups, x, y, pairs, reason):
    """Check the whole proposal, including aliases among its targets, before joining."""
    edges = []
    for i, j in pairs:
        edges.append((x.places[i], y.places[j]))
    # A target can itself be a table. Traverse equal signatures before
    # committing any edge, including through cycles and repeated pointers.
    seen = set()
    pending = Groups()
    for left, right in edges:
        if (left, right) in seen:
            continue
        seen.add((left, right))
        a, b = groups.find(left), groups.find(right)
        if (a != b or (reason == "target" and len(seen) == 1)) and left in groups.tables and right in groups.tables:
            key, refs = groups.tables[left]
            other, targets = groups.tables[right]
            if key == other:
                edges.extend(zip(refs, targets, strict=True))
        if a == b:
            continue
        for key in (a, b):
            if key not in pending.members and key not in pending.parent:
                pending.members[key] = groups.members.get(key, {key[0]}).copy()
        pending.join(a, b, reason)
        if pending.conflicts:
            proposal = reason, left, right
            if proposal not in groups.rejected:
                groups.rejected.add(proposal)
                groups.conflicts[reason] += 1
            return False
    for left, right in edges:
        groups.join(left, right, reason)
    return True


def carry_cut(section, cut, cuts):
    base = section.points[bisect_right(section.points, cut) - 1]
    if (cut != base and base not in section.p.fixed and base not in section.p.arrays
            and not any(cut-d in section.kinds for d in (1, 2, 3))):
        cuts[section.p].add(cut)


def refine(x, y, i, j, cuts, stop_x, stop_y):
    """Carry interior boundaries across an equal span starting at a shared object."""
    a, b = x.points[i], y.points[j]
    u, v = i + 1, j + 1
    while u <= stop_x and v <= stop_y:
        m, n = x.points[u] - a, y.points[v] - b
        if m == n:
            if x.signature(a, a+m) != y.signature(b, b+n):
                return
            for src, dst, first, last, delta in ((x, y, i, u, b-a), (y, x, j, v, a-b)):
                for at in src.points[first+1:last]:
                    carry_cut(dst, at + delta, cuts)
            return
        if m < n:
            u += 1
        else:
            v += 1


def keyed_records(groups, x, y, a, b, c, d):
    """A run of distinct keys alternating with data pointers has an 8-byte stride.

    Keep both field boundaries. Compare complete records in order and require
    corroboration from another record or the independently shared target.
    """
    def records(s, start, stop):
        rows = {}
        for i in range(max(0, start), stop-1):
            raw, sites = s.keys[i]
            if (len(raw) == 4 and not sites and any(raw)
                    and s.keys[i+1][1] == ((0, ("data",)),) and len(s.keys[i+1][0]) == 4):
                rows[i] = raw
        counts = Counter(rows.values())
        return [(i, key) for i, key in rows.items() if counts[key] == 1 and
                sum(h in rows for h in (i-4, i-2, i+2, i+4)) >= 2]

    u, v = records(x, a, c), records(y, b, d)
    matches = subsequence([key for _, key in u], [key for _, key in v])
    if len(matches) < 3:
        return
    points = [(u[i][0], v[j][0]) for i, j in matches]
    for k, (i, j) in enumerate(points):
        if (groups.find(x.refs[i+1][0]) == groups.find(y.refs[j+1][0]) or
                any(0 <= k+h < len(points) and points[k+h] == (i+2*h, j+2*h) for h in (-1, 1))):
            unite(groups, x, y, [(i, j), (i+1, j+1)], "record")


def pointer_runs(groups, x, y, a, b, c, d):
    """Recognise split tables by the order of their already shared pointees.

    A relocation can cut each record into two short fields. Require distinct
    matching targets on both sides and an exact intervening layout. Leave
    isolated pointer words and the two outer records to the normal gap test.
    """
    def records(section, start, stop):
        return {i: groups.find(section.refs[i][0]) for i in range(start+1, stop)
                if len(section.refs[i]) == 1 and len(section.keys[i][0]) == 4}

    u, v = records(x, a, c), records(y, b, d)
    if min(len(u), len(v)) < 3:
        return
    nx, ny = Counter(u.values()), Counter(v.values())
    positions = {key: j for j, key in v.items() if nx[key] == ny[key] == 1}
    points = [(i, positions[key]) for i, key in u.items() if key in positions]
    for (i, j), (k, l), (m, n) in zip(points, points[1:], points[2:]):
        if k-i == l-j and m-k == n-l and x.keys[i:m+1] == y.keys[j:n+1]:
            unite(groups, x, y, zip(range(i+1, m), range(j+1, n)), "table")


def propagate(groups, sections):
    """Compare shared tables even when their order differs between programs."""
    groups.tables = {s.places[i]: (s.keys[i], refs) for s in sections
                     for i, refs in enumerate(s.refs) if refs}
    tables = defaultdict(list)
    for section in sections:
        for i, refs in enumerate(section.refs):
            if not refs:
                continue
            key = groups.find(section.places[i]), section.keys[i]
            choices = tables[key]
            for other, j in choices:
                if unite(groups, section, other, [(i, j)], "target"):
                    break
            else:
                choices.append((section, i))


def align(groups, x, y, cuts):
    anchors = [(i, y.index[key]) for key, i in x.index.items() if key in y.index]
    if any(j >= n for (_, j), (_, n) in pairwise(anchors)):
        anchors = subsequence(x.index, y.index)
    # Ignore crossing anchors for order only. They retain their identities and
    # the same conflict checks as any other placement.
    for (a, b), (c, d) in pairwise([(-1, -1), *anchors, (len(x.keys), len(y.keys))]):
        if a >= 0 and len(x.keys[a][0]) != len(y.keys[b][0]):
            refine(x, y, a, b, cuts, c, d)
            # A shared object can end at a different alignment boundary.
            # Keep its identical nonzero prefix if the rest is only padding.
            for src, dst, i, j in ((x, y, a, b), (y, x, b, a)):
                raw, sites = src.keys[i]
                larger, other_sites = dst.keys[j]
                if (len(raw) < len(larger) and any(raw) and sites == other_sites
                        and larger.startswith(raw) and not any(larger[len(raw):])):
                    carry_cut(dst, dst.points[j] + len(raw), cuts)
        if c == a + 1 or d == b + 1:
            continue
        bounded = a >= 0 and c < len(x.keys)
        xs, ys = x.keys[a+1:c], y.keys[b+1:d]
        if bounded and xs == ys:
            if unite(groups, x, y, zip(range(a+1, c), range(b+1, d)), "gap"):
                continue
        if bounded and min(len(xs), len(ys)) >= 3:
            keyed_records(groups, x, y, a, b, c, d)
            pointer_runs(groups, x, y, a, b, c, d)
        if bounded and len(xs[0][0]) != len(ys[0][0]):
            refine(x, y, a+1, b+1, cuts, c, d)
        matches = subsequence(xs, ys)
        for k, (s, t) in enumerate(matches):
            i, j = a+1+s, b+1+t
            if not x.strong[i]:
                continue
            if not bounded:
                # Open ends (including boot vs module) need distinctive
                # consecutive content. A single repeated constant cannot seed a run.
                key = x.keys[i]
                if not (x.counts[key] == y.counts[key] == 1 and any(key[0])):
                    continue
                if not any(0 <= k+h < len(matches) and matches[k+h] == (s+h, t+h)
                           and x.strong[i+h] and any(x.keys[i+h][0]) for h in (-1, 1)):
                    continue
            unite(groups, x, y, [(i, j)], "ordered")


def share(groups, programs):
    while True:
        before = len(groups.parent)
        sections = [Section(p, a, b) for p in programs for _, a, b in p.sections]
        propagate(groups, sections)
        # All pairs use the same snapshot of anchor order in this pass.
        # Every proposal still checks live group membership before merging.
        for s in sections:
            s.index = {groups.find(k): i for i, k in enumerate(s.places)}
        pairs = []
        for i, x in enumerate(sections):
            for j, y in enumerate(sections[:i]):
                if x.p.key == y.p.key:
                    continue
                mixed = x.p.key[0] != y.p.key[0] and x.p.key[1] != y.p.key[1]
                pairs.append((mixed, -len(x.index.keys() & y.index.keys()), i, j))
        cuts = defaultdict(set)
        for _, _, i, j in sorted(pairs):
            align(groups, sections[i], sections[j], cuts)
        for p, extra in cuts.items():
            p.blocks = {a: b for _, start, end in p.sections for a, b in pairwise(
                sorted(k for k in p.blocks.keys() | extra if start <= k < end) + [end])}
        if not cuts and before == len(groups.parent):
            return


def label(key):
    (v, name), at = key
    tag = "PAL_" if v == "pal" else ""
    if name.endswith(".REL"):
        tag += "FE_" if name == "FRONTEND.REL" else f"L{name[6:8]}_"
    return f"D_{tag}{at:08X}"


def identify(programs):
    groups = Groups()
    for kinds in ({"pal", "boot address"}, {"boot", "source", "export", "pool", "body"}, {"twin"}):
        candidates = defaultdict(list)
        ambiguous = set()
        for p in programs:
            for key, offsets in p.links.items():
                if key[0] not in kinds:
                    continue
                places = offsets & p.blocks.keys()
                if len(places) > 1:
                    ambiguous.add(key)
                elif places:
                    candidates[key].append((p.key, next(iter(places))))
        groups.conflicts["ambiguous"] += len(ambiguous)
        for key, points in candidates.items():
            if key not in ambiguous:
                for point in points[1:]:
                    groups.join(points[0], point, key[0])
    share(groups, programs)
    print("Conflicts", dict(groups.conflicts))

    def priority(p):
        version, name = p.key
        return version == "pal", name in BOOT.values(), name == "FRONTEND.REL", name

    labels = {}
    for p in sorted(programs, key=priority):
        for a in p.blocks:
            key = p.key, a
            labels.setdefault(groups.find(key), label(key))
    return {(p.key, a): labels[groups.find((p.key, a))] for p in programs for a in p.blocks}


def generate(objects):
    boots = {v: read_boot(v) for v in BOOT}
    programs = [*boots.values(), *modules(objects, boots)]
    by_key = {p.key: p for p in programs}
    for p in programs:
        p.split()
    labels = identify(programs)
    outputs = {}
    for v in BOOT:
        for path, scope in tables(v):
            lines = [HEADER]
            for name, sections in scope.items():
                p = by_key[v, name]
                if p.sections != sections:
                    raise ValueError(f"{p.key}: data boundaries changed")
                known = set(p.evidence) | set(p.symbols.values())
                unnamed = sum(b - a for a, b in p.blocks.items() if a not in known)
                unknown = sum(b - a for a, b in p.blocks.items() if a not in p.named)
                print(v, name, "blocks", len(p.blocks), "unnamed bytes", unnamed, "unreferenced", unknown,
                      "declarations", sum(map(len, p.evidence.values())))
                for a, b in p.blocks.items():
                    lines.append(f"{name}\t0x{a:08X}\t{b-a}\t{labels[p.key, a]}")
                output = ROOT / "build/data/places" / v / (name + ".json")
                facts = {f"0x{a:08X}": sorted(values) for a, values in sorted(p.evidence.items())}
                outputs[output] = json.dumps({"sections": sections, "evidence": facts}, indent=1) + "\n"
            validate(lines, scope)
            outputs[path] = "\n".join(lines) + "\n"
    counts = Counter(labels.values())
    print("Distinct labels before joins", len(counts), "by programs", sorted(Counter(counts.values()).items()))
    outputs.update(reviewed_tables(outputs))
    for path, content in outputs.items():
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(content, encoding="utf-8", newline="\n")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--objects", type=Path, help="working directory of the level gates")
    mode.add_argument("--check", action="store_true", help="check public tables without the discs")
    mode.add_argument("--join", action="store_true", help="apply cuts and joins to public tables")
    args = parser.parse_args()
    if args.check or args.join:
        for path, text in reviewed_tables().items():
            if args.join:
                path.write_text(text, encoding="utf-8", newline="\n")
            elif path.read_text(encoding="utf-8") != text:
                raise ValueError(f"{path}: stale data joins, run --join")
        print("All data sections covered exactly once.")
    else:
        generate(args.objects)


if __name__ == "__main__":
    main()
