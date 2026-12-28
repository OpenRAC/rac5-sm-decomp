#!/usr/bin/env python3
"""Build the searchable function-role index from comments in tracked sources."""
from __future__ import annotations

import argparse
import csv
import io
from pathlib import Path
import re
import subprocess

from c_source_policy import TOKEN
from level_source_layout import definitions

ROOT = Path(__file__).resolve().parents[1]
INDEX = ROOT / "config/function_roles.tsv"
FIELDS = ("Symbol", "Name", "Kind", "Subsystem", "Confidence", "Behavior", "Evidence", "Scope")
CHOICES = {
    "Kind": ("recovered", "descriptive", "inferred"),
    "Confidence": ("high", "medium", "low"),
}
MARKER = "/* RAC5 role"
SOURCES = [f"{tree}/*.{ext}" for tree in ("src", "nonmatching")
           for ext in ("c", "cc", "cpp", "cxx")]


def parse_role(comment: str) -> dict[str, str]:
    fields = {}
    current = None
    for line in comment[len(MARKER):-2].splitlines():
        line = line.strip()
        if not line:
            continue
        if line.startswith("*   ") and current:
            fields[current] += " " + line[4:].strip()
            continue
        field, colon, value = line.removeprefix("* ").partition(":")
        if not colon or field not in FIELDS or field in fields or not value.strip():
            raise ValueError(f"invalid or repeated role field {line!r}")
        fields[field] = value.strip()
        current = field
    missing = [key for key in FIELDS if key not in fields]
    if missing:
        raise ValueError("missing role fields: " + ", ".join(missing))
    for key, allowed in CHOICES.items():
        if fields[key] not in allowed:
            raise ValueError(f"{key} must be one of {', '.join(allowed)}")
    if not re.fullmatch(r"[a-zA-Z_$][a-zA-Z0-9_$]*", fields["Symbol"]):
        raise ValueError("Symbol must be a C identifier")
    return fields


def roles(source: Path) -> list[dict[str, str]]:
    text = source.read_text(encoding="utf-8")
    if MARKER not in text:
        return []
    tokens = TOKEN.finditer(text)
    identifiers = set()
    result = []
    seen = set()
    for token in tokens:
        if token.lastgroup == "word":
            identifiers.add(token[0])
        if token.lastgroup != "comment" or not token[0].startswith(MARKER):
            continue
        fields = parse_role(token[0])
        symbol = fields["Symbol"]
        if symbol in seen:
            raise ValueError(f"duplicate role for {symbol}")
        seen.add(symbol)
        result.append(fields)
    # Check ordinary C definitions with the same reader as the level map.
    # Some BOOT wrappers use extended identifiers or macro-defined names.
    public = {name for static, name in definitions(str(source)) if not static}
    for symbol in seen:
        if symbol not in identifiers or (public and symbol not in public and "$" not in symbol):
            raise ValueError(f"role symbol {symbol!r} does not identify a function in this file")
    if public and not any("$" in symbol for symbol in seen) and public - seen:
        raise ValueError("missing role for " + ", ".join(sorted(public - seen)))
    return result


def git_paths(*args: str) -> set[str]:
    result = subprocess.run(["git", *args, "--", *SOURCES], cwd=ROOT, capture_output=True)
    if result.returncode and not (args[0] == "grep" and result.returncode == 1):
        raise ValueError(result.stderr.decode("utf-8", "replace").strip())
    return set(result.stdout.decode("utf-8").split("\0")) - {""}


def generate(base: str | None = None) -> str:
    # The index supplies tracked paths, including newly staged files. Also
    # inspect local edits made since staging, and read the current comments.
    paths = git_paths("grep", "--cached", "-l", "-z", "-F", "-e", MARKER)
    paths.update(git_paths("diff", "--name-only", "-z"))
    required = set()
    if base:
        required = git_paths("diff", "--name-only", "-z", "--no-renames",
                             "--diff-filter=ACMRT", "--end-of-options", base)
        # The initialised data has no functions (docs/build/data-in-c.md).
        required = {path for path in required if not path.startswith("src/data/")}
    output = io.StringIO()
    writer = csv.writer(output, delimiter="\t", lineterminator="\n")
    writer.writerow(["source", *(key.lower() for key in FIELDS)])
    for path in sorted(paths | required):
        source = ROOT / path
        if not source.is_file() and path not in required:
            continue
        try:
            entries = roles(source)
            if path in required and not entries:
                raise ValueError("missing RAC5 role comment (see CONTRIBUTING.md)")
        except ValueError as exc:
            raise ValueError(f"{path}: {exc}") from exc
        for entry in entries:
            writer.writerow([path, *(entry[key] for key in FIELDS)])
    return output.getvalue()


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument("--write", action="store_true", help="regenerate config/function_roles.tsv")
    mode.add_argument("--check", action="store_true", help="verify the committed index")
    parser.add_argument("--base", help="require roles in game sources changed from this Git ref")
    args = parser.parse_args()
    try:
        content = generate(args.base)
    except (OSError, ValueError) as exc:
        raise SystemExit(f"Function roles: {exc}") from exc
    if args.write:
        INDEX.write_text(content, encoding="utf-8", newline="\n")
    elif not INDEX.is_file() or INDEX.read_text(encoding="utf-8") != content:
        raise SystemExit("Stale function roles. Run python tools/function_roles.py --write")
    print(f"Function roles: {len(content.splitlines()) - 1} entries")


if __name__ == "__main__":
    main()