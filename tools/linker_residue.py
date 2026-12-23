#!/usr/bin/env python3
"""Words that the linker left behind when it removed unused functions.

The SN linker of the retail builds removes functions that nothing refers to
(`ps2ld -strip-unused`). It removes a multiple of 8 bytes, the alignment of the
code sections. A function of 8n + 4 bytes therefore leaves its last instruction,
the delay slot of its final return, and the zero word that aligns the next
function; a function of 8n bytes leaves nothing. Such a word is neither a
function nor a part of one: no function is left to decompile, so the progress
report keeps these ranges out of the code it counts, like zero alignment padding.
docs/research/level-function-inventory.md holds the measurements.

A range is recorded only when the retail file proves all of this:

1. It starts at the end of other code: behind the delay slot of an unconditional
   branch or jump that no earlier branch passes, or at the start of the code.
2. It ends where another function starts, or at the end of the code. A function starts
   at the target of a call, at a symbol, an unwind record or accepted C, or at an
   address that code forms from two relocated halves. The boot has no relocations:
   there, `lui` and `addiu` count when only straight-line code stands between them.
   A label is not enough.
3. It holds only zero words and pairs at a multiple of 8 bytes: one instruction
   that is no branch, jump, trap or exception return, then a zero word. So it
   holds no return, and nothing in it could run on its own. The one exception is
   the end of a function from a code section that is aligned to 16 bytes: there
   the linker removes multiples of 16, and a function of 16n + 12 bytes leaves its
   last three instructions, the return among them, and a zero word. Such an end
   counts only when its first instruction reads one of $f0 to $f11. These registers
   hold no parameter and nothing that a function keeps for its caller, so the code
   that set the register is missing and no caller could enter here.
4. Nothing refers to any of its words: no branch, jump or call, no code pointer
   or jump table entry, no symbol, no unwind record, and no address that an
   instruction can form from an upper and a lower half (register flow through
   every path, the stack included). In the boot every data word counts as a pointer,
   except the instruction words of the VU1 microcode.
5. In a level module no word of it carries a relocation. The linker applies the
   relocations of the functions it keeps; an instruction such as `addiu v0,v0,0`
   that lost its lower half belongs to none.

Everything else stays in the counted code.

usage: python tools/linker_residue.py --write PINNED_ISO
       python tools/linker_residue.py --verify PINNED_ISO
       python tools/linker_residue.py --check

--write reads the pinned disc and writes config/levels/linker_residue.tsv and
config/boot/linker_residue.tsv: offsets and counts only, no retail bytes.
--verify measures the same disc again and compares. --check verifies without the
disc that the tables belong to the current catalogues, that their ranges are well
formed and that accepted C covers none of them.
"""

from __future__ import annotations

import argparse
import bisect
import csv
import hashlib
import json
import struct
from collections import defaultdict
from pathlib import Path
from typing import Iterable, Mapping, NamedTuple, Sequence

from level_called_boundaries import transfer

ROOT = Path(__file__).resolve().parent.parent
LEVEL_TABLE = ROOT / "config/levels/linker_residue.tsv"
BOOT_TABLE = ROOT / "config/boot/linker_residue.tsv"
BODIES = ROOT / "config/levels/bodies.tsv"
CODE = ROOT / "config/levels/code_intervals.tsv"
EXPORTS = ROOT / "config/levels/exports.tsv"
MODULES = ROOT / "config/levels/modules.tsv"
INTERVALS = ROOT / "config/boot/code_intervals.tsv"
SYMBOLS = ROOT / "config/boot/symbols.tsv"
TARGET = ROOT / "config/target.json"
JR_RA = 0x03E00008
HEADER = ["start", "end", "words"]
STACK = 32                      # the state slot for values saved on the stack
STACK_BASES = (29, 30)
LOADS = (0x1A, 0x1B, 0x1E, *range(0x20, 0x28), 0x37)
STORES = (0x1F, *range(0x28, 0x2F), 0x3F)
IMMEDIATE = (0x08, 0x09, 0x0D, 0x18, 0x19)          # an address is complete after these
LOWER_HALVES = (*IMMEDIATE, *LOADS, *STORES, 0x31, 0x36, 0x39, 0x3E)


