"""Validate placement-local calls and data references backed by accepted C."""

from __future__ import annotations

import csv
import hashlib
import re
import struct
from collections import defaultdict
from pathlib import Path
from typing import NamedTuple

from c_source_policy import TOKEN
from level_family_identity import normalized_control
from rel import HEADER, RELOCATION, iter_packed_relocations, unpack_relocation

FORMAT = "# format: rac5-local-c-call-v1"
FIELDS = ["module", "caller_source", "symbol", "reference_module",
          "reference_control", "local_control", "control_call_offset",
          "control_symbol", "reloc_offsets"]
CALL_SYMBOL = re.compile(r"func_([0-9A-Fa-f]{6,8})")
DATA_FORMAT = "# format: rac5-local-c-data-v1"
CONTENT_DATA_FORMAT = "# format: rac5-local-c-data-v2"
ANCHORED_DATA_FORMAT = "# format: rac5-local-c-data-v3"
DATA_FIELDS = ["module", "caller_source", "symbol", "reference_module",
               "reference_control", "local_control", "local_symbol"]
CONTENT_DATA_FIELDS = DATA_FIELDS + ["content_size", "content_sha256"]
ANCHORED_DATA_FIELDS = CONTENT_DATA_FIELDS + ["reference_anchor", "local_anchor"]
ADDRESS_SYMBOL = re.compile(r"(D|func)_([0-9A-Fa-f]{6,8})")


class CallControl(NamedTuple):
    source: str
    symbol: str
    object_site: int
    module_site: int


class CallBinding(NamedTuple):
    symbol: str
    target: int
    sites: tuple[int, ...]
    control: CallControl | None = None


class DataAnchors(NamedTuple):
    reference: str
    local: str


def control_signature(path: Path, anchor: str | None = None) -> tuple[str, list[str]]:
    source = path.read_text(encoding="utf-8")
    tokens = list(TOKEN.finditer(source))
    if anchor and not any(match.lastgroup == "word" and match[0] == anchor for match in tokens):
        raise ValueError("local symbol is not used in its control source")
    def rewrite(match: re.Match) -> str:
        if match.lastgroup == "comment":
            return " "
        if match.lastgroup == "word" and match[0] == anchor:
            return "RAC5_reviewed_data_anchor"
        return match[0]
    uncommented = TOKEN.sub(rewrite, source)
    literals = [match[0] for match in TOKEN.finditer(uncommented) if match.lastgroup == "string"]
    return normalized_control(uncommented.strip()), literals


def placement_indexes(body_rows: list[dict]) -> tuple[dict, dict]:
    by_source = defaultdict(list)
    for row in body_rows:
        by_source[row["module"], row["source"]].append(row)
    unique = {key: rows[0] for key, rows in by_source.items() if len(rows) == 1}
    return by_source, unique


def unique_placements(body_rows: list[dict]) -> dict:
    return placement_indexes(body_rows)[1]


