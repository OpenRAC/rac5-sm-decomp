#!/usr/bin/env python3
"""Compile the shared and European sources and link every European placement."""
import bisect
import json
import re
from collections import defaultdict
from dataclasses import replace
from pathlib import Path

import carry
import level_c_gate as gate
from level_body_link import ADDRESS_IN_NAME
from level_switch_tables import SwitchTable, address_from_pair

OUTPUT = carry.ROOT / "build/pal/levels"
# Flag sets that no accepted USA source has with this compiler; docs/build/versions.md says why.
USUAL = ("-fopt-stack", "-g", "-mno-check-zero-division")
REVIEWED_FLAGS = {
    ("prodg2953", (*USUAL, "-fno-sched-interblock")),
    ("prodg2953", (*USUAL, "-fno-rerun-loop-opt")),
}
PAL_NAME = re.compile(r"(?:func|D)_PAL_(L\d\d|FE)_([0-9a-fA-F]{6,8})")


class Addresses:
    def __init__(self, ranges):
        self.ranges = sorted(ranges)
        self.starts = [first for first, _, _ in self.ranges]
        end = -1
        for first, last, destination in self.ranges:
            if first <= end or first > last or destination < 0:
                raise ValueError("invalid address run")
            end = last

    def __call__(self, value):
        if 0 <= value < carry.CODE_START:
            return value
        i = bisect.bisect_right(self.starts, value) - 1
        if i >= 0:
            first, last, destination = self.ranges[i]
            if value <= last:
                return destination + value - first
        raise ValueError(f"unmapped USA address {value:#x}")


def address_tables():
    groups = defaultdict(list)
    for row in carry.rows(carry.LEVELS / "addresses.tsv"):
        groups[row["module"]].append(tuple(int(row[k], 0) for k in
                                          ("us_start", "us_last", "pal_start")))
    return {name: Addresses(group) for name, group in groups.items()}


def bindings(own):
    """Explicit module-local names for European sources shared between modules."""
    result = defaultdict(dict)
    path = carry.LEVELS / "bindings.tsv"
    if not path.exists():
        return result
    valid = {(m, r["source"]) for (m, _), r in own.items()}
    for row in carry.rows(path):
        key = row["module"], row["source"]
        symbol, value = row["symbol"], int(row["offset"], 0)
        if (key not in valid or symbol in result[key] or value < carry.CODE_START
                or not (PAL_NAME.fullmatch(symbol) or ADDRESS_IN_NAME.fullmatch(symbol))):
            raise ValueError(f"invalid PAL binding {row}")
        result[key][symbol] = value
    return result


def placements(usa):
    routes = {r["source"]: r for r in usa}
    index = {(r["module"], r["offset"]): r for r in usa}
    own = {(m, int(r["offset"], 0)): r for m, items in carry.overrides().items() for r in items}
    local = bindings(own)
    groups = defaultdict(list)
    variants, stems = {}, {}
    for raw in carry.rows(carry.LEVELS / "bodies.tsv"):
        name, source = raw["module"], raw["source"]
        at = int(raw["offset"], 0)
        original = index[name, int(raw["us_offset"], 0)] if raw["us_offset"] else None
        if (name, at) in own:
            stem = Path(source).stem.casefold()
            if stems.setdefault(stem, source) != source:
                raise ValueError(f"{source}: PAL object name collision")
            route = own[name, at]["like"] or (original and original["source"])
            if route not in routes:
                raise ValueError(f"{source}: missing USA compiler route")
            variant = dict(routes[route], source=source, route=route)
            if own[name, at].get("flags"):
                flags = tuple(own[name, at]["flags"].split())
                if (variant["profile"], flags) not in REVIEWED_FLAGS:
                    raise ValueError(f"{source}: unreviewed PAL flag set")
                variant["variant_flags"] = flags
            if source in variants and variants[source] != variant:
                raise ValueError(f"{source}: conflicting compiler routes")
            variants[source] = variant
        elif not original or original["source"] != source:
            raise ValueError(f"{source}: missing original placement")
        groups[name].append(dict(module=name, offset=at, size=int(raw["size"]),
                                 source=source, original=original, local=local.get((name, source), {})))
    return groups, list(variants.values())


