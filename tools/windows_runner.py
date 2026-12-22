"""Optional loader for the Windows tools of a gate that runs on Linux or WSL.

The gates start the pinned Windows compiler, assembler and linker directly, which
WSL does through its Windows interop: a new Windows process and a cross-system
file access for every call. ``--windows-runner PATH`` starts the same pinned
binaries through a loader such as wibo instead.

The loader cannot turn a wrong result into a match. Every tool still has its
pinned SHA-256, every object must equal a recorded complete-object hash and every
linked body must equal the retail bytes. The loader itself is pinned as well
(``windows_runner`` in config/boot/compiler_trial.json): another version is refused
unless ``--unpinned-tools`` records it, and such a run does not qualify a match.

Only the tools that the pin lists go through the loader: their outputs were compared
with native Windows runs and are identical. Ps2EeAs 1.8.19.316 is not in the list. It
writes uninitialized memory into the unloaded ``.mdebug`` section, so its complete
object depends on the host, and its recorded hashes are the native ones.
"""

from __future__ import annotations

import argparse
import hashlib
from functools import lru_cache
from pathlib import Path

import tool_pins

RUNNER: Path | None = None
TOOLS: frozenset[str] = frozenset()


@lru_cache(maxsize=None)
def tool_digest(path: str) -> str:
    try:
        return hashlib.sha256(Path(path).read_bytes()).hexdigest()
    except OSError:
        return ""


def add_argument(parser: argparse.ArgumentParser) -> None:
    parser.add_argument("--windows-runner", type=Path, metavar="PATH",
                        help="start the Windows tools that are qualified for it through this "
                             "pinned loader (such as wibo) instead of WSL's Windows interop")


def configure(path: Path | None, profile: dict) -> None:
    """Select the loader of this run after checking its pin; None keeps interop."""
    global RUNNER, TOOLS
    RUNNER, TOOLS = None, frozenset()
    tool_digest.cache_clear()
    if path is None:
        return
    pin = profile.get("windows_runner")
    if pin is None:
        raise ValueError("config/boot/compiler_trial.json pins no Windows loader")
    actual = hashlib.sha256(path.read_bytes()).hexdigest()
    tool_pins.check("windows runner", path, actual, pin["sha256"],
                    "the Windows loader differs from its pin")
    RUNNER, TOOLS = path.resolve(), frozenset(pin["tools"].values())


def serves(tool: str | Path) -> bool:
    """Whether the loader starts this tool, which then sees Linux paths."""
    return RUNNER is not None and tool_digest(str(tool)) in TOOLS


def command(arguments: list[str]) -> list[str]:
    """The command line that starts a tool on this host."""
    return [str(RUNNER), *arguments] if serves(arguments[0]) else arguments


def arguments() -> list[str]:
    """The option that gives a child gate process the same loader."""
    return [] if RUNNER is None else ["--windows-runner", str(RUNNER)]


def report_fields() -> dict[str, object]:
    """What a gate report says about how its Windows tools were started."""
    return {"windows_runner": None if RUNNER is None else
            {"path": RUNNER.name, "sha256": hashlib.sha256(RUNNER.read_bytes()).hexdigest()}}