def read_local_calls(path: Path, body_rows: list[dict], root: Path) -> dict:
    placements, controls = placement_indexes(body_rows)
    calls: dict = defaultdict(list)
    seen = set()
    entries = {(row["module"], row["offset"]): row for row in body_rows}
    with path.open(encoding="utf-8", newline="") as file:
        if file.readline().rstrip("\r\n") != FORMAT:
            raise ValueError("unrecognized local C call format")
        reader = csv.DictReader((line for line in file if not line.startswith("#")),
                                delimiter="\t")
        if reader.fieldnames != FIELDS:
            raise ValueError("invalid local C call fields")
        for raw in reader:
            module, caller, symbol = (raw[field] for field in FIELDS[:3])
            reference_module = raw["reference_module"]
            reference_source = raw["reference_control"]
            local_source = raw["local_control"]
            callers = placements.get((module, caller))
            local = controls.get((module, local_source))
            name = CALL_SYMBOL.fullmatch(symbol)
            local_caller_only = not reference_module and not reference_source
            if (not callers or local is None or name is None
                    or local_source == caller or reference_source == caller):
                raise ValueError("invalid local C call placements or symbol")
            if not local_caller_only:
                reference = controls.get((reference_module, reference_source))
                if (reference is None or (reference_module, caller) not in placements
                        or reference["size"] != local["size"]):
                    raise ValueError("invalid local C call placements or symbol")
            key = module, caller, symbol
            if key in seen:
                raise ValueError("duplicate local C call symbol")
            seen.add(key)
            sites = tuple(int(site, 0) for site in raw["reloc_offsets"].split(","))
            caller_size = min(row["size"] for row in callers)
            if (list(sites) != sorted(set(sites))
                    or any(site % 4 or not 0 <= site <= caller_size - 4 for site in sites)):
                raise ValueError("invalid local C call sites")
            control_offset = raw["control_call_offset"]
            local_symbol = raw["control_symbol"]
            binding = None
            if control_offset == "after":
                target = CALL_SYMBOL.fullmatch(local_symbol or "")
                if local_caller_only or module == reference_module or target is None:
                    raise ValueError("invalid adjacent callee control")
                target_address = local["offset"] + local["size"]
                reference_address = reference["offset"] + reference["size"]
                local_entry = entries.get((module, target_address))
                reference_entry = entries.get((reference_module, reference_address))
                if (target_address != int(target[1], 16) or reference_address != int(name[1], 16)
                        or local_entry is None or reference_entry is None
                        or local_entry["source"] != reference_entry["source"]
                        or local_entry["source"] in (caller, local_source, reference_source)
                        or local_entry["size"] != reference_entry["size"]):
                    raise ValueError("adjacent callee does not follow its accepted control")
            elif control_offset:
                site = int(control_offset, 0)
                target = CALL_SYMBOL.fullmatch(local_symbol or "")
                if (target is None or site % 4 or not 0 <= site <= local["size"] - 4
                        or module == reference_module and (local_source != reference_source or local_symbol != symbol)):
                    raise ValueError("invalid accepted caller control site or symbol")
                signature = control_signature(root / local_source, local_symbol)
                if not local_caller_only and control_signature(root / reference_source, symbol) != signature:
                    raise ValueError("accepted caller controls differ")
                target_address = int(target[1], 16)
                binding = CallControl(local_source, local_symbol, site, local["offset"] + site)
            else:
                if (local_caller_only or local_symbol or reference_module == module
                        or int(name[1], 16) != reference["offset"]):
                    raise ValueError("invalid local C callee control")
                if control_signature(root / reference_source) != control_signature(root / local_source):
                    raise ValueError("local C call controls differ")
                target_address = local["offset"]
            calls[module, caller].append(CallBinding(symbol, target_address, sites, binding))
    return dict(calls)


