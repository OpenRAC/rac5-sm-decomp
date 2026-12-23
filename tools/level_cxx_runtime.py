"""Qualify the C++ runtime-library bodies of the USA level modules.

The C++ compiler calls its runtime under fixed names (``__throw``, ``__eh_alloc``) and
names virtual tables and destructors itself (``_vt$9bad_alloc``, ``_$_9bad_alloc``).
A source cannot spell their module addresses, so ``config/levels/cxx_runtime.tsv`` holds
them, one row per module. The link still has to reproduce every retail byte. In addition

* a function starts an accepted body of the module or is the boot twin of its name in
  ``function_names.tsv``, and never disagrees with that catalogue;
* the virtual table of a class points to its destructor and to its type function, which
  refers to the class name;
* the unwind data of the object equal the ones that the module registers for the function.
"""
from __future__ import annotations

import csv
import re
import struct
from functools import lru_cache
from pathlib import Path
from typing import NamedTuple

from cxx_unwind import RUNTIME_COMPILER, require_retail_unwind, retail_unwind
from level_body_link import CXX_RUNTIME_SYMBOLS, defined_functions, undefined_symbols
from level_switch_tables import address_from_pair
from rel import HEADER, iter_packed_relocations

FIELDS = ("module", *CXX_RUNTIME_SYMBOLS)
ABSENT = "-"
DATA_SYMBOL = re.compile(r"_vt\$\w+|__new_handler")
RETURN = struct.pack("<I", 0x03E00008)


class RuntimeNames(NamedTuple):
    addresses: dict[str, int]
    frames: int            # the frame table that the CRT of the module registers


def boot_twins(rows: list[dict[str, str]], code: dict[str, str]) -> dict[tuple[str, str], int]:
    """Module addresses of the boot twins that function_names.tsv lists.

    CODE maps a module to the SHA-256 of its code interval. The catalogue names one of two
    modules with the same code (LEVEL_15 and LEVEL_21); its addresses hold for both.
    """
    return {(module, row["symbol"]): int(row["offset"], 16) for row in rows
            for module, digest in code.items() if digest == code[row["module"]]}


def read_cxx_runtime(path: Path, rows: list[dict], ends: dict[str, int], frames: dict[str, int],
                     twins: dict[tuple[str, str], int]) -> dict[tuple[str, str], RuntimeNames]:
    """The runtime names of each placement that selects the C++ compiler of the SDK."""
    bodies = {(row["module"], row["offset"]) for row in rows}
    modules = {}
    with path.open(encoding="utf-8", newline="") as stream:
        reader = csv.DictReader((line for line in stream if not line.startswith("#")), delimiter="\t")
        if reader.fieldnames != list(FIELDS):
            raise ValueError("invalid C++ runtime fields")
        for raw in reader:
            module = raw["module"]
            if module in modules or module not in ends:
                raise ValueError(f"{path.name}: unknown or duplicate module {module}")
            modules[module] = names = {name: int(raw[name], 0) for name in CXX_RUNTIME_SYMBOLS
                                       if raw[name] != ABSENT}
            for name, address in names.items():
                if address % 4 or (address >= ends[module]) != bool(DATA_SYMBOL.fullmatch(name)):
                    raise ValueError(f"{path.name}: {module} {name} is not in its kind of section")
                twin = twins.get((module, name))
                if DATA_SYMBOL.fullmatch(name) or twin == address:
                    continue
                if twin is not None or (module, address) not in bodies:
                    raise ValueError(f"{path.name}: {module} {name} is neither an accepted body nor the boot twin")
    result = {}
    for row in rows:
        if row["profile"] != RUNTIME_COMPILER:
            continue
        key = row["module"], row["source"]
        if key[0] not in modules or key[0] not in frames or key in result:
            raise ValueError(f"C++ runtime body without its module row: {key}")
        result[key] = RuntimeNames(modules[key[0]], frames[key[0]])
    return result


@lru_cache(maxsize=2)
def local_references(module: bytes) -> tuple[frozenset[int], dict[int, int]]:
    """Sites of the relocated words, and the target of each HI16/LO16 pair."""
    header = HEADER.unpack_from(module)
    fixups = list(iter_packed_relocations(module, header[13], header[1]))
    return (frozenset(item.site for item in fixups if item.kind == 3),
            {item.site: address_from_pair(module, item.site, item.low_site)
             for item in fixups if item.kind == 1 and item.low_site is not None})


def check_virtual_table(symbol: str, addresses: dict[str, int], module: bytes) -> None:
    """The table holds the type function of the class, which refers to its name, and the destructor."""
    name = symbol.removeprefix("_vt$")
    words, pairs = local_references(module)
    at = addresses[symbol]
    type_function, destructor = (struct.unpack_from("<I", module, at + offset)[0] for offset in (4, 12))
    end = module.find(RETURN, type_function)
    text = name.encode("ascii") + b"\0"
    if (not {at + 4, at + 12} <= words or type_function % 4 or end < 0
            or addresses.get("__tf" + name, type_function) != type_function
            or addresses.get("_$_" + name, destructor) != destructor
            or not any(site in pairs and module.startswith(text, pairs[site])
                       for site in range(type_function, end, 4))):
        raise ValueError(f"{symbol} is not the virtual table of its class")


def qualify_cxx_runtime(entry: RuntimeNames, row: dict, obj: dict, module: bytes) -> dict[str, int]:
    """Check one placement and return the values of the compiler's own names."""
    words, _pairs = local_references(module)
    (function, _extent), = defined_functions(obj).items()
    require_retail_unwind(obj, function, retail_unwind(
        lambda address, size: module[address:address + size], entry.frames, row["offset"],
        words.__contains__))
    names = {symbol["name"] for symbol in undefined_symbols(obj)} & set(CXX_RUNTIME_SYMBOLS)
    if names - entry.addresses.keys():
        raise ValueError("module has no such C++ runtime name: " + ", ".join(sorted(names - entry.addresses.keys())))
    for name in names:
        if name.startswith("_vt$"):
            check_virtual_table(name, entry.addresses, module)
    return {name: entry.addresses[name] for name in names}
