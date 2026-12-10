"""Replay reviewed local callee equivalences against pinned SNR2 modules."""

from __future__ import annotations

import json
import struct
from bisect import bisect_right
from collections import defaultdict
from pathlib import Path

from level_called_boundaries import closed_return_body, relocated_jal_target, transfer
from level_function_inventory import CODE_START, control_flow, relocations
from level_local_symbols import (ADDRESS_SYMBOL, CALL_SYMBOL, CallBinding, CallControl,
                                 check_call_controls, check_data_controls,
                                 control_signature, placement_indexes)
from rel import HEADER, SYMBOL, iter_packed_relocations

WORD = struct.Struct("<I")


class ModuleCode:
    def __init__(self, raw: bytes, end: int) -> None:
        self.raw, self.end = raw, end
        self.relocations, self.pointers = relocations(raw, end)
        self.incoming = defaultdict(list)
        for site, target in control_flow(raw, end)[2]:
            self.incoming[target].append(site)
        self.targets = sorted(self.incoming)
        header = HEADER.unpack_from(raw)
        self.highs = {fix.site: fix.low_site
                      for fix in iter_packed_relocations(raw, header[13], header[1])
                      if fix.kind == 1}
        self.exports = {SYMBOL.unpack_from(raw, header[3] + i * SYMBOL.size)[1]
                        for i in range(header[4])}

    def word(self, site: int) -> int:
        return WORD.unpack_from(self.raw, site)[0]

    def low_target(self, site: int, start: int, end: int) -> tuple[int, int]:
        low = self.highs.get(site)
        if low is None or not start <= low < end or self.relocations.get(low, ())[:2] != ("local", 0):
            raise ValueError("callee HI16 does not have a local low half in its body")
        high_word, low_word = self.word(site), self.word(low)
        if high_word >> 26 != 15 or (high_word >> 16) & 31 != (low_word >> 21) & 31:
            raise ValueError("callee HI16 and LO16 use different registers")
        immediate = low_word & 0xFFFF
        if low_word >> 26 != 13 and immediate >= 0x8000:
            immediate -= 0x10000
        return low - start, ((high_word & 0xFFFF) << 16) + immediate

    def keeps_low_base(self, first: int, site: int) -> bool:
        """Allow a second identical address use after an uninterrupted FP window."""
        first_word, word = self.word(first), self.word(site)
        base = (first_word >> 21) & 31
        preserves_base = (first_word >> 26 in (0x31, 0x39)
                          or (first_word >> 26 == 9 and (first_word >> 16) & 31 != base))
        if ((first_word & 0x03E0FFFF) != (word & 0x03E0FFFF)
                or not preserves_base or word >> 26 not in (0x31, 0x39)):
            return False
        index = bisect_right(self.targets, first)
        if (index < len(self.targets) and self.targets[index] <= site
                or any(first < address <= site for address in self.pointers | self.exports)):
            return False
        return all(word == 0 or word >> 26 in (0x31, 0x39)
                   or (word >> 26 == 0x11 and (word >> 21) & 31 in (16, 17))
                   for word in (self.word(pc) for pc in range(first + 4, site, 4)))

    def checked_dispatch(self, start: int, site: int) -> bool:
        """Recognize a register call through an unrelocated receiver-field load."""
        register = (self.word(site) >> 21) & 31
        for prior in range(site - 4, max(start - 4, site - 28), -4):
            word = self.word(prior)
            opcode = word >> 26
            if opcode == 0x23 and (word >> 16) & 31 == register:
                target = bisect_right(self.targets, prior)
                return (prior not in self.relocations
                        and (target == len(self.targets) or self.targets[target] > site)
                        and not any(prior < address <= site for address in self.pointers | self.exports))
            if opcode == 9 and (word >> 16) & 31 != register:
                continue
            if opcode == 0 and word & 63 == 45 and (word >> 11) & 31 != register:
                continue
            return False
        return False

    def check_span(self, start: int, size: int) -> None:
        end = start + size
        if not CODE_START <= start <= end - 8 < end <= self.end or (start | size) & 3:
            raise ValueError("callee graph extent lies outside aligned module code")
        terminal = end - 8
        target = None
        if self.word(terminal) >> 26 == 2 and self.relocations.get(terminal, ())[:2] == ("local", 2):
            target = (self.word(terminal) & 0x03FFFFFF) << 2
        flow = closed_return_body(self.raw, 0, start, end, terminal_target=target)
        first_interior = bisect_right(self.targets, start)
        last_interior = bisect_right(self.targets, end - 1)
        if (not flow["closed"] or flow.get("branch_call")
                or any(start < address < end for address in self.pointers | self.exports)
                or any(not start <= site < end
                       for address in self.targets[first_interior:last_interior]
                       for site in self.incoming[address])):
            raise ValueError(f"callee graph body at 0x{start:X} has unresolved control flow")


