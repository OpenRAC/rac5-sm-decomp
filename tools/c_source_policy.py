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

A FAKEMATCH mark is the last exception (working rule 6 in AGENTS.md, taken from
OpenRAC/rac3-decomp). A function may bind a local variable to a register, use an empty
barrier or write the few instructions that stay wrong, each at a site of its own with
``/* FAKEMATCH: <what it does and why> */``, when config/fakematch.tsv lists that site. A
statement at file scope, in a macro, in a header or in a function that holds nothing else
stays refused, and so do raw words and assembler directives. Preprocessing removes the
comments, so the gates never ask the preprocessed text for a mark: they check the source
itself and then accept, beside the helper headers, only the statements that they accepted
there, token by token and in the same order.

A C++ source (``.cc``) also defines exactly one external function, in ``extern "C"``:
the retail linker symbol is then the name in the source, as in the C sources, and
calls keep the address names that the gates resolve. Inline functions, templates and
class members serve that function and may not leave code of their own in the object
(level_body_link.require_cxx_object).
"""
from __future__ import annotations

import csv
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
    HELPER_HEADER: "248f12702af0003a3cdcc75dcd71737914c578790bf07e8054580e4ffa62bb53",
    BOOT_HELPER_HEADER: "16646d3d8780706364254a98391a77efafa2fed44cd82058c9adeacf2358239f",
}
# Public runtime-library target primitives retained unchanged from their upstream
# source, as AGENTS.md allows: (template, output constraints, input constraints).
# GCC longlong.h's __mips__ umul_ppmm is one multu that writes LO and HI.
RUNTIME_PRIMITIVES = (
    ('"multu %2,%3"', ('"=l"', '"=h"'), ('"d"', '"d"')),
)
ROOT = Path(__file__).resolve().parent.parent
# The marked sites of the accepted sources. tools/fakematch.py writes and checks the table.
FAKEMATCH_TABLE = ROOT / "config/fakematch.tsv"
FAKEMATCH_FIELDS = ("file", "function", "kind", "reason")
FAKEMATCH = re.compile(r"/\*\s*FAKEMATCH:\s*(.*?)\s*\*/", re.S)
ORDINARY, REGISTER, BARRIER, ASSEMBLY = FAKEMATCH_KINDS = (
    "ordinary", "register", "barrier", "assembly")
REGISTER_NAME = re.compile(r'"\$(?:\d+|f\d+|[a-z]\w*)"\Z')
# In an assembly block: instructions and these modes of the assembler. Every other directive
# (raw words, sections, symbols) is refused.
INLINE = {"inline", "__inline", "__inline__"}
ASSEMBLER_MODES = {"noreorder", "reorder", "nomacro", "macro", "noat", "at"}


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


def repository_name(path: str | PurePath | None) -> str | None:
    """PATH relative to the repository, with forward slashes; None for a file outside it."""
    if path is None:
        return None
    path = Path(path)
    if path.is_absolute():
        try:
            path = path.relative_to(ROOT)
        except ValueError:
            return None
    return path.as_posix()


def read_fakematch_table(path: Path | None = None) -> list[dict[str, str]]:
    """The rows of config/fakematch.tsv."""
    path = path or FAKEMATCH_TABLE
    if not path.is_file():
        return []
    with path.open(encoding="utf-8", newline="") as file:
        reader = csv.DictReader((line for line in file if not line.startswith("#")),
                                delimiter="\t", quoting=csv.QUOTE_NONE)
        if tuple(reader.fieldnames or ()) != FAKEMATCH_FIELDS:
            raise ValueError(f"{path.name}: header differs from the documented schema")
        return list(reader)


@functools.lru_cache(maxsize=None)
def _listed_sites(table: Path) -> dict[str, frozenset[tuple[str, str]]]:
    """File -> its listed (kind, reason) pairs of assembly sites."""
    found: dict[str, set[tuple[str, str]]] = {}
    for row in read_fakematch_table(table):
        if row["kind"] != ORDINARY:
            found.setdefault(row["file"], set()).add((row["kind"], row["reason"]))
    return {name: frozenset(rows) for name, rows in found.items()}


def mark_reason(comment: str) -> str | None:
    """The reason of a FAKEMATCH comment on one line of text, None for any other comment."""
    match = FAKEMATCH.fullmatch(comment)
    if match is None:
        return None
    return " ".join(re.sub(r"\n[ \t]*\*(?!/)", "\n", match[1]).split()).rstrip(".")


class Assembly(NamedTuple):
    """An assembly statement or a register variable inside a function."""

    offset: int  # of the assembly word in the text
    kind: str
    text: tuple[str, ...]  # its tokens, up to the semicolon
    body: tuple[int, int]  # first and last token of the function body around it
    span: tuple[int, int]  # its first and last token
    marks: tuple[tuple[int, str], ...]  # offset and reason of the FAKEMATCH comments at it


def _statement_start(values: list[str], at: int) -> int:
    """Index of the first token of the statement around token AT, inside a function body."""
    depth = 0
    start = at
    while start > 0:
        value = values[start - 1]
        if value in (")", "]"):
            depth += 1
        elif value in ("(", "["):
            depth -= 1
        elif depth == 0 and value in ("{", "}", ";"):
            break
        start -= 1
    # A condition, a loop or a label in front of it is code of its own.
    while start < at:
        if values[start] in ("if", "while", "for", "switch") and values[start + 1] == "(":
            depth = 0
            start += 1
            while start < at:
                depth += (values[start] == "(") - (values[start] == ")")
                start += 1
                if depth == 0:
                    break
        elif values[start] in ("else", "do"):
            start += 1
        elif values[start] == "case" and ":" in values[start:at]:
            start = values.index(":", start, at) + 1
        elif values[start + 1] == ":" and values[start + 2] != ":":
            start += 2
        else:
            break
    return start


def _template(values: tuple[str, ...]) -> str | None:
    """The literal template of an assembly statement whose first token is the assembly word."""
    at = 1
    while values[at] in ("volatile", "__volatile", "__volatile__"):
        at += 1
    if values[at] != "(":
        return None
    strings = []
    for value in values[at + 1:]:
        if not value.startswith('"'):
            return "".join(strings) if strings and value in (":", ")") else None
        strings.append(value[1:-1])
    return None


def _instructions(template: str) -> tuple[list[str], str | None]:
    """The instructions of an assembly block, and what else it holds that no mark allows."""
    found = []
    if re.search(r"\\(?![nt])", template):
        return found, "an escape other than \\n and \\t"
    for line in re.split(r"\\n|;|\n", template.replace("\\t", " ")):
        line = line.split("#")[0].strip()
        if re.match(r"[\w.$]+\s*:", line):
            return found, "a label"
        words = line.split()
        if not words:
            continue
        if words[0].startswith("."):
            if not (words[0] == ".set" and len(words) == 2 and words[1] in ASSEMBLER_MODES):
                return found, f"the directive {words[0]}"
        elif re.fullmatch(r"[a-z][a-z0-9.]*", words[0]) is None:
            return found, "a line without the name of an instruction"
        else:
            found.append(line)
    return found, _way_out(found)


def _way_out(instructions: list[str]) -> str | None:
    """A return, a call or a branch by which a block hands on control, if there is one."""
    for index, line in enumerate(instructions):
        name = line.split()[0]
        if name in ("jr", "eret"):
            return "a return"
        if name in ("jal", "jalr", "jalx", "syscall") or re.fullmatch(r"b\w*all?", name):
            return "a call"
        if name == "j":
            return "a jump"
        if not name.startswith("b") or name == "break":
            continue
        # A branch may skip instructions of its own block: `.+16` is four instructions on.
        distance = re.search(r"(?:^|[\s,])\.\s*([+-])\s*(0x[0-9a-fA-F]+|\d+)$", line)
        if distance is None:
            return "a branch that names no distance inside the block"
        step = int(distance[1] + distance[2], 0)
        target = index + step // 4
        low, high = sorted((index, target))
        if (step % 4 or not 0 <= target < len(instructions)
                or not all(_one_word(item) for item in instructions[low:high])):
            return "a branch that leaves the block"
    return None


def _one_word(instruction: str) -> bool:
    """Whether the assembler makes one instruction word of it, as far as its text shows."""
    name = instruction.split()[0]
    if name in ("la", "dla", "ulw", "ulh", "ulhu", "uld", "usw", "ush", "usd"):
        return False
    if name in ("li", "dli"):
        value = re.search(r",\s*(-?(?:0x[0-9a-fA-F]+|\d+))$", instruction)
        return value is not None and -0x8000 <= int(value[1], 0) <= 0xFFFF
    return True


def _classified(values: list[str], at: int) -> tuple[str, int, int] | str:
    """(kind, first token, last token) of the assembly word at AT, or why no mark can allow it."""
    first = _statement_start(values, at)
    if ";" not in values[at:]:
        return "the statement has no end"
    last = values.index(";", at)
    text = tuple(values[first:last + 1])
    if any(value in ("{", "}") for value in text) or sum(value in ASM_NAMES for value in text) > 1:
        return "one statement holds one assembly only"
    if first == at:
        template = _template(text)
        if template is None:
            return "the template must be a literal"
        if not re.sub(r"\\[nt]|\s", "", template):
            return BARRIER, first, last
        refused = _instructions(template)[1]
        return f"a block may not hold {refused}" if refused else (ASSEMBLY, first, last)
    if values[first] != "register":
        return "an assembler name belongs to a declaration at file scope"
    label = values[at + 1:at + 5]
    if (len(label) < 4 or label[0] != "(" or label[2] != ")" or label[3] not in (";", "=")
            or REGISTER_NAME.fullmatch(label[1]) is None):
        return "a register variable names one register"
    return REGISTER, first, last


def _function_bodies(values: list[str]) -> list[tuple[int, int]]:
    """First and last token of each function body; a linkage block or a class only holds some."""
    out = []
    opened: list[int | None] = []
    for index, value in enumerate(values):
        if value == "{":
            before = [item for item in values[max(0, index - 2):index] if item != "const"]
            inside = any(item is not None for item in opened)
            opened.append(index if not inside and before[-1:] == [")"] else None)
        elif value == "}" and opened:
            start = opened.pop()
            if start is not None:
                out.append((start, index))
    return out


def _marks(text: str, tokens: list, first: int, last: int) -> tuple[tuple[int, str], ...]:
    """The FAKEMATCH comments directly before token FIRST or behind token LAST on its line."""
    found = []
    at = first - 1
    while at >= 0 and tokens[at].lastgroup == "comment":
        # A comment behind other code of its line belongs to that code.
        ahead = tokens[at - 1] if at else None
        if (ahead is not None and ahead.lastgroup != "comment"
                and "\n" not in text[ahead.end():tokens[at].start()]
                and "\n" in text[tokens[at].end():tokens[first].start()]):
            break
        found.append(tokens[at])
        at -= 1
    behind = []
    at = last + 1
    while (at < len(tokens) and tokens[at].lastgroup == "comment"
           and "\n" not in text[tokens[last].end():tokens[at].start()]):
        behind.append(tokens[at])
        at += 1
    # Between two statements of one line a comment belongs to the second one.
    if behind and (at == len(tokens) or "\n" in text[behind[-1].end():tokens[at].start()]):
        found.extend(behind)
    return tuple((match.start(), reason) for match in found
                 if (reason := mark_reason(match[0])) is not None)


def assembly_sites(text: str) -> tuple[list[Assembly], dict[int, str]]:
    """Every assembly inside a function of prepared TEXT in a form that a mark can allow.

    The second result maps the offset of each other one inside a function to what is wrong.
    """
    everything = list(TOKEN.finditer(text))
    code = [number for number, match in enumerate(everything) if match.lastgroup != "comment"]
    values = [everything[number][0] for number in code]
    bodies = _function_bodies(values)
    sites: list[Assembly] = []
    refused: dict[int, str] = {}
    for index, number in enumerate(code):
        match = everything[number]
        if match.lastgroup != "word" or match[0] not in ASM_NAMES:
            continue
        body = next((item for item in bodies if item[0] < index < item[1]), None)
        if body is None:
            continue
        if text[text.rfind("\n", 0, match.start()) + 1:match.start()].lstrip().startswith("#"):
            refused[match.start()] = "a macro may not hold it"
            continue
        result = _classified(values, index)
        if isinstance(result, str):
            refused[match.start()] = result
            continue
        kind, first, last = result
        sites.append(Assembly(match.start(), kind, tuple(values[first:last + 1]), body,
                              (first, last), _marks(text, everything, code[first], code[last])))
    refused.update(_nothing_but_assembly(values, bodies, sites))
    return [site for site in sites if site.offset not in refused], refused


def _nothing_but_assembly(values: list[str], bodies: list[tuple[int, int]],
                          sites: list[Assembly]) -> dict[int, str]:
    """Offset -> reason for the blocks of external functions without C that has an effect.

    A static inline function of the source may be one assembly operation. A call of it is
    assembly too, so it does not make the function around it C.
    """
    used = {index for site in sites for index in range(site.span[0], site.span[1] + 1)}
    blocks = {body: [site for site in sites if site.body == body and site.kind == ASSEMBLY]
              for body in bodies}
    rest = {body: [values[index] for index in range(body[0] + 1, body[1]) if index not in used]
            for body in bodies}
    helpers: dict[str, list[Assembly]] = {}
    external = []
    for body in bodies:
        head = values[_head_start(values, body[0]):body[0]]
        if "static" in head and INLINE & set(head):
            if blocks[body] and not _does_something(rest[body]):
                helpers[head[head.index("(") - 1]] = blocks[body]
        else:
            external.append(body)
    refused = {}
    for body in external:
        called = [site for name, inside in helpers.items() if name in rest[body] for site in inside]
        inside = blocks[body] + called
        if not inside or _does_something(rest[body], frozenset(helpers)):
            continue
        # The hooks of the debugger library: one instruction, and the return of the compiler.
        if not called and len(inside) == 1 and len(_instructions(_template(inside[0].text))[0]) == 1:
            continue
        refused.update((site.offset, "a function that is nothing but assembly stays original "
                                     "assembly") for site in inside)
    return refused


def _head_start(values: list[str], brace: int) -> int:
    """Index of the first token of the function definition whose body opens at BRACE."""
    at = brace
    while at > 0 and values[at - 1] not in (";", "{", "}"):
        at -= 1
    return at


def _does_something(values: list[str], assembly: frozenset[str] = frozenset()) -> bool:
    """Whether C tokens hold an assignment, a decision or a call of anything but ASSEMBLY."""
    keywords = {"return", "sizeof", "__attribute__", "__attribute"}
    return any(value in ("=", "if", "while", "for", "switch", "?")
               or value in ("+", "-") and following == value
               or following == "(" and value not in keywords | assembly
               and re.fullmatch(r"[A-Za-z_]\w*", value)
               for value, following in zip(values, [*values[1:], ""]))


def allowed_assembly(text: str, listed: frozenset[tuple[str, str]]
                     ) -> tuple[list[Assembly], dict[int, str]]:
    """The assembly of prepared TEXT with one mark each that the table lists; the rest is refused.

    LISTED holds the (kind, reason) pairs of config/fakematch.tsv for the file.
    """
    sites, refused = assembly_sites(text)
    allowed = []
    for site in sites:
        if len(site.marks) != 1:
            refused[site.offset] = ("it has no FAKEMATCH mark" if not site.marks
                                    else "it has more than one FAKEMATCH mark")
        elif not site.marks[0][1]:
            refused[site.offset] = "its FAKEMATCH mark gives no reason"
        elif (site.kind, site.marks[0][1]) not in listed:
            refused[site.offset] = "config/fakematch.tsv does not list its mark"
        else:
            allowed.append(site)
    return allowed, refused


def prepared(source: str) -> str:
    """SOURCE with joined lines and without line markers and includes."""
    # C joins escaped newlines before tokenization, including inside identifiers.
    text = re.sub(r'\\\r?\n', '', source)
    # Line markers and includes do not belong to the following declaration.
    # Keep macro definitions visible; expanded input is checked again by the gate.
    return re.sub(r'(?m)^[ \t]*#[ \t]*(?:(?:line[ \t]+)?\d+|include\b)[^\n]*', '', text)


def policy_errors(source: str, *, preprocessed: bool = False,
                  path: str | PurePath | None = None, original: str | None = None) -> list[str]:
    """Return source-line diagnostics, ignoring comments and literal contents.

    PREPROCESSED input may contain the reviewed helper headers; a source may only include them.
    PATH is the source in the repository: config/fakematch.tsv must list its marked assembly.
    Without a path no mark counts. ORIGINAL is the text that a PREPROCESSED input comes from:
    its accepted assembly statements are the only ones that the input may hold as well.
    """
    # Fast path, checked after the join so `as\<newline>m` is still caught.
    if not any(trigger in re.sub(r'\\\r?\n', '', source) for trigger in _TRIGGERS):
        return []
    text = prepared(source)
    tokens = [m for m in TOKEN.finditer(text) if m.lastgroup != "comment"]
    if preprocessed:
        tokens = _without_helper_headers(tokens)
    name = repository_name(path)
    listed: frozenset[tuple[str, str]] = frozenset()
    if name is not None and PurePath(name).suffix in SOURCE_SUFFIXES:  # never a header
        listed = _listed_sites(FAKEMATCH_TABLE).get(name, frozenset())
    known: set[int] = set()
    refused: dict[int, str] = {}
    if not preprocessed:
        allowed, refused = allowed_assembly(text, listed)
        known = {site.offset for site in allowed}
    elif listed and original is not None:
        accepted = iter([site.text for site in allowed_assembly(prepared(original), listed)[0]])
        values = [match[0] for match in tokens]
        for index, match in enumerate(tokens):
            if match.lastgroup == "word" and match[0] in ASM_NAMES:
                result = _classified(values, index)
                # The preprocessor may leave a statement out; it may not add or change one.
                if not isinstance(result, str) and tuple(values[result[1]:result[2] + 1]) in accepted:
                    known.add(match.start())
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
            if (not symbol_label and not runtime_primitive(tokens, index)
                    and match.start() not in known):
                line = text.count('\n', 0, match.start()) + 1
                detail = refused.get(match.start())
                problems.append(f"line {line}: inline/global assembly or fixed-register binding is not C evidence"
                                + (f" ({detail})" if detail else ""))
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


def require_c_source(source: str, label: str, *, preprocessed: bool = False,
                     path: str | PurePath | None = None, original: str | None = None) -> None:
    problems = policy_errors(source, preprocessed=preprocessed, path=path, original=original)
    if problems:
        raise ValueError(f"{label}: " + "; ".join(problems))


def require_source(source: str, path: str | PurePath, label: str, *,
                   preprocessed: bool = False, original: str | None = None) -> None:
    """Check a C source, or a C++ source and its one external function."""
    require_c_source(source, label, preprocessed=preprocessed, path=path, original=original)
    if is_cxx(path):
        try:
            cxx_entry(source)
        except ValueError as error:
            raise ValueError(f"{label}: {error}") from error