def read_local_data(path: Path, body_rows: list[dict], root: Path) -> dict:
    placements, controls = placement_indexes(body_rows)
    data: dict = defaultdict(list)
    content_groups = defaultdict(dict)
    seen = set()
    with path.open(encoding="utf-8", newline="") as file:
        header = file.readline().rstrip("\r\n")
        fields = {DATA_FORMAT: DATA_FIELDS, CONTENT_DATA_FORMAT: CONTENT_DATA_FIELDS,
                  ANCHORED_DATA_FORMAT: ANCHORED_DATA_FIELDS}.get(header)
        if fields is None:
            raise ValueError("unrecognized local C data format")
        reader = csv.DictReader((line for line in file if not line.startswith("#")),
                                delimiter="\t")
        if reader.fieldnames != fields:
            raise ValueError("invalid local C data fields")
        for raw in reader:
            module, source, symbol, reference_module, reference, local, local_symbol = (
                raw[field] for field in DATA_FIELDS)
            key = module, source, symbol
            name = ADDRESS_SYMBOL.fullmatch(symbol)
            target = ADDRESS_SYMBOL.fullmatch(local_symbol)
            if (key in seen or name is None or target is None or name[1] != target[1]
                    or (module, source) not in placements or (reference_module, source) not in placements):
                raise ValueError("invalid local C data placement, scope or symbol")
            seen.add(key)
            entry = (symbol, int(target[2], 16), reference, local, local_symbol)
            size, digest = raw.get("content_size"), raw.get("content_sha256")
            reference_anchor, local_anchor = raw.get("reference_anchor"), raw.get("local_anchor")
            if size or digest:
                if (name[1] != "D" or reference or local or reference_anchor or local_anchor
                        or not size or not digest
                        or re.fullmatch(r"[0-9a-f]{64}", digest) is None
                        or module == reference_module and symbol != local_symbol):
                    raise ValueError("invalid local C data content proof")
                width = int(size, 0)
                if width <= 0 or width % 4 or int(target[2], 16) % 4:
                    raise ValueError("local C data content proof must cover aligned words")
                content_groups[source, symbol][module] = (reference_module, width, digest)
                data[module, source].append((*entry, (width, digest)))
                continue
            if (reference_module == module or source in (reference, local)
                    or (reference_module, reference) not in controls
                    or (module, local) not in controls):
                raise ValueError("invalid local C data placement, scope or symbol")
            reference_control_symbol, local_control_symbol = symbol, local_symbol
            if reference_anchor or local_anchor:
                anchor = ADDRESS_SYMBOL.fullmatch(reference_anchor or "")
                peer = ADDRESS_SYMBOL.fullmatch(local_anchor or "")
                if anchor is None or peer is None or {name[1], anchor[1], peer[1]} != {"D"}:
                    raise ValueError("invalid local C data anchor symbols")
                reference_distance = int(name[2], 16) - int(anchor[2], 16)
                local_distance = int(target[2], 16) - int(peer[2], 16)
                if not reference_distance or reference_distance != local_distance:
                    raise ValueError("local C data anchor displacement differs")
                reference_control_symbol, local_control_symbol = reference_anchor, local_anchor
                entry = (*entry, DataAnchors(reference_anchor, local_anchor))
            if (control_signature(root / reference, reference_control_symbol)
                    != control_signature(root / local, local_control_symbol)):
                raise ValueError("local C data role differs in accepted controls")
            data[module, source].append(entry)
    for (source, _symbol), group in content_groups.items():
        expected = {module for module, name in placements if name == source}
        if set(group) != expected or len(set(group.values())) != 1:
            raise ValueError("local C content proof must agree at every placement")
    return dict(data)


def named_sites(module: bytes, header: tuple) -> set[int]:
    return {unpack_relocation(module, header[1] + i * RELOCATION.size)[0]
            for i in range(header[2])}


def symbol_relocations(obj: dict, symbol: str) -> list[dict]:
    return [reloc for reloc in obj["relocs"] if obj["symbols"][reloc["sym"]]["name"] == symbol]


def check_data_controls(data: dict, body_objects: dict) -> None:
    controls = set()
    for entries in data.values():
        for symbol, _, reference, local, local_symbol, *evidence in entries:
            if evidence:
                proof, = evidence
                if not isinstance(proof, DataAnchors):
                    continue
                symbol, local_symbol = proof
            controls.update(((reference, symbol), (local, local_symbol)))
    for source, symbol in controls:
        obj = body_objects[source][1]
        if {r["type"] for r in symbol_relocations(obj, symbol)} != {5, 6}:
            raise ValueError("accepted control does not reference its local C data symbol")


def check_call_controls(calls: dict, body_objects: dict) -> None:
    controls = {binding.control for entries in calls.values() for binding in entries if binding.control}
    for source, symbol, site, _ in controls:
        obj = body_objects[source][1]
        uses = symbol_relocations(obj, symbol)
        if not any(r["offset"] == site and r["type"] == 4 and r["addend"] == 0 for r in uses):
            raise ValueError("accepted caller does not reference its reviewed control symbol at the call site")
        if struct.unpack_from("<I", obj["text"], site)[0] != 3 << 26:
            raise ValueError("accepted caller control is not a compiler-generated call")


