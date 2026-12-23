"""Reject instruction injection and fixed-register bindings in C/C++ inputs.

An external assembler-name label only names an ELF symbol; it emits no instruction.
Such labels are allowed on file-scope declarations for retail C++ linkage names.
A reviewed public runtime-library target primitive (GCC longlong.h's __mips__
umul_ppmm) is accepted only in its exact upstream form: its template and
constraints are fixed and its operands are plain C expressions.
The compiler gate also checks preprocessed input so macros cannot hide assembly.

The reviewed EE helpers are the other exception, as in OpenRAC/rac1-decomp,
OpenRAC/rac2-decomp and OpenRAC/rac3-decomp: a source may call an inline function of
``ee_helpers.h`` and a boot source also one of ``ee_boot_helpers.h``. The assembly stays
in these two files, whose texts are pinned here. No source and no other header may hold
a copy of them; preprocessed input may hold each complete, unchanged header once, which
is what including it gives.

A C++ source (``.cc``) also defines exactly one external function, in ``extern "C"``:
the retail linker symbol is then the name in the source, as in the C sources, and
calls keep the address names that the gates resolve. Inline functions, templates and
class members serve that function and may not leave code of their own in the object
(level_body_link.require_cxx_object).
"""
from __future__ import annotations

import functools
import hashlib
import re
from pathlib import Path, PurePath
from typing import NamedTuple

TOKEN = re.compile(
    r'(?P<comment>/\*.*?\*/|//[^\n]*)|'
    r'(?P<string>"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\')|'
    r'(?P<word>[A-Za-z_$][A-Za-z0-9_$]*)|(?P<other>\S)', re.S)
ASM_NAMES = {"asm", "__asm", "__asm__"}
SYMBOL = re.compile(r'"[A-Za-z_][A-Za-z0-9_.$]*"\Z')
# The two headers with reviewed inline assembly: one for all sources, one for the boot
# alone, so that a new boot helper leaves the pins of the level sources as they are.
# Their helpers are a closed list (tests/test_ee_helpers.py): a change of a file needs a
# new pin here and in every source that includes it.
HELPER_HEADER = "src/levels/shared/ee_helpers.h"
BOOT_HELPER_HEADER = "src/boot/ee_boot_helpers.h"
HELPER_HEADERS = {
    HELPER_HEADER: "10233a136b16ce7121ad53f6839d0715e759085c8b166cb19bbd432f66530032",
    BOOT_HELPER_HEADER: "72629ebad8d04a1297e7c2af7cbab6970a7ea6dc8f9ade063fcb9d63e73dc4d1",
}
# Public runtime-library target primitives retained unchanged from their upstream
# source, as AGENTS.md allows: (template, output constraints, input constraints).
# GCC longlong.h's __mips__ umul_ppmm is one multu that writes LO and HI.
RUNTIME_PRIMITIVES = (
    ('"multu %2,%3"', ('"=l"', '"=h"'), ('"d"', '"d"')),
)


def _operand_end(tokens: list, at: int) -> int | None:
    """Index after the parenthesized C operand that starts at TOKENS[AT]."""
    if at >= len(tokens) or tokens[at][0] != "(":
        return None
    depth = 0
    for index in range(at, len(tokens)):
        match = tokens[index]
        value = match[0]
        if (match.lastgroup == "string" or value in ASM_NAMES
                or value in ("{", "}", ";", "#")):
            return None
        if value == "(":
            depth += 1
        elif value == ")":
            depth -= 1
            if depth == 0:
                return index + 1
    return None


def _operands_end(tokens: list, at: int, constraints: tuple[str, ...]) -> int | None:
    """Index after `"c" (expr), ...` operands with exactly these constraints."""
    for number, constraint in enumerate(constraints):
        if number:
            if at >= len(tokens) or tokens[at][0] != ",":
                return None
            at += 1
        if at >= len(tokens) or tokens[at][0] != constraint:
            return None
        end = _operand_end(tokens, at + 1)
        if end is None:
            return None
        at = end
    return at