class Residue(NamedTuple):
    start: int
    end: int
    words: int                  # doublewords that hold instructions: one in a pair, two in an end


class Code:
    """Instructions of one program and everything that refers to them.

    references: every address named by a relocation, a pointer, a symbol or a data
    word; entries: where functions start (calls, symbols, unwind records, accepted C);
    addresses: function addresses that code forms from two relocated halves;
    fixups: sites with a relocation; upper: sites that load the upper half of an
    address; lower: sites that may add a lower half; unwind: (start, end) ranges of
    the unwind records. Branches are read from the instructions.
    """

    def __init__(self, base: int, words: tuple[int, ...] | list[int], *,
                 references: Iterable[int] = (), entries: Iterable[int] = (),
                 addresses: Iterable[int] = (),
                 fixups: Iterable[int] = (), upper: Iterable[int] = (),
                 lower: Iterable[int] = (), unwind: Iterable[tuple[int, int]] = ()) -> None:
        self.base, self.words, self.end = base, words, base + 4 * len(words)
        self.entries = {*entries, *(start for start, _end in unwind)}
        self.addresses = set(addresses)
        self.references = {*references, *self.entries, *self.addresses}
        self.fixups, self.upper, self.lower = set(fixups), set(upper), set(lower)
        self.unwind = sorted(unwind)
        for site in range(base, self.end, 4):
            kind, following, _delay = transfer(site, self.word(site))
            if kind == "branch":
                self.references.update(target for target in following if target != site + 8)
                if self.word(site) & 0xFFFF == 1:          # a taken branch over its delay slot
                    self.references.add(site + 8)
            elif kind == "branch_call":
                self.references.add(branch_target(site, self.word(site)))

    def word(self, address: int) -> int:
        return self.words[(address - self.base) // 4]

    def is_pair(self, address: int) -> bool:
        """An ordinary instruction and its zero word, neither referenced nor relocated."""
        return (address % 8 == 0 and address + 8 <= self.end
                and self.word(address) != 0 and self.word(address + 4) == 0
                and transfer(address, self.word(address))[0] == "ordinary"
                and not any(site in self.references or site in self.fixups
                            for site in (address, address + 4)))

    def is_end(self, address: int) -> bool:
        """The last three instructions of a function whose beginning is missing, and a zero word."""
        if address % 8 or address + 16 > self.end:
            return False
        sites = range(address, address + 16, 4)
        first, second, delay, last = (self.word(site) for site in sites)
        return (second == JR_RA and last == 0 and transfer(address + 8, delay)[0] == "ordinary"
                and any(register < 12 for register in float_sources(first))
                and not any(site in self.references or site in self.fixups for site in sites))

    def code_end(self, start: int) -> int:
        """End of the code at start: behind an unconditional transfer that no branch passes."""
        reach = site = start
        while site < self.end:
            if site != start and site in self.entries:
                return site
            kind, following, delay = transfer(site, self.word(site))
            if kind == "branch":
                reach = max([reach, *(target for target in following if target != site + 8)])
            leaves = (kind in ("return", "indirect_jump", "direct_jump", "exception_return")
                      or kind == "branch" and site + 8 not in following)
            site += 8 if delay else 4
            if leaves and site > reach:
                return min(site, self.end)
        return self.end


def branch_target(site: int, word: int) -> int:
    return site + 4 + 4 * ((word & 0x7FFF) - (word & 0x8000))


def float_sources(word: int) -> tuple[int, ...]:
    """The $f registers that a single-precision add, sub, mul, div, abs, mov or neg reads."""
    if word >> 21 != 0x230:                                # another instruction than op.s
        return ()
    source, target, function = (word >> 11) & 31, (word >> 16) & 31, word & 63
    return (source, target) if function < 4 else (source,) if function in (5, 6, 7) else ()


def sweep(code: Code) -> list[Residue]:
    """The ranges that satisfy the rule, except for addresses formed in registers."""
    found = []
    cursor = start = code.base
    pairs = 0                       # doublewords with instructions
    while cursor <= code.end:
        if cursor < code.end and cursor not in code.references:
            if code.word(cursor) == 0 and cursor not in code.fixups:
                cursor += 4
                continue
            if code.is_pair(cursor):
                pairs += 1
                cursor += 8
                continue
            if code.is_end(cursor):
                pairs += 2
                cursor += 16
                continue
        known = cursor == code.end or cursor in code.entries or cursor in code.addresses
        if pairs and known and not any(left < cursor and start < right
                                       for left, right in code.unwind):
            found.append(Residue(start, cursor, pairs))
        if cursor == code.end:
            break
        cursor = start = code.code_end(cursor)
        pairs = 0
    return found


def written(word: int) -> tuple[int, tuple[int, ...]]:
    """The general register that an instruction writes (0: none) and those it combines."""
    opcode, source, target = word >> 26, (word >> 21) & 31, (word >> 16) & 31
    destination, function = (word >> 11) & 31, word & 63
    if opcode == 0:
        if function in (0x08, 0x09, 0x0C, 0x0D, 0x0F, 0x11, 0x13, 0x1A, 0x1B):
            return 0, ()
        if function in (0x0A, 0x0B):                       # movz, movn may keep the old value
            return destination, (destination, source)
        return destination, () if function in (0x10, 0x12) else (source, target)
    if opcode == 0x1C:
        return destination, (source, target)
    if opcode in (0x08, 0x09, 0x0C, 0x0D, 0x0E, 0x18, 0x19):
        return target, (source,)
    if opcode in (0x0A, 0x0B, 0x0F):
        return target, ()
    if opcode in LOADS:
        return target, (STACK,) if source in STACK_BASES else ()
    if opcode in (0x10, 0x11, 0x12) and source in (0, 1, 2):
        return target, ()
    return 0, ()


def formed(code: Code, first: int, last: int) -> set[int]:
    """Every address in the code that code between first and last can form.

    An upper half stays attached to a register through copies, additions and the
    stack, on every path, also across calls. A lower half is added to all upper
    halves that can reach its base register.
    """
    upper = [site for site in range(first, last, 4) if site in code.upper]
    lower = [site for site in range(first, last, 4) if site in code.lower]

    def total(high: int, site: int) -> int:
        low = code.word(site) & 0xFFFF
        extended = low if code.word(site) >> 26 == 0x0D else (low & 0x7FFF) - (low & 0x8000)
        return ((code.word(high) & 0xFFFF) << 16) + extended

    wanted = {(high, site) for site in lower for high in upper
              if code.base <= total(high, site) < code.end}
    if not wanted:
        return set()
    empty = (frozenset(),) * (STACK + 1)
    states: dict[int, tuple] = {}

    def execute(state: tuple, site: int) -> tuple:
        word, new = code.word(site), list(state)
        register, sources = written(word)
        if register:
            if site in code.upper:
                new[register] = frozenset((site,))
            elif site in code.lower and word >> 26 in IMMEDIATE:
                new[register] = frozenset()
            else:
                new[register] = frozenset().union(*(state[item] for item in sources))
        elif word >> 26 in STORES and (word >> 21) & 31 in STACK_BASES:
            new[STACK] = state[STACK] | state[(word >> 16) & 31]
        return tuple(new)

    def join(site: int, state: tuple) -> bool:
        old = states.get(site)
        states[site] = state if old is None else tuple(a | b for a, b in zip(old, state))
        return states[site] != old

    labels = [site for site in range(first, last, 4) if site in code.references]
    pending = []
    for site in {first, *labels}:
        join(site, empty)
        pending.append(site)
    while pending:
        site = pending.pop()
        kind, following, delay = transfer(site, code.word(site))
        state = execute(states[site], site)
        after = state
        if delay and site + 4 < last:
            join(site + 4, state)
            after = execute(state, site + 4)
        if kind == "indirect_jump":
            following = tuple(labels)
        word = code.word(site)
        likely = (word >> 26 in (0x14, 0x15, 0x16, 0x17)
                  or word >> 26 in (0x01, 0x10, 0x11, 0x12) and bool(word >> 17 & 1))
        for target in following:
            if first <= target < last and join(
                    target, state if likely and target == site + 8 else after):
                pending.append(target)
    return {total(high, site) for high, site in wanted
            if site not in states or high in states[site][(code.word(site) >> 21) & 31]}


def measure(code: Code) -> list[Residue]:
    """The ranges that satisfy the whole rule."""
    ranges = sweep(code)
    cuts = sorted({code.base, code.end, *(site for site in code.entries
                                          if code.base <= site < code.end),
                   *(edge for item in ranges for edge in (item.start, item.end))})
    residue = {item.start for item in ranges}
    addresses = sorted(set().union(*(formed(code, first, last)
                                     for first, last in zip(cuts, cuts[1:])
                                     if first not in residue)))
    return [item for item in ranges
            if bisect.bisect_left(addresses, item.start) == bisect.bisect_left(addresses, item.end)]


def level_code(data: bytes, code_start: int, code_end: int, starts: set[int]) -> Code:
    """One level module. Its relocations name every absolute reference.

    starts: the exports and the accepted C bodies.
    """
    from level_unwind_boundaries import unwind_ranges
    from rel import HEADER as REL_HEADER, RELOCATION, SYMBOL, iter_packed_relocations, unpack_relocation

    head = REL_HEADER.unpack_from(data)
    words = struct.unpack_from(f"<{(code_end - code_start) // 4}I", data, code_start)

    def word(offset: int) -> int:
        return struct.unpack_from("<I", data, offset)[0]

    fixups = list(iter_packed_relocations(data, head[13], head[1]))
    pointers = {item.site: word(item.site) for item in fixups if item.kind == 3}
    jumps = [item.site for item in fixups if item.kind == 2]
    calls = {(word(site) & 0x03FFFFFF) << 2 for site in jumps if word(site) >> 26 == 3}
    references = {*pointers.values(), *((word(site) & 0x03FFFFFF) << 2 for site in jumps),
                  head[6], head[7]}                        # constructor and destructor tables
    addresses = set()
    for item in fixups:
        if item.low_site is not None:                      # the recorded HI16/LO16 pairs
            low = word(item.low_site) & 0xFFFF
            addresses.add(((word(item.site) & 0xFFFF) << 16) + (low & 0x7FFF) - (low & 0x8000))
    sites = {item.site for item in fixups}
    for index in range(head[2]):
        site, _kind, symbol, addend = unpack_relocation(data, head[1] + index * RELOCATION.size)
        sites.add(site)
        address = SYMBOL.unpack_from(data, head[3] + symbol * SYMBOL.size)[1]
        if address:
            references.add(address + addend)
    frames = unwind_ranges(data, code_end, head[1], pointers)
    return Code(code_start, words, references=references, entries=calls | starts,
                addresses=addresses, fixups=sites,
                upper=(item.site for item in fixups if item.kind == 1),
                lower=(item.site for item in fixups if item.kind == 0),
                unwind=[(frame.start, frame.end) for frame in frames])


def boot_code(text: tuple[int, ...], text_start: int,
              data: Iterable[int], starts: set[int], unwind: list[tuple[int, int]]) -> Code:
    """The boot program. It has no relocations: every data word counts as a pointer.

    starts: the symbols and the accepted C bodies.
    """
    text_end = text_start + 4 * len(text)
    calls, jumps = set(), set()
    upper, lower = [], []
    for index, word in enumerate(text):
        site = text_start + 4 * index
        if word >> 26 in (2, 3):
            (calls if word >> 26 == 3 else jumps).add(
                (site + 4) & 0xF0000000 | (word & 0x03FFFFFF) << 2)
        elif word >> 26 == 0x0F and text_start >> 16 <= word & 0xFFFF <= (text_end >> 16) + 1:
            upper.append(site)
        elif word >> 26 in LOWER_HALVES:
            lower.append(site)
    pointers = {value for value in data if text_start <= value < text_end}
    return Code(text_start, text, references=pointers | jumps, entries=calls | starts,
                addresses=straight_addresses(text, text_start), upper=upper, lower=lower,
                unwind=unwind)


def straight_addresses(text: Sequence[int], text_start: int) -> set[int]:
    """Function addresses that `lui` and `addiu` form with only straight-line code between them."""
    found = set()
    for index, word in enumerate(text):
        if word >> 26 != 0x0F:
            continue
        register = word >> 16 & 31
        for site in range(index + 1, min(index + 17, len(text))):
            low = text[site]
            if low >> 26 == 0x09 and low >> 21 & 31 == register:
                address = ((word & 0xFFFF) << 16) + (low & 0x7FFF) - (low & 0x8000)
                if address % 8 == 0 and text_start <= address < text_start + 4 * len(text):
                    found.add(address)
            kind = transfer(text_start + 4 * site, low)[0]
            if (kind not in ("ordinary", "direct_call", "indirect_call", "branch_call")
                    or written(low)[0] == register or low >> 26 == 0x09 and low >> 21 & 31 == register):
                break
    return found


def microcode() -> list[tuple[int, int]]:
    """VU1 programs in the boot data, from their pairs of start and end symbols."""
    address = {row["symbol"]: int(row["address"], 16) for row in rows(SYMBOLS)}
    return sorted((start, address[f"{name}_end"]) for name, start in address.items()
                  if "_vu_" in name and f"{name}_end" in address)


def digest(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def rows(path: Path) -> list[dict[str, str]]:
    with path.open(encoding="utf-8", newline="") as file:
        return list(csv.DictReader((line for line in file if not line.startswith("#")),
                                   delimiter="\t"))


def level_note() -> str:
    return ("# Generated by tools/linker_residue.py --write: ranges between functions that hold "
            "only the last words of functions the linker removed, and zero words. "
            f"code_intervals_sha256: {digest(CODE)} modules_sha256: {digest(MODULES)}")


def boot_note() -> str:
    return ("# Generated by tools/linker_residue.py --write: ranges between functions that hold "
            "only the last words of functions the linker removed, and zero words. "
            f"code_intervals_sha256: {digest(INTERVALS)}")


def measure_levels(disc) -> dict[str, list[Residue]]:
    starts = defaultdict(set)
    for row in rows(EXPORTS):
        starts[Path(row["module"]).name].add(int(row["offset"], 16))
    for row in rows(BODIES):
        starts[row["module"]].add(int(row["offset"], 0))
    modules = {Path(row["path"]).name: row for row in rows(MODULES)}
    out = {}
    for row in rows(CODE):
        module = row["module"]
        data = disc.file_bytes(modules[module]["path"])
        if hashlib.sha256(data).hexdigest() != modules[module]["sha256"]:
            raise ValueError(f"{module} differs from the pinned module")
        out[module] = measure(level_code(data, int(row["start"], 16),
                                         int(row["end_exclusive"], 16), starts[module]))
    return out


def measure_boot(image: bytes) -> list[Residue]:
    from boot_assembly import DATA_SECTIONS, TEXT_SIZE, TEXT_START
    from boot_c_campaign import LINKER_SYMBOLS, accepted_replacements
    from boot_witness_boundaries import registered_extents

    first = struct.unpack_from("<I", image, 28)[0]         # the only program header
    offset, address = struct.unpack_from("<2I", image, first + 4)

    def read(start: int, size: int) -> bytes:
        return image[offset + start - address:offset + start - address + size]

    text = struct.unpack(f"<{TEXT_SIZE // 4}I", read(TEXT_START, TEXT_SIZE))
    programs = microcode()
    data = [value for _name, start, size in DATA_SECTIONS
            for site, value in enumerate(struct.unpack(f"<{size // 4}I", read(start, size // 4 * 4)))
            if not any(low <= start + 4 * site < high for low, high in programs)]
    symbols = dict(line.rstrip(";").split(" = ") for line in LINKER_SYMBOLS)
    extents = registered_extents(read, int(symbols["module_frame_table"], 16))
    starts = {*(int(row["start"], 16) for row in rows(INTERVALS)),
              *(owner.start for owner in accepted_replacements())}
    return measure(boot_code(text, TEXT_START, data, starts,
                             [(start, start + size) for start, size in extents.items()]))


def render_levels(ranges: Mapping[str, list[Residue]]) -> str:
    lines = [level_note(), "\t".join(["module", *HEADER])]
    lines.extend(f"{module}\t0x{item.start:06X}\t0x{item.end:06X}\t{item.words}"
                 for module, items in ranges.items() for item in items)
    return "\n".join(lines) + "\n"


def render_boot(ranges: list[Residue]) -> str:
    lines = [boot_note(), "\t".join(HEADER)]
    lines.extend(f"0x{item.start:08X}\t0x{item.end:08X}\t{item.words}" for item in ranges)
    return "\n".join(lines) + "\n"


def measure_disc(image: Path) -> dict[Path, str]:
    from disc import IsoDisc, verify_disc

    target = json.loads(TARGET.read_text(encoding="utf-8"))
    with IsoDisc(image) as disc:
        verify_disc(disc, target)
        boot = disc.file_bytes(target["boot_file"])
        if hashlib.sha256(boot).hexdigest() != target["boot_sha256"]:
            raise ValueError("boot ELF differs from the pinned USA target")
        return {LEVEL_TABLE: render_levels(measure_levels(disc)),
                BOOT_TABLE: render_boot(measure_boot(boot))}


def parse(path: Path, note: str, header: list[str]) -> list[list[str]]:
    lines = path.read_text(encoding="utf-8").splitlines()
    if lines[:1] != [note]:
        raise ValueError(f"{path.name} is stale: rerun --write with the pinned disc")
    if lines[1:2] != ["\t".join(header)]:
        raise ValueError(f"{path.name} has an unexpected header")
    return [line.split("\t") for line in lines[2:]]


def well_formed(items: list[Residue], first: int, last: int,
                taken: list[tuple[int, int]], name: str) -> list[Residue]:
    """Ordered ranges inside the code, with room for their pairs and no accepted C in them."""
    cursor = first
    starts = [start for start, _end in taken]
    for item in items:
        aligned = (item.end // 8 * 8) - (item.start + 7) // 8 * 8
        if (not cursor <= item.start < item.end <= last or item.start % 4 or item.end % 4
                or not 0 < 8 * item.words <= aligned):
            raise ValueError(f"{name}: invalid range 0x{item.start:06X}")
        index = bisect.bisect_left(starts, item.end) - 1
        if index >= 0 and taken[index][1] > item.start:
            raise ValueError(f"{name}: accepted C covers a part of 0x{item.start:06X}")
        cursor = item.end
    return items


def level_residue() -> dict[str, list[Residue]]:
    """The committed ranges per module, checked against the current catalogues."""
    out: dict[str, list[Residue]] = defaultdict(list)
    for module, start, end, words in parse(LEVEL_TABLE, level_note(), ["module", *HEADER]):
        out[module].append(Residue(int(start, 16), int(end, 16), int(words)))
    code = {row["module"]: row for row in rows(CODE)}
    taken = defaultdict(list)
    for row in rows(BODIES):
        start = int(row["offset"], 0)
        taken[row["module"]].append((start, start + int(row["size"], 0)))
    for module, items in out.items():
        if module not in code:
            raise ValueError(f"{LEVEL_TABLE.name}: unknown module {module}")
        well_formed(items, int(code[module]["start"], 16), int(code[module]["end_exclusive"], 16),
                    sorted(taken[module]), f"{LEVEL_TABLE.name}: {module}")
    return dict(out)


def boot_residue() -> list[Residue]:
    """The committed boot ranges, checked against the current catalogues."""
    from boot_assembly import TEXT_SIZE, TEXT_START
    from boot_c_campaign import accepted_replacements
    from boot_trial_gate import accepted_matches

    items = [Residue(int(start, 16), int(end, 16), int(words))
             for start, end, words in parse(BOOT_TABLE, boot_note(), HEADER)]
    bodies = {match["owner"]: int(match["body_bytes"]) for match in accepted_matches()}
    taken = sorted((owner.start, owner.start + bodies[owner.name])
                   for owner in accepted_replacements())
    well_formed(items, TEXT_START, TEXT_START + TEXT_SIZE, taken, BOOT_TABLE.name)
    labels = sorted(int(row["start"], 16) for row in rows(INTERVALS))
    for item in items:
        index = bisect.bisect_right(labels, item.start)
        if index < len(labels) and labels[index] < item.end:
            raise ValueError(f"{BOOT_TABLE.name}: a symbol lies in 0x{item.start:08X}")
    return items


def boot_leftovers() -> dict[int, int]:
    """Start of the words of removed functions in front of an address, by that address.

    The table alone, without the accepted bodies: the boundary review of a new body asks for it.
    """
    return {int(end, 16): int(start, 16) for start, end, _words in parse(BOOT_TABLE, boot_note(), HEADER)}


def overlap(items: Sequence[Residue], start: int, end: int) -> int:
    """Bytes of [start, end) that the ordered ranges cover."""
    index = max(bisect.bisect_right([item.start for item in items], start) - 1, 0)
    total = 0
    while index < len(items) and items[index].start < end:
        total += max(min(items[index].end, end) - max(items[index].start, start), 0)
        index += 1
    return total


def boot_residue_bytes() -> int:
    """Boot residue that the zero padding of the intervals and bodies does not hold already."""
    from boot_c_campaign import accepted_replacements
    from boot_trial_gate import accepted_matches
    from boot_zero_padding import interior_alignment, read

    items, padding = boot_residue(), read()
    total = sum(overlap(items, start, int(row["end_exclusive"], 16) - padding.get(start, 0))
                for row in rows(INTERVALS) for start in (int(row["start"], 16),))
    bodies = {match["owner"]: int(match["body_bytes"]) for match in accepted_matches()}
    ends = {owner.start: owner.start + bodies[owner.name] for owner in accepted_replacements()}
    return total - sum(overlap(items, ends[address], ends[address] + width)
                       for address, width in interior_alignment(padding).items())


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument("--write", type=Path, metavar="PINNED_ISO")
    mode.add_argument("--verify", type=Path, metavar="PINNED_ISO")
    mode.add_argument("--check", action="store_true")
    args = parser.parse_args()
    if args.write:
        for path, text in measure_disc(args.write).items():
            path.write_text(text, encoding="utf-8", newline="\n")
    elif args.verify:
        for path, text in measure_disc(args.verify).items():
            if path.read_text(encoding="utf-8") != text:
                raise ValueError(f"{path.name} differs from the measured disc")
    levels, boot = level_residue(), boot_residue()
    items = [item for ranges in levels.values() for item in ranges]
    print(f"linker residue: {sum(item.words for item in items)} words in {len(items)} ranges "
          f"of {len(levels)} level modules, {sum(item.words for item in boot)} words in "
          f"{len(boot)} ranges of the boot .text")


if __name__ == "__main__":
    main()