def apply_local_calls(calls: list, row: dict, obj: dict, module: bytes,
                      mapping: dict[str, int], origin: dict[str, str]) -> None:
    """Check packed call identities before applying targets from placement metadata."""
    header = HEADER.unpack_from(module)
    packed_calls = {fixup.site for fixup in iter_packed_relocations(module, header[13], header[1])
                    if fixup.kind == 2}
    named = named_sites(module, header)
    for symbol, target, sites, control in calls:
        if origin.get(symbol) != "name-address":
            raise ValueError("local C call collides with an import or export, or is unreferenced")
        if control:
            site = control.module_site
            original = struct.unpack_from("<I", module, site)[0]
            if (site not in packed_calls or site in named or original >> 26 != 3
                    or (original & 0x03FFFFFF) * 4 != target):
                raise ValueError("accepted caller control differs from the pinned packed call")
        uses = symbol_relocations(obj, symbol)
        if sorted(reloc["offset"] for reloc in uses) != list(sites) or any(
                reloc["type"] != 4 or reloc["addend"] != 0 for reloc in uses):
            raise ValueError("object relocations do not match reviewed local C calls")
        for site in sites:
            actual = row["offset"] + site
            original = struct.unpack_from("<I", obj["text"], site)[0]
            retail = struct.unpack_from("<I", module, actual)[0]
            if (original != 3 << 26 or actual not in packed_calls or actual in named
                    or retail >> 26 != 3 or (retail & 0x03FFFFFF) * 4 != target):
                raise ValueError("local C call site does not match the pinned packed relocation")
        mapping[symbol] = target
        origin[symbol] = "qualified-local-c-call"


def signed16(value: int) -> int:
    return value - 0x10000 if value & 0x8000 else value


def object_immediate(obj: dict, row: dict, site: int) -> int:
    """Immediate of the compiled instruction at a module site of this placement."""
    return struct.unpack_from("<I", obj["text"], site - row["offset"])[0] & 0xFFFF


def apply_local_data(data: list, row: dict, obj: dict, module: bytes, code_end: int,
                     mapping: dict[str, int], origin: dict[str, str]) -> None:
    """Require object and retail HI/LO sites to agree with an accepted address role."""
    header = HEADER.unpack_from(module)
    packed = {fixup.site: fixup for fixup in iter_packed_relocations(module, header[13], header[1])}
    named = named_sites(module, header)
    for symbol, target, _reference, _local, _local_symbol, *evidence in data:
        if CALL_SYMBOL.fullmatch(symbol):
            valid_target = HEADER.size <= target < code_end and target % 4 == 0
        else:
            valid_target = code_end <= target < header[1]
        if origin.get(symbol) != "name-address" or not valid_target:
            raise ValueError("local C symbol collides or target lies outside its module interval")
        proof = evidence[0] if evidence else None
        if isinstance(proof, DataAnchors):
            anchor = int(ADDRESS_SYMBOL.fullmatch(proof.local)[2], 16)
            if not code_end <= anchor < header[1]:
                raise ValueError("local C data anchor lies outside its module interval")
        elif proof:
            size, digest = proof
            block = module[target:target + size]
            if target + size > header[1] or hashlib.sha256(block).hexdigest() != digest:
                raise ValueError("reviewed local C data content differs")
            hit = module.find(block, code_end, header[1])
            while hit != -1:
                if hit % 4 == 0 and hit != target:
                    raise ValueError("reviewed local C data content is not unique")
                hit = module.find(block, hit + 1, header[1])
        sites = {row["offset"] + r["offset"]: r for r in symbol_relocations(obj, symbol)}
        if {r["type"] for r in sites.values()} != {5, 6}:
            raise ValueError("local C data symbol needs both HI16 and LO16 relocations")
        for site, reloc in sites.items():
            fixup = packed.get(site)
            kind = 1 if reloc["type"] == 5 else 0
            if (reloc["addend"] != 0 or site in named or fixup is None or fixup.kind != kind
                    or (kind == 1 and sites.get(fixup.low_site, {}).get("type") != 6)):
                raise ValueError("local C data sites do not match packed HI/LO relocations")
            # REL objects keep the offset from the symbol (for example a
            # field of a global structure) in the instruction immediates.
            if kind == 1:
                offset = ((object_immediate(obj, row, site) << 16)
                          + signed16(object_immediate(obj, row, fixup.low_site)))
                high = struct.unpack_from("<I", module, site)[0] & 0xFFFF
                if high != ((target + offset + 0x8000) >> 16) & 0xFFFF:
                    raise ValueError("packed HI16 differs from reviewed local C data target")
            else:
                offset = signed16(object_immediate(obj, row, site))
                low = struct.unpack_from("<I", module, site)[0] & 0xFFFF
                if low != (target + offset) & 0xFFFF:
                    raise ValueError("packed LO16 differs from reviewed local C data target")
        mapping[symbol] = target
        origin[symbol] = "qualified-local-c-data"
