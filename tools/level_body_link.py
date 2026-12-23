#!/usr/bin/env python3
"""Read compiled level C objects and resolve their symbols without retail bytes.

Ported from the wave-17 harness (``w17/E0/levels_try.py``), restricted to the
symbol sources that do not depend on the bytes being proved:

1. the module import table: a declared symbol with address 0 is an import;
2. the module export table: a declared symbol with a non-zero address;
3. the name itself: ``func_<address>`` / ``D_<address>`` carries the measured
   module-relative address;
4. an opt-in, versioned table supplies qualified module-local compiler
   helpers after object, helper and relocation identity checks;
5. a second reviewed table names absolute linker symbols (``D_<address>_size``),
   numbers that retail builds without a relocation (``level_absolute_symbols.py``).

The retail module is the comparison target; it is never a symbol source. A
source whose placeholder names need the retail relocation sites fails here
with the unresolved names instead of silently borrowing an address.
"""

from __future__ import annotations

import re
import struct
from pathlib import Path

ELF_HEADER = struct.Struct("<HHIIIIIHHHHHH")
SECTION_HEADER = struct.Struct("<IIIIIIIIII")
ELF_SYMBOL = struct.Struct("<IIIBBH")
SHT_PROGBITS, SHT_SYMTAB, SHT_REL, SHT_RELA = 1, 2, 9, 4
SHF_ALLOC = 2
SHN_UNDEF, SHN_COMMON = 0, 0xFFF1
STB_GLOBAL, STT_FUNC = 1, 2
ADDRESS_IN_NAME = re.compile(r"^(?:func|D|DAT|d|jtbl|lbl|sub|off)_([0-9A-Fa-f]{6,8})$")
# The size of the object at that address: an absolute linker symbol, never an address itself.
ABSOLUTE_SIZE_NAME = re.compile(r"D_([0-9A-F]{8})_size")
SOFT_DOUBLE_HELPERS = {"fptodp": 64, "dpcmp": 76, "dpsub": 100}
# Names of the C++ runtime that its own bodies refer to, most of them written by the
# compiler and not by the source (config/levels/cxx_runtime.tsv, tools/level_cxx_runtime.py).
CXX_RUNTIME_SYMBOLS = (
    "__throw", "__eh_alloc", "__start_cp_handler", "__cp_push_exception", "__cp_pop_exception",
    "__uncatch_exception", "__check_eh_spec", "terminate__Fv", "unexpected__Fv", "__get_eh_info",
    "__throw_type_match_rtti", "__builtin_new", "__new_handler", "_vt$9exception",
    "_vt$9bad_alloc", "__tf9bad_alloc", "_$_9bad_alloc",
    "_vt$13bad_exception", "__tf13bad_exception", "_$_13bad_exception",
    "_vt$8bad_cast", "_$_8bad_cast", "_vt$10bad_typeid", "_$_10bad_typeid")


class BodyLinkError(Exception):
    """A condition that prevents a body from being linked (not a mismatch)."""


def read_object(path: Path) -> dict:
    """Read a little-endian MIPS32 ELF object's ``.text``, symbols and relocs.

    The other loaded sections carry their ``contents`` and their own ``relocs``
    (offset to relocation type and symbol).
    """
    data = path.read_bytes()
    if len(data) < 52 or data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 1:
        raise BodyLinkError(f"{path.name}: not a 32-bit little-endian ELF")
    (_kind, machine, _ver, _entry, _phoff, shoff, _flags, _ehsize, _phent,
     _phnum, shentsize, shnum, shstrndx) = ELF_HEADER.unpack_from(data, 16)
    if machine != 8:
        raise BodyLinkError(f"{path.name}: not a MIPS ELF")
    raw = [SECTION_HEADER.unpack_from(data, shoff + index * shentsize)
           for index in range(shnum)]
    names_at, names_size = raw[shstrndx][4], raw[shstrndx][5]
    names = data[names_at:names_at + names_size]

    sections = []
    for index, (name_at, typ, sflags, addr, offset, size, link, info,
                _align, entsize) in enumerate(raw):
        end = names.find(b"\0", name_at)
        name = names[name_at:end].decode("ascii", "replace")
        sections.append({"index": index, "name": name,
                         "type": typ, "flags": sflags, "addr": addr,
                         "offset": offset, "size": size, "link": link,
                         "info": info, "entsize": entsize})
        if typ == SHT_PROGBITS and sflags & SHF_ALLOC and name != ".text":
            sections[-1].update(contents=data[offset:offset + size], relocs={})

    symtab = next((item for item in sections if item["type"] == SHT_SYMTAB), None)
    if symtab is None:
        raise BodyLinkError(f"{path.name}: no symbol table")
    strings = sections[symtab["link"]]
    strtab = data[strings["offset"]:strings["offset"] + strings["size"]]
    step = symtab["entsize"] or ELF_SYMBOL.size
    symbols: list[dict] = []
    for at in range(symtab["offset"], symtab["offset"] + symtab["size"], step):
        name_at, value, size, info, _other, shndx = ELF_SYMBOL.unpack_from(data, at)
        end = strtab.find(b"\0", name_at)
        symbols.append({"name": strtab[name_at:end].decode("ascii", "replace"),
                        "value": value, "size": size, "bind": info >> 4,
                        "type": info & 0xF, "shndx": shndx})

    text = next((item for item in sections
                 if item["name"] == ".text" and item["flags"] & 4), None)
    if text is None:
        raise BodyLinkError(f"{path.name}: no .text section")

    relocs: list[dict] = []
    for section in sections:
        if section["type"] not in (SHT_REL, SHT_RELA):
            continue
        owner = sections[section["info"]]
        if section["info"] != text["index"] and "relocs" not in owner:
            continue
        rela = section["type"] == SHT_RELA
        entry = 12 if rela else 8
        step = section["entsize"] or entry
        for at in range(section["offset"], section["offset"] + section["size"], step):
            if rela:
                offset, info, addend = struct.unpack_from("<IIi", data, at)
            else:
                offset, info = struct.unpack_from("<II", data, at)
                addend = 0
            if owner is not text:
                owner["relocs"][offset] = info & 0xFF, info >> 8
                continue
            relocs.append({"offset": offset, "type": info & 0xFF,
                           "sym": info >> 8, "addend": addend})
    relocs.sort(key=lambda item: item["offset"])

    return {"text": data[text["offset"]:text["offset"] + text["size"]],
            "text_addr": text["addr"], "symbols": symbols, "relocs": relocs,
            "sections": sections}


