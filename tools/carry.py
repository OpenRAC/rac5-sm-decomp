#!/usr/bin/env python3
"""Locate USA sources in the pinned European modules. Only the link gate proves them."""
import argparse
import bisect
import csv
import hashlib
import struct
from collections import defaultdict
from pathlib import Path

import rel
from snr2_assembly import CODE_START, code_end_from_relocations

ROOT = Path(__file__).resolve().parents[1]
CONFIG = ROOT / "config/versions/pal"
BOOT = ROOT / "baserom/pal/SCES_550.19"
LEVELS = CONFIG / "levels"
BODY = "module\toffset\tsize\tsource\tus_offset"
RUN = "module\tus_start\tus_last\tpal_start"


def rows(path):
    with path.open(encoding="utf-8", newline="") as stream:
        yield from csv.DictReader((s for s in stream if not s.startswith("#")), delimiter="\t")


def modules(version):
    return {Path(r["path"]).name: r["sha256"] for r in
            rows(CONFIG.parent / version / "modules.tsv")}


def read_module(version, name, digest):
    data = (ROOT / "baserom" / ("pal" if version == "pal" else "") / "LVL" / name).read_bytes()
    if hashlib.sha256(data).hexdigest() != digest:
        raise ValueError(f"{version} {name}: module hash mismatch")
    return data


def fields(data):
    """Mask only loader fields and recover local targets, including signed lows."""
    h = rel.HEADER.unpack_from(data)
    code = bytearray(data[:h[1]])
    targets = {}
    for fix in rel.iter_packed_relocations(data, h[13], h[1]):
        site = fix.site
        word, = struct.unpack_from("<I", data, site)
        if fix.kind == 1:
            low, = struct.unpack_from("<h", data, fix.low_site)
            targets[site] = (1, ((word << 16) + low) & 0xffffffff)
        elif fix.kind == 2:
            targets[site] = (2, (word & 0x3ffffff) << 2)
        elif fix.kind == 3:
            targets[site] = (3, word)
        mask = (0xffff0000, 0xffff0000, 0xfc000000, 0)[fix.kind]
        struct.pack_into("<I", code, site, word & mask)
    for i in range(h[2]):
        site, kind, _, _ = rel.unpack_relocation(data, h[1] + i * rel.RELOCATION.size)
        mask = {2: 0, 4: 0xfc000000, 5: 0xffff0000, 6: 0xffff0000}[kind]
        struct.pack_into("<I", code, site, struct.unpack_from("<I", data, site)[0] & mask)
    return bytes(code), targets


def locate(us, pal, bodies):
    """Use long anchors first. Short repeats need an adjacent shift."""
    anchors = {}
    shift = 0
    for start, size, _ in bodies:
        if size < 24:
            continue
        needle = us[start:start + size]
        want = start + shift
        if pal[want:want + size] != needle:
            lo, hi = max(CODE_START, want - 0x40000), want + 0x40000
            at = pal.find(needle, lo, hi)
            if at < 0 or at % 4 or pal.find(needle, at + 1, hi) >= 0:
                continue
            shift = at - start
        anchors[start] = shift
    keys = sorted(anchors)
    end = CODE_START
    for start, size, source in bodies:
        index = bisect.bisect_right(keys, start)
        left = anchors[keys[index - 1]] if index else 0
        right = anchors[keys[index]] if index < len(keys) else left
        limit = keys[index] + right if index < len(keys) else len(pal)
        shifts = [left, right]
        if left != right:
            needle = us[start:start + size]
            match = pal.find(needle, end, limit)
            if match >= 0 and match % 4 == 0 and pal.find(needle, match + 1, limit) < 0:
                shifts.append(match - start)
        for delta in dict.fromkeys(shifts):
            at = start + delta
            if end <= at and at + size <= limit and us[start:start + size] == pal[at:at + size]:
                yield start, size, source, at, True
                end = at + size
                break
        else:
            if left == right and end <= start + left and start + left + size <= limit:
                yield start, size, source, start + left, False


def fill(us, pal, old, new, bodies, taken, points):
    """Place the bodies left between two placed ones, where the same short code stands more than once.

    TAKEN holds the placed extents by USA start (a negative key for a European addition).
    The order of the module decides, then the shift of the addresses that the code refers to:
    it is the shift of the closest known address, except where data was added in between.
    """
    placed = sorted(s for s in taken if s >= 0)
    known = sorted(points)
    spans = sorted((at, at + size) for at, size in taken.values())

    def shift(target):
        i = bisect.bisect_left(known, target)
        return {points[k] - k for k in known[max(0, i - 1):i + 1]}

    def cost(start, at, size):
        wrong = 0
        for d in range(0, size, 4):
            if (start + d in old) != (at + d in new):
                return None
            if start + d in old and old[start + d][0] != 3:
                a, b = old[start + d][1], new[at + d][1]
                wrong += b - a not in shift(a)
        return wrong

    groups = defaultdict(list)
    for start, size, _ in bodies:
        if start not in taken:
            groups[bisect.bisect(placed, start)].append((start, size))
    for index, group in sorted(groups.items()):
        low = sum(taken[placed[index - 1]]) if index else CODE_START
        high = taken[placed[index]][0] if index < len(placed) else len(pal)
        free, cursor = [], low
        for first, last in spans[bisect.bisect_left(spans, (low, 0)):]:
            if first >= high:
                break
            free.append((cursor, first))
            cursor = last
        free.append((cursor, high))
        # Best ordered choice so far, by the end of its last body: (left out, wrong shifts, places)
        best = {low: (0, 0, ())}
        for start, size in group:
            needle = us[start:start + size]
            step = {end: (out + 1, wrong, chosen) for end, (out, wrong, chosen) in best.items()}
            for first, last in free:
                at = pal.find(needle, first, last)
                while at >= 0:
                    value = cost(start, at, size) if at % 4 == 0 else None
                    before = [v for end, v in best.items() if end <= at]
                    if value is not None and before:
                        out, wrong, chosen = min(before, key=lambda v: v[:2])
                        choice = out, wrong + value, (*chosen, (start, size, at))
                        if at + size not in step or choice[:2] < step[at + size][:2]:
                            step[at + size] = choice
                    at = pal.find(needle, at + 4 - at % 4, last)
            best = step
        yield from min(best.values(), key=lambda v: v[:2])[2]