def runtime_primitive(tokens: list, index: int) -> bool:
    """Whether the asm word at TOKENS[INDEX] starts a reviewed upstream primitive."""
    for template, outputs, inputs in RUNTIME_PRIMITIVES:
        at = index + 1
        if [item[0] for item in tokens[at:at + 3]] != ["(", template, ":"]:
            continue
        end = _operands_end(tokens, at + 3, outputs)
        if end is None or end >= len(tokens) or tokens[end][0] != ":":
            continue
        end = _operands_end(tokens, end + 1, inputs)
        if end is not None and end < len(tokens) and tokens[end][0] == ")":
            return True
    return False


SYNTHETIC_PROBES = {"RAC5_WITNESS_PADDING", "RAC5_padding_sentinel"}
# Every diagnostic below needs a word token equal to one of ASM_NAMES or
# SYNTHETIC_PROBES, so a text containing none of these substrings has none.
_TRIGGERS = ("asm", "RAC5_")


def helper_header_errors(source: str, name: str = HELPER_HEADER) -> list[str]:
    """Diagnostics for the text of the reviewed helper header NAME itself."""
    text = source.replace("\r\n", "\n")
    if hashlib.sha256(text.encode("utf-8")).hexdigest() != HELPER_HEADERS[name]:
        return ["the EE helper header differs from its reviewed text"]
    return []


@functools.lru_cache(maxsize=None)
def _helper_tokens(name: str) -> tuple[str, ...]:
    """Tokens that the reviewed helper header NAME leaves after preprocessing."""
    path = Path(__file__).resolve().parent.parent / name
    text = path.read_text(encoding="utf-8")
    problems = helper_header_errors(text, name)
    if problems:
        raise ValueError(f"{name}: {problems[0]}")
    text = re.sub(r'(?m)^[ \t]*#[^\n]*', '', text)
    return tuple(match[0] for match in TOKEN.finditer(text) if match.lastgroup != "comment")


def _without_helper_headers(tokens: list) -> list:
    """TOKENS of preprocessed input without one complete, unchanged copy of each helper header."""
    for name in HELPER_HEADERS:
        header = _helper_tokens(name)
        for at in range(len(tokens) - len(header) + 1):
            if all(tokens[at + index][0] == value for index, value in enumerate(header)):
                tokens = tokens[:at] + tokens[at + len(header):]
                break
    return tokens


def policy_errors(source: str, *, preprocessed: bool = False) -> list[str]:
    """Return source-line diagnostics, ignoring comments and literal contents.

    PREPROCESSED input may contain the reviewed helper headers; a source may only include them.
    """
    # C joins escaped newlines before tokenization, including inside identifiers.
    text = re.sub(r'\\\r?\n', '', source)
    # Fast path, checked after the join so `as\<newline>m` is still caught.
    if not any(trigger in text for trigger in _TRIGGERS):
        return []
    # Line markers and includes do not belong to the following declaration.
    # Keep macro definitions visible; expanded input is checked again by the gate.
    text = re.sub(r'(?m)^[ \t]*#[ \t]*(?:(?:line[ \t]+)?\d+|include\b)[^\n]*', '', text)
    tokens = [m for m in TOKEN.finditer(text) if m.lastgroup != "comment"]
    if preprocessed:
        tokens = _without_helper_headers(tokens)
    depth = 0
    start = 0
    problems = []
    for index, match in enumerate(tokens):
        value = match[0]
        if match.lastgroup == "word" and value in SYNTHETIC_PROBES:
            line = text.count('\n', 0, match.start()) + 1
            problems.append(f"line {line}: synthetic alignment probes belong in private experiments")
        if match.lastgroup == "word" and value in ASM_NAMES:
            prefix = [item[0] for item in tokens[start:index]]
            suffix = [item[0] for item in tokens[index + 1:index + 5]]
            # Only a declaration's assembler label, never a global asm statement,
            # local asm, volatile asm, extended operands or a register variable.
            symbol_label = (
                depth == 0 and len(prefix) >= 2 and "register" not in prefix
                and "#" not in prefix and prefix[-1] not in ("=", ",", ":")
                and len(suffix) == 4 and suffix[0] == "(" and suffix[2:] == [")", ";"]
                and SYMBOL.fullmatch(suffix[1]) is not None
            )
            if not symbol_label and not runtime_primitive(tokens, index):
                line = text.count('\n', 0, match.start()) + 1
                problems.append(f"line {line}: inline/global assembly or fixed-register binding is not C evidence")
        if match.lastgroup != "other":
            continue
        if value == "{":
            depth += 1
        elif value == "}":
            depth -= 1
            if depth == 0:
                start = index + 1
        elif value == ";" and depth == 0:
            start = index + 1
    return problems


