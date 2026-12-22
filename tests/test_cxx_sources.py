"""C++ bodies reach the level and boot gates on their own compiler, and leave one function."""

from __future__ import annotations

import sys
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import boot_c_campaign  # noqa: E402
import cflags  # noqa: E402
import level_c_gate as gate  # noqa: E402
from level_body_link import BodyLinkError, require_cxx_object  # noqa: E402


def section(name: str, size: int = 0, flags: int = 2) -> dict:
    return {"name": name, "size": size, "flags": flags}


def symbol(name: str, shndx: int = 1, value: int = 0, kind: int = 2) -> dict:
    return {"name": name, "shndx": shndx, "value": value, "size": 8, "bind": 1, "type": kind}


def compiled(*symbols: dict, sections: tuple[dict, ...] = ()) -> dict:
    return {"sections": [section(".text", 8), section(".data"), section(".bss"),
                         section(".mdebug", 400, 0), *sections], "symbols": list(symbols)}


class CxxObjectTests(unittest.TestCase):
    def test_one_function_and_its_constants_are_accepted(self) -> None:
        require_cxx_object(compiled(symbol("func_000100"), symbol("func_000200", 0, kind=0),
                                    symbol("SND_Play__FUi", 0, kind=0),
                                    sections=(section(".rodata", 16),)), "func_000100")

    def test_anything_else_that_is_loaded_is_refused(self) -> None:
        entry = symbol("func_000100")
        for name in (".data", ".bss", ".sdata", ".ctors", ".gcc_except_table", ".eh_frame",
                     ".gnu.linkonce.t.Min__H1Zf_RCX01"):
            with self.subTest(name=name), self.assertRaisesRegex(BodyLinkError, "loaded sections"):
                require_cxx_object(compiled(entry, sections=(section(name, 4),)), "func_000100")

    def test_the_entry_is_the_only_function_and_comes_first(self) -> None:
        for symbols in ((), (symbol("other"),), (symbol("func_000100", value=8),),
                        (symbol("func_000100"), symbol("_GLOBAL_$I$table", value=8))):
            with self.subTest(symbols=symbols), \
                 self.assertRaisesRegex(BodyLinkError, "at offset 0 and no other function"):
                require_cxx_object(compiled(*symbols), "func_000100")

    def test_a_mangled_address_name_is_explained(self) -> None:
        with self.assertRaisesRegex(BodyLinkError, 'extern "C": func_000200__Fi'):
            require_cxx_object(compiled(symbol("func_000100"), symbol("func_000200__Fi", 0, kind=0)),
                               "func_000100")


class CxxGateTests(unittest.TestCase):
    SOURCE = 'extern "C" int func_000100(void) { return 1; }\n'

    def compile(self, root: Path, name: str, profile: str, text: str) -> list[list[str]]:
        """Run the body compiler with recorded commands instead of real tools."""
        path = f"src/levels/shared/{name}"
        (root / path).parent.mkdir(parents=True, exist_ok=True)
        (root / path).write_text(text, encoding="utf-8")
        row = {"source": path, "profile": profile, "as": gate.BODY_ASSEMBLER,
               "source_sha256_lf": gate.normalized_digest(root / path), "object_sha256": "0" * 64}
        args = SimpleNamespace(output_dir=root / "build/work", cpp=Path("cpp"), cc1=Path("cc1"),
                               gnu_as=Path("as"), jobs=1, refresh_bodies=True)
        commands: list[list[str]] = []

        def run(command, cwd, log, stdout=None):
            commands.append([Path(command[0]).name, *command[1:]])
            if stdout is not None:
                stdout.write_text(text, encoding="utf-8")
            elif "-o" in command:
                (cwd / command[command.index("-o") + 1]).write_bytes(b"")
        base = {"flags": {"cc1": ["-quiet"]}, "extra_compilers": {
            "prodg2953": {}, "prodg2953cxx": {"language": "c++"}}}
        extra = {"prodg2953": Path("cc1.exe"), "prodg2953cxx": Path("cc1plus.exe")}
        with patch.object(gate, "ROOT", root), patch.object(gate, "OUTPUT", root / "build/out"), \
             patch.object(gate, "require_private_output", side_effect=lambda value: value), \
             patch.object(gate.cflags, "load", return_value={
                 path: cflags.Entry("pinned", ("-fbyte-bool",))}), \
             patch.object(gate.cflags, "ROOT", root.resolve()), \
             patch.object(gate, "read_object", return_value=compiled(symbol("func_000100"))), \
             patch.object(gate, "run", side_effect=run):
            gate.compile_body_sources([row], args, extra, {}, base, {})
        return commands

    def test_a_cxx_body_uses_the_cxx_preprocessor_and_compiler(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            commands = self.compile(Path(directory), "UNIT.cc", "prodg2953cxx", self.SOURCE)
        self.assertEqual(commands, [
            ["cpp", "-lang-c++", "-D__cplusplus", "UNIT.cc"],
            ["cc1plus.exe", "-quiet", "-fbyte-bool", "UNIT.ii", "-o", "UNIT.s"],
            ["as", "-o", "UNIT.o", "UNIT.s"]])

    def test_languages_cannot_be_crossed(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            with self.assertRaisesRegex(ValueError, r"prodg2953 does not compile C\+\+"):
                self.compile(root, "UNIT.cc", "prodg2953", self.SOURCE)
            with self.assertRaisesRegex(ValueError, "prodg2953cxx does not compile C sources"):
                self.compile(root, "UNIT.c", "prodg2953cxx", "int func_000100(void) { return 1; }\n")
            with self.assertRaisesRegex(ValueError, 'needs extern "C"'):
                self.compile(root, "UNIT.cc", "prodg2953cxx", "int func_000100(void) { return 1; }\n")

    def test_a_boot_owner_can_have_a_cxx_source(self) -> None:
        name = "ps2fioClose"
        self.assertEqual(boot_c_campaign.source_path(name).name, "ps2fioClose.c")
        with patch.object(boot_c_campaign, "CXX_SOURCES", frozenset({name})):
            self.assertEqual(boot_c_campaign.source_path(name).name, "ps2fioClose.cc")
            # The owner is accepted, so the renamed source has to exist.
            with self.assertRaisesRegex(ValueError, "accepted boot source is missing"):
                boot_c_campaign.accepted_replacements()


if __name__ == "__main__":
    unittest.main()