def variant_sizes(name, source, table, local, addresses):
    """The reviewed size symbols of a European source, with the PAL place of what they measure."""
    entry = table.get((name, source))
    if entry is None:
        return None
    places = {int(ADDRESS_IN_NAME.fullmatch(s)[1], 16): value for s, value in local.items()
              if ADDRESS_IN_NAME.fullmatch(s)}
    return gate.AbsoluteSymbols(tuple(
        replace(e, object=places[e.object] if e.object in places else addresses(e.object))
        for e in entry.entries))


def variant_mapping(row, obj, imports, exports, addresses, calls, data, inherited=None, sizes=None):
    """Keep module-local aliases even when the variant moves their use sites."""
    name = row["module"]
    original = row["original"]
    key = (name, original["source"]) if original else None
    aliases = {symbol: target for group in (calls, data)
               for symbol, target, *_ in group.get(key, ())}
    result = {}
    local = row.get("local", {})
    if set(local) & (imports.keys() | exports.keys()):
        raise ValueError("a PAL local binding cannot override a named module symbol")
    for symbol in gate.undefined_symbols(obj):
        n = symbol["name"]
        if n in imports:
            result[n] = imports[n]
        elif n in exports:
            result[n] = exports[n]
        elif n in local:
            result[n] = local[n]
        elif sizes and n in sizes:
            result[n] = sizes[n]
        elif inherited and n in inherited:
            result[n] = inherited[n]
        elif match := PAL_NAME.fullmatch(n):
            tag = "FE" if name == "FRONTEND.REL" else "L" + name[6:8]
            if match[1] != tag:
                raise ValueError(f"{n} belongs to another module")
            result[n] = int(match[2], 16)
        elif match := ADDRESS_IN_NAME.fullmatch(n):
            result[n] = addresses(aliases.get(n, int(match[1], 16)))
        else:
            raise ValueError(f"{name}: unqualified PAL external {n}")
    if local.keys() - result.keys():
        raise ValueError("unreferenced PAL binding")
    return result


def translate(row, obj, mapping, addresses, fields, imports, exports, absolute):
    """A base plus an addend names the referenced target, which may move separately."""
    result = {}
    targets = defaultdict(set)
    for fix in obj["relocs"]:
        name = obj["symbols"][fix["sym"]]["name"]
        site = row["offset"] + fix["offset"]
        if name in mapping and site in fields:
            target = fields[site][1]
            targets[name].add(addresses(target) - (target - mapping[name]))
    for name, value in mapping.items():
        if name in imports:
            result[name] = imports[name]
        elif name in exports:
            result[name] = exports[name]
        elif name in absolute:
            result[name] = absolute[name]
        elif targets[name]:
            if len(targets[name]) != 1:
                raise ValueError(f"{name}: inconsistent PAL symbol addends")
            result[name], = targets[name]
        else:
            result[name] = addresses(value)
    return result


def pool_for(row, obj, retail, packed, named, end):
    sections = [s for s in obj["sections"] if s["flags"] & 2 and s["size"] and s["name"] != ".text"]
    if not sections:
        return None
    section = sections[0]
    highs = [row["offset"] + f["offset"] for f in obj["relocs"]
             if f["type"] == 5 and obj["symbols"][f["sym"]]["shndx"] == section["index"]]
    # With -fexceptions the assembler can emit unreferenced frame data.
    # It has no dispatch and receives no table credit.
    if (len(sections) == 1 and section["name"] == ".data" and not highs
            and not any(obj["symbols"][f["sym"]]["shndx"] == section["index"]
                        for f in obj["relocs"])):
        return None
    if not highs or any(h not in packed or packed[h].kind != 1 for h in highs):
        raise ValueError("missing PAL switch reference")
    start = min(address_from_pair(retail, h, packed[h].low_site) for h in highs)
    if start < end:
        raise ValueError("PAL switch overlaps code")
    table = SwitchTable(start, section["size"], section["name"])
    gate.verify_switch_table(row, table, obj, retail, packed, named)
    return table