def undefined_symbols(obj: dict) -> list[dict]:
    """Global undefined symbols that need a value at link time."""
    return [symbol for symbol in obj["symbols"]
            if symbol["shndx"] == SHN_UNDEF and symbol["bind"] == STB_GLOBAL
            and symbol["name"]]


def defined_functions(obj: dict) -> dict[str, tuple[int, int]]:
    """Defined global functions as name -> (value, compiled size)."""
    return {symbol["name"]: (symbol["value"], symbol["size"])
            for symbol in obj["symbols"]
            if symbol["shndx"] not in (SHN_UNDEF, SHN_COMMON)
            and symbol["type"] == STT_FUNC and symbol["name"]}


# Sections of a C++ object that may hold bytes: the entry, its constants or switch
# tables, and metadata that is not loaded or that every object has.
CXX_LOADED = (".text", ".rodata", ".reginfo")
CXX_UNWIND = (".gcc_except_table", ".data")


def require_cxx_object(obj: dict, entry: str, unwind: bool = False) -> None:
    """Require that a C++ object holds its entry function and nothing else that is loaded.

    This refuses static constructors, initialized or zeroed data, exception tables,
    virtual tables, and the out-of-line copy of an inline function or template.
    UNWIND allows the exception table and the frame record of a function that handles
    exceptions. The caller compares both with retail (cxx_unwind.py).
    """
    loaded = CXX_LOADED + (CXX_UNWIND if unwind else ())
    functions = defined_functions(obj)
    if set(functions) != {entry} or functions[entry][0] != 0:
        names = ", ".join(sorted(functions)) or "no function"
        raise BodyLinkError(f"C++ object must define {entry} at offset 0 and no other function: {names}")
    extra = sorted(section["name"] for section in obj["sections"]
                   if section["flags"] & SHF_ALLOC and section["size"]
                   and section["name"] not in loaded)
    if extra:
        raise BodyLinkError("C++ object has loaded sections besides its function: "
                            + ", ".join(extra))
    mangled = sorted(symbol["name"] for symbol in undefined_symbols(obj)
                     if re.match(r"(?:func|D)_[0-9A-Fa-f]{6,8}__", symbol["name"]))
    if mangled:
        raise BodyLinkError('address-named functions need extern "C": ' + ", ".join(mangled))


def resolve_symbols(obj: dict, imports: dict[str, int],
                    exports: dict[str, int],
                    qualified_local: dict[str, int] | None = None
                    ) -> tuple[dict[str, int], dict[str, str]]:
    """Resolve imports, exports, address names and reviewed local compiler calls."""
    qualified_local = qualified_local or {}
    helpers = {name for name in qualified_local if not ABSOLUTE_SIZE_NAME.fullmatch(name)}
    if helpers - {*SOFT_DOUBLE_HELPERS, *CXX_RUNTIME_SYMBOLS, "__muldi3", "__register_frame_info_table",
                               "__deregister_frame_info", "module_frame_table",
                               "module_frame_object", "__terminate_handler",
                               "__unexpected_handler", "terminate__Fv"}:
        raise BodyLinkError("unqualified local symbol name")
    referenced = {symbol["name"] for symbol in undefined_symbols(obj)}
    if set(qualified_local) - referenced:
        raise BodyLinkError("qualified local symbol is not referenced by object")
    if set(qualified_local) & (imports.keys() | exports.keys()):
        raise BodyLinkError("qualified local symbol collides with import/export")
    values: dict[str, int] = {}
    origin: dict[str, str] = {}
    missing: list[str] = []
    for symbol in undefined_symbols(obj):
        name = symbol["name"]
        if name in imports:
            values[name], origin[name] = imports[name], "import"
        elif name in exports:
            values[name], origin[name] = exports[name], "export"
        elif (match := ADDRESS_IN_NAME.match(name)):
            values[name], origin[name] = int(match.group(1), 16), "name-address"
        elif name in qualified_local:
            values[name], origin[name] = qualified_local[name], "qualified-local-libcall"
        else:
            missing.append(name)
    if missing:
        raise BodyLinkError(
            "unresolved external symbol(s): " + ", ".join(sorted(missing))
            + "; name them func_/D_<address>, or use a module import or export")
    return values, origin