def runs(points):
    """Maximal equal shifts among measured points. Never extend past the last point."""
    first = None
    for address, target in sorted(points.items()):
        if first is None or target - address != shift:
            if first is not None:
                yield first, last, first + shift
            first, shift = address, target - address
        last = address
    if first is not None:
        yield first, last, first + shift


def settings():
    return {name: hashlib.sha256((LEVELS / name).read_bytes()).hexdigest()
            for name in ("placements.tsv", "bindings.tsv", "addresses.tsv",
                         "absolute_symbols.tsv") if (LEVELS / name).exists()}


def overrides():
    result = defaultdict(list)
    paths = set()
    for r in rows(LEVELS / "placements.tsv"):
        path = ROOT / r["source"]
        if (not path.resolve().is_relative_to(ROOT / "src/pal/levels")
                or path.suffix not in (".c", ".cc") or not path.is_file()):
            raise ValueError(f"invalid PAL source {path}")
        paths.add(path)
        result[r["module"]].append(r)
    for path in (ROOT / "src/pal/levels").rglob("*"):
        if path.suffix in (".c", ".cc") and path not in paths:
            raise ValueError(f"missing PAL placement for {path}")
    return result


def generate():
    usa = modules("us")
    pal = modules("pal")
    bodies = defaultdict(list)
    for r in rows(ROOT / "config/levels/bodies.tsv"):
        bodies[r["module"]].append((int(r["offset"], 0), int(r["size"], 0), r["source"]))
    own = overrides()
    if set(usa) != set(pal) or set(bodies) != set(pal) or own.keys() - pal.keys():
        raise ValueError("inconsistent module lists")
    output, addresses = [BODY], [RUN]
    for name in sorted(pal):
        us, old = fields(read_module("us", name, usa[name]))
        data = read_module("pal", name, pal[name])
        end = code_end_from_relocations(data)
        eu, new = fields(data)
        sites = sorted(old)
        places, points = {}, {}
        evidence = defaultdict(set)
        sources = {o: s for o, _, s in bodies[name]}

        def place(start, size, at):
            points[start] = at
            places[start] = (at, size, sources[start], start)
            for site in sites[bisect.bisect_left(sites, start):bisect.bisect_left(sites, start + size)]:
                kind, target = old[site]
                other = new.get(at + site - start)
                if other and other[0] == kind:
                    evidence[target].add(other[1])

        fixed = sorted((int(r["offset"], 0), int(r["size"], 0)) for r in own[name])
        for start, size, _, at, same in locate(us, eu[:end], sorted(bodies[name])):
            index = bisect.bisect(fixed, (at, 1 << 30))
            if (index and sum(fixed[index - 1]) > at) or (index < len(fixed) and fixed[index][0] < at + size):
                continue      # a reviewed European placement owns this code
            if same:
                place(start, size, at)
            else:
                points[start] = at
        seen = set()
        for r in own[name]:
            at, size = int(r["offset"], 0), int(r["size"], 0)
            start = int(r["us_offset"], 0) if r["us_offset"] else None
            key = start if start is not None else ~at
            if key in seen or (start is not None and start not in sources):
                raise ValueError(f"{name}: duplicate or unknown counterpart {r}")
            seen.add(key)
            if start is not None:
                points[start] = at
            places[key] = at, size, r["source"], start
        taken = {start: (at, size) for start, (at, size, _, _) in places.items()}
        known = dict(points)
        known.update((t, next(iter(v))) for t, v in evidence.items() if len(v) == 1)
        for start, size, at in list(fill(us, eu[:end], old, new, sorted(bodies[name]), taken, known)):
            place(start, size, at)
        for target, values in evidence.items():
            if len(values) == 1:
                dest = next(iter(values))
                if target in places and places[target][0] != dest:
                    raise ValueError(f"{name}: call disagrees with placement at {target:#x}")
                points[target] = dest
        for first, last, dest in runs(points):
            addresses.append(f"{name}\t0x{first:06X}\t0x{last:06X}\t0x{dest:06X}")
        previous = CODE_START
        for at, size, source, start in sorted(places.values()):
            if at < previous or size <= 0 or (at | size) % 4 or at + size > end:
                raise ValueError(f"{name}: invalid or overlapping placement {source} at {at:#x}")
            previous = at + size
            original = "" if start is None else f"0x{start:06X}"
            output.append(f"{name}\t0x{at:06X}\t{size}\t{source}\t{original}")
    return {"bodies.tsv": output, "addresses.tsv": addresses}


def carry(check):
    for name, lines in generate().items():
        path = LEVELS / name
        contents = "\n".join(lines) + "\n"
        if check:
            if path.read_text(encoding="utf-8") != contents:
                raise ValueError(f"stale {path}")
        else:
            path.write_text(contents, encoding="utf-8", newline="\n")
        print(f"{name}: {len(lines) - 1} rows")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--version", required=True, choices=["pal"])
    parser.add_argument("--check", action="store_true")
    carry(parser.parse_args().check)