CXX_SUFFIX = ".cc"
SOURCE_SUFFIXES = (".c", CXX_SUFFIX)
INTERNAL = {"static", "inline", "__inline", "__inline__", "template"}


class Definition(NamedTuple):
    """One function definition at file or namespace scope of a C++ source."""

    name: str
    internal: bool
    c_linkage: bool


def is_cxx(path: str | PurePath) -> bool:
    return PurePath(path).suffix == CXX_SUFFIX


def _without_attributes(tokens: list[str]) -> list[str]:
    """Drop each ``__attribute__((...))``: its parentheses are not parameters."""
    out: list[str] = []
    depth = 0
    skipping = False
    for token in tokens:
        if skipping:
            depth += (token == "(") - (token == ")")
            skipping = depth > 0
        elif token in ("__attribute__", "__attribute"):
            skipping = True
        else:
            out.append(token)
    return out


def cxx_definitions(source: str) -> list[Definition]:
    """Functions that a C++ source defines outside classes, in source order."""
    text = re.sub(r'\\\r?\n', '', source)
    text = re.sub(r'(?m)^[ \t]*#[^\n]*', '', text)
    tokens = _without_attributes([match[0] for match in TOKEN.finditer(text)
                                  if match.lastgroup != "comment"])
    found: list[Definition] = []
    linkage = [False]  # one entry per open extern "C" or namespace block
    declared: set[str] = set()  # a definition takes the linkage of an earlier declaration
    statement: list[str] = []
    depth = 0  # braces inside a class, an initializer or a function body
    function = False
    for token in tokens:
        if depth:
            depth += (token == "{") - (token == "}")
            if not depth and function:
                statement = []
        elif token == ";":
            if "(" in statement[1:] and (linkage[-1] or statement[:2] == ["extern", '"C"']):
                declared.add(statement[statement.index("(") - 1])
            statement = []
        elif token == "}":
            linkage.pop()
            if not linkage:
                raise ValueError("unbalanced braces")
            statement = []
        elif token != "{":
            statement.append(token)
        elif statement == ["extern", '"C"'] or statement[:1] == ["namespace"]:
            linkage.append(linkage[-1] or statement[0] == "extern")
            statement = []
        else:
            depth = 1
            head = statement[:statement.index("(")] if "(" in statement else []
            function = "operator" in head or bool(head) and "=" not in head
            if function:
                name = "operator" if "operator" in head else head[-1]
                found.append(Definition(name, bool(INTERNAL & set(head)),
                                        linkage[-1] or head[:2] == ["extern", '"C"']
                                        or "::" not in "".join(head) and name in declared))
    if depth or len(linkage) != 1:
        raise ValueError("unbalanced braces")
    return found


def cxx_entry(source: str) -> str:
    """Name of the one external function of a C++ source."""
    entries = [item for item in cxx_definitions(source) if not item.internal]
    if len(entries) != 1:
        names = ", ".join(item.name for item in entries) or "none"
        raise ValueError(f"a C++ source defines exactly one external function, found {names}")
    if not entries[0].c_linkage:
        raise ValueError(f'{entries[0].name} needs extern "C": the source names the retail symbol')
    return entries[0].name


def require_c_source(source: str, label: str, *, preprocessed: bool = False) -> None:
    problems = policy_errors(source, preprocessed=preprocessed)
    if problems:
        raise ValueError(f"{label}: " + "; ".join(problems))


def require_source(source: str, path: str | PurePath, label: str, *,
                   preprocessed: bool = False) -> None:
    """Check a C source, or a C++ source and its one external function."""
    require_c_source(source, label, preprocessed=preprocessed)
    if is_cxx(path):
        try:
            cxx_entry(source)
        except ValueError as error:
            raise ValueError(f"{label}: {error}") from error