def compare_callee(modules: tuple[ModuleCode, ModuleCode], pair: tuple[int, int], size: int,
                   verify_data) -> set[tuple[int, int]]:
    """Compare a closed pair and return the local callee pairs it requires."""
    for module, start in zip(modules, pair):
        module.check_span(start, size)
    left, right = modules
    dependencies = set()
    paired_lows = set()
    for offset in range(0, size, 4):
        a, b = pair[0] + offset, pair[1] + offset
        x, y = left.word(a), right.word(b)
        relocation = left.relocations.get(a)
        if relocation != right.relocations.get(b):
            raise ValueError("callee graph relocation identities differ")
        mask = 0xFFFFFFFF
        if relocation is None:
            if x >> 26 in (2, 3) or y >> 26 in (2, 3):
                raise ValueError("callee graph has an unrelocated absolute jump")
            if transfer(a, x)[0] == "indirect_call" and not (
                    left.checked_dispatch(pair[0], a) and right.checked_dispatch(pair[1], b)):
                raise ValueError("callee graph has an unresolved indirect call")
        elif relocation[:2] in (("local", 2), ("named", 4)):
            if x >> 26 not in (2, 3) or x >> 26 != y >> 26:
                raise ValueError("callee graph jump opcodes differ")
            mask = 0xFC000000
            if relocation[0] == "local":
                targets = ((x & 0x03FFFFFF) << 2, (y & 0x03FFFFFF) << 2)
                if x >> 26 == 2 and all(start <= target < start + size
                                        for start, target in zip(pair, targets)):
                    if targets[0] - pair[0] != targets[1] - pair[1]:
                        raise ValueError("callee graph internal jump offsets differ")
                else:
                    dependencies.add(targets)
        elif relocation[:2] == ("local", 1):
            low_a, addr_a = left.low_target(a, pair[0], pair[0] + size)
            low_b, addr_b = right.low_target(b, pair[1], pair[1] + size)
            if low_a != low_b or low_a <= offset:
                raise ValueError("callee graph HI/LO positions differ")
            verify_data(offset, (addr_a, addr_b))
            paired_lows.add(low_a)
            mask = 0xFFFF0000
        elif relocation[:2] == ("local", 0):
            if offset not in paired_lows and not any(
                    0 < offset - prior <= 24
                    and left.keeps_low_base(pair[0] + prior, a)
                    and right.keeps_low_base(pair[1] + prior, b)
                    for prior in paired_lows):
                raise ValueError("callee graph has an unpaired low half")
            mask = 0xFFFF0000
        else:
            raise ValueError("unsupported callee graph relocation")
        if x & mask != y & mask:
            raise ValueError(f"callee graph instruction differs at byte {offset}")
    return dependencies