def link_module(name, group, addresses, objects, catalogue, args, retail, sizes):
    known, ends, _, qualified, calls, data, switches = catalogue
    us = carry.read_module("us", name, known[name])
    originals = gate.module_symbols(us)
    fields = carry.fields(us)[1]
    imports, exports = gate.module_symbols(retail)
    end = carry.code_end_from_relocations(retail)
    header = gate.HEADER.unpack_from(retail)
    packed = {f.site: f for f in gate.iter_packed_relocations(retail, header[13], header[1])}
    named = gate.named_sites(retail, header)
    identities = gate.named_import_calls(retail)
    ordinary, linked, pools = [], [], []

    def resolve(row, obj, sha, *_args, **_kwargs):
        original = row["original"]
        checks = {}
        if not original or original["source"] != row["source"]:
            inherited = {}
            if original:
                _, parent, parent_hash = objects[original["source"]]
                values, _ = gate.resolved_body_mapping(
                    original, parent, parent_hash, us, ends[name], *originals, qualified,
                    source_calls=calls, source_data=data)
                # A changed body may still use a qualified local compiler helper.
                for symbol, address in values.items():
                    if symbol not in originals[0] and symbol not in originals[1]:
                        try:
                            inherited[symbol] = addresses(address)
                        except ValueError:
                            # Only a symbol actually referenced by the variant needs a binding.
                            continue
            absolute = {}
            if entry := variant_sizes(name, row["source"], sizes, row["local"], addresses):
                checks[name, row["source"]] = entry
                absolute = gate.qualify_absolute_symbols(entry, row, obj, retail, end, imports, exports)
            mapping = variant_mapping(row, obj, imports, exports, addresses, calls, data, inherited,
                                      absolute)
        else:
            values, _ = gate.resolved_body_mapping(original, obj, sha, us, ends[name], *originals,
                                                   qualified, source_calls=calls, source_data=data)
            key = name, row["source"]
            entry = qualified.get(key)
            absolute = {}
            if isinstance(entry, gate.AbsoluteSymbols):
                translated = gate.AbsoluteSymbols(tuple(replace(e, object=addresses(e.object))
                                                        for e in entry.entries))
                checks[key] = translated
                absolute = gate.qualify_absolute_symbols(translated, row, obj, retail, end, imports, exports)
            mapping = translate(original, obj, values, addresses, fields, imports, exports, absolute)
        gate.check_body_relocations(obj, row, retail, identities.within(row["offset"], row["size"]),
                                    mapping, checks)
        return mapping, {}

    for row in group:
        if any(value >= header[1] for value in row.get("local", {}).values()):
            raise ValueError("PAL binding lies beyond the module payload")
        path, obj, sha = objects[row["source"]]
        original = row["original"]
        shared = original and original["source"] == row["source"]
        table = None
        if not shared or (name, original["offset"]) in switches:
            try:
                table = pool_for(row, obj, retail, packed, named, end)
            except ValueError as error:
                raise ValueError(f"{name} 0x{row['offset']:06X}: {error}") from error
        if original and original["source"] == row["source"]:
            expected = switches.get((name, original["offset"]))
            if bool(table) != bool(expected) or (table and table[1:] != expected[1:]):
                raise ValueError(f"{name}: unexpected table for {row['source']}")
        if not table:
            ordinary.append(row)
            continue
        try:
            mapping, _ = resolve(row, obj, sha)
        except ValueError as error:
            raise ValueError(f"{name} 0x{row['offset']:06X}: {error}") from error
        body, pool = gate.link_level_sections(row, path, mapping, args.linker, [
            (".text", row["offset"], row["size"]), (table.section, table.start, table.size)])
        pools.append((table.start, pool))
        linked.append((row, body, mapping))
    batch, _ = gate.batch_link_level_bodies(name, ordinary, objects, imports, exports, retail,
                                            end, {}, args.linker, args.batch_link_size or 1,
                                            args.jobs, resolver=resolve)
    intervals = pools + [(r["offset"], body) for r, body, _ in linked + batch]
    previous = 0
    for start, body in sorted(intervals):
        if start < previous or body != retail[start:start + len(body)]:
            raise ValueError(f"{name}: overlapping or different linked bytes at {start:#x}")
        previous = start + len(body)
    return intervals