def read_call_graphs(path: Path, read_module, code_ends: dict, body_rows: list[dict],
                     body_objects: dict, root: Path) -> dict:
    groups = json.loads(path.read_text(encoding="utf-8"))
    placements, controls = placement_indexes(body_rows)
    bindings = defaultdict(list)
    cached = {}
    for group in groups:
        reference, peer = names = tuple(group["modules"])
        if reference == peer:
            raise ValueError("callee graph needs two distinct modules")
        for name in names:
            if name not in cached:
                cached[name] = ModuleCode(read_module(name), code_ends[name])
        modules = tuple(cached[name] for name in names)
        nodes = {tuple(node["pair"]): node for node in group["callees"]}
        if (len(nodes) != len(group["callees"])
                or any(len({pair[i] for pair in nodes}) != len(nodes) for i in (0, 1))):
            raise ValueError("callee graph must pair entries one to one")
        supported = set()
        active = set()
        graph_call_controls = defaultdict(list)
        graph_data_controls = defaultdict(list)
        candidate_sources = {row["source"] for row in group["bindings"]}

        def check_controls(entries, addresses, symbol_pattern):
            signatures = []
            rows = []
            if len(entries) != 2:
                raise ValueError("callee graph requires two accepted controls")
            for name, entry, address in zip(names, entries, addresses):
                source, symbol = entry["source"], entry["symbol"]
                row = controls.get((name, source))
                match = symbol_pattern.fullmatch(symbol)
                if (row is None or source in candidate_sources
                        or match is None or int(match.groups()[-1], 16) != address):
                    raise ValueError("callee graph requires an independent accepted control")
                signatures.append(control_signature(root / source, symbol))
                rows.append(row)
            if signatures[0] != signatures[1]:
                raise ValueError("callee graph control sources differ")
            return rows

        def verify(pair):
            if pair in supported:
                return
            if pair in active or pair not in nodes:
                raise ValueError("callee graph has an unproved local dependency")
            active.add(pair)
            node = nodes[pair]
            if "caller_controls" in node:
                entries = node["caller_controls"]
                rows = check_controls(entries, pair, CALL_SYMBOL)
                for name, module, address, entry, row in zip(names, modules, pair, entries, rows):
                    offset = entry["offset"]
                    site = row["offset"] + offset
                    if (offset % 4 or not 0 <= offset <= row["size"] - 4
                            or relocated_jal_target(site, module.word(site),
                                                    module.relocations.get(site)) != address):
                        raise ValueError("callee graph caller lacks its pinned call")
                    control = CallControl(entry["source"], entry["symbol"], offset, site)
                    graph_call_controls[name].append(CallBinding(entry["symbol"], address, (), control))
            else:
                data = {entry["offset"]: entry["controls"] for entry in node.get("data", [])}

                def verify_data(offset, addresses):
                    entries = data.pop(offset, [])
                    check_controls(entries, addresses, ADDRESS_SYMBOL)
                    a, b = entries
                    if any(not entry["symbol"].startswith("D_") for entry in entries):
                        raise ValueError("callee graph data control is not a data symbol")
                    graph_data_controls[names].append(
                        (a["symbol"], addresses[1], a["source"], b["source"], b["symbol"]))

                for dependency in sorted(compare_callee(modules, pair, node["size"], verify_data)):
                    verify(dependency)
                if data:
                    raise ValueError("unused callee graph data control")
            active.remove(pair)
            supported.add(pair)

        for binding in group["bindings"]:
            source, symbol = binding["source"], binding["symbol"]
            reference_placements = placements.get((reference, source))
            peer_placements = placements.get((peer, source))
            label = CALL_SYMBOL.fullmatch(symbol)
            sites = tuple(binding["sites"])
            if (label is None or not reference_placements or not peer_placements
                    or not sites or list(sites) != sorted(set(sites))
                    or min(sites) < 0 or any(site % 4 for site in sites)
                    or max(sites) + 4 > min(row["size"]
                                           for row in reference_placements + peer_placements)):
                raise ValueError("invalid shared callee graph binding")
            pair = int(label[1], 16), binding["peer_target"]
            if pair not in nodes or "size" not in nodes[pair]:
                raise ValueError("callee graph root requires an independent body extent")
            verify(pair)
            # Replay on both placements, including the reference address from the C symbol.
            for name, address in zip(names, pair):
                call = CallBinding(symbol, address, sites)
                # Several peers may independently prove the same reference call.
                if call not in bindings[name, source]:
                    bindings[name, source].append(call)
        if supported != nodes.keys():
            raise ValueError("callee graph has unused entries")
        check_call_controls(graph_call_controls, body_objects)
        check_data_controls(graph_data_controls, body_objects)
    return dict(bindings)