def run(args):
    if args.unpinned_tools or args.refresh_bodies or not 1 <= args.jobs <= 16:
        raise ValueError("PAL requires pinned tools, strict USA hashes and 1..16 jobs")
    if args.batch_link_size and not 2 <= args.batch_link_size <= 25:
        raise ValueError("invalid batch size")
    out = gate.require_private_output(args.pal_output)
    out.mkdir(parents=True, exist_ok=True)
    report = out / "levels.json"
    report.write_text('{"status":"incomplete"}\n', encoding="utf-8")
    gate.OUTPUT = gate.require_private_output(args.link_dir or out / "link")
    if gate.OUTPUT == args.output_dir.resolve():
        raise ValueError("separate compiler and linker directories required")
    with gate.IsoDisc(args.image) as disc:
        target = json.loads((carry.CONFIG / "target.json").read_text(encoding="utf-8"))
        gate.verify_disc(disc, target)
        for name, checksum in carry.modules("pal").items():
            if gate.sha(disc.file_bytes("LVL/" + name)) != checksum:
                raise ValueError(f"{name}: wrong European disc module")
    carry.carry(True)
    profile, _, base, cc, assemblers = gate.checked_tools(args)
    catalogue = gate.body_catalogue(profile)
    known, ends, usa, _, calls, data, _ = catalogue
    groups, variants = placements(usa)
    variant_hashes = {r["source"]: gate.normalized_digest(gate.ROOT / r["source"])
                      for r in variants}
    objects = gate.compile_body_sources(usa, args, cc, assemblers, base, profile)
    gate.check_call_controls(calls, objects)
    gate.check_data_controls(data, objects)

    def original(name):
        return carry.read_module("us", name, known[name])

    for key, bindings in gate.read_call_graphs(gate.LOCAL_CALL_GRAPHS, original, ends,
                                               usa, objects, gate.ROOT).items():
        current = calls.setdefault(key, [])
        if len({c.symbol for c in current + bindings}) != len(current) + len(bindings):
            raise ValueError("conflicting local call bindings")
        current.extend(bindings)
    if variants:
        options = type(args)(**vars(args))
        options.refresh_bodies = True
        options.output_dir = args.output_dir / "pal"
        objects.update(gate.compile_body_sources(variants, options, cc, assemblers, base,
                                                 dict(profile, object_sha256_alternates={})))
    tables = address_tables()
    sizes = gate.read_absolute_symbols(carry.LEVELS / "absolute_symbols.tsv",
                                       [r for group in groups.values() for r in group])
    results = {}
    for name, digest in sorted(carry.modules("pal").items()):
        retail = carry.read_module("pal", name, digest)
        intervals = link_module(name, groups[name], tables[name], objects, catalogue, args, retail,
                                sizes)
        with (out / (name + ".linked")).open("wb") as stream:
            for start, body in sorted(intervals):
                stream.write(gate.WORD.pack(start) + gate.WORD.pack(len(body)) + body)
        results[name] = {"placements": len(groups[name]), "sections": len(intervals),
                         "sha256": gate.digest(out / (name + ".linked"))}
        print(name, results[name], flush=True)
    if variant_hashes != {s: gate.normalized_digest(gate.ROOT / s) for s in variant_hashes}:
        raise ValueError("European sources changed during compilation")
    report.write_text(json.dumps({"status": "linked", "modules": results, "variants": variant_hashes,
                                  "settings": carry.settings(),
                                  "bodies": gate.digest(carry.LEVELS / "bodies.tsv")}, indent=2)
                      + "\n", encoding="utf-8")


if __name__ == "__main__":
    parser = gate.gate_parser()
    parser.description = __doc__
    parser.add_argument("--version", choices=["pal"], required=True)
    parser.add_argument("--pal-output", type=Path, default=OUTPUT)
    run(parser.parse_args())
