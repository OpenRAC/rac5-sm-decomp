"""One reviewed header may hold inline assembly, and sources may only call its helpers."""
import hashlib
from pathlib import Path
import re
import sys
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import c_source_policy as policy
import check_repository
import compile_boot_trial as boot
import level_c_gate as level
from level_source_layout import pinned_headers

ROOT = Path(__file__).resolve().parents[1]
HEADER = (ROOT / policy.HELPER_HEADER).read_text(encoding="utf-8")
INCLUDE = f'#include "ee_helpers.h" /* sha256: {policy.HELPER_HEADER_SHA256} */\n'
BODY = ("void func_000100(u128 *out, unsigned int size)\n"
        "{\n    *out = qpack(0, 0, 0, size);\n    CpuSync();\n}\n")
ASSEMBLY = "assembly or fixed-register"
# The closed list. A new helper needs its evidence in the header and a review of this rule.
HELPERS = ("CpuSync", "qpack")


def pinned(text: str) -> str:
    return f'#include "ee_helpers.h" /* sha256: {hashlib.sha256(text.encode()).hexdigest()} */\n'


def expand(header: str, source: str) -> str:
    """What a preprocessor makes of SOURCE: line markers, no comments, no directives."""
    def plain(text: str) -> str:
        text = re.sub(r"/\*.*?\*/", " ", text, flags=re.S)
        return re.sub(r"(?m)^#[^\n]*\n", "", text)
    return (f'# 1 "unit.c"\n# 1 "ee_helpers.h" 1\n{plain(header)}\n# 2 "unit.c" 2\n{plain(source)}')


class HelperPolicyTests(unittest.TestCase):
    def test_header_is_pinned_and_holds_the_closed_list_only(self):
        self.assertEqual(policy.helper_header_errors(HEADER), [])
        self.assertEqual(policy.helper_header_errors(HEADER.replace("\n", "\r\n")), [])
        code = re.sub(r"/\*.*?\*/", " ", HEADER, flags=re.S)
        self.assertEqual(tuple(re.findall(r"(\w+)\([^)]*\)\s*\{", code)), HELPERS)
        self.assertEqual(len(re.findall(r"\b(?:asm|__asm|__asm__)\b", code)), len(HELPERS))
        self.assertNotRegex(code, r'\bregister\b|__asm__[^;]*\(\s*""')
        self.assertEqual(code.count("static __inline__"), len(HELPERS))

    def test_a_source_may_include_the_header_and_call_a_helper(self):
        source = INCLUDE + BODY
        self.assertEqual(policy.policy_errors(source), [])
        self.assertEqual(policy.policy_errors(expand(HEADER, source), preprocessed=True), [])
        for folder in ("src/levels/shared", "src/levels/frontend", "src/boot"):
            staged = pinned_headers(ROOT / folder / "unit.c", source.encode())
            self.assertEqual(list(staged), ["ee_helpers.h"])

    def test_a_cxx_source_may_call_a_helper(self):
        source = INCLUDE + 'extern "C" ' + BODY
        policy.require_source(source, "unit.cc", "unit")
        policy.require_source(expand(HEADER, source), "unit.cc", "unit", preprocessed=True)

    def test_the_expanded_header_is_refused_in_a_source(self):
        # A copy in a source or in another header stays assembly, even when it is exact.
        for text in (HEADER, expand(HEADER, BODY), HEADER + BODY):
            self.assertTrue(policy.policy_errors(text))
            with self.assertRaisesRegex(ValueError, ASSEMBLY):
                policy.require_source(text, "unit.c", "unit")

    def test_every_other_assembly_stays_refused(self):
        for statement in (
            '__asm__ __volatile__("sync");',
            '__asm__ __volatile__("ei");',
            '__asm__("" : : : "memory");',
            '__asm__("" : "+r"(size));',
            'register unsigned int pin __asm__("$2");',
            '{ static __inline__ void f(void) { __asm__ __volatile__("sync"); } }',
        ):
            source = INCLUDE + BODY.replace("    CpuSync();\n", f"    {statement}\n")
            with self.subTest(statement=statement):
                self.assertTrue(policy.policy_errors(source))
                self.assertTrue(policy.policy_errors(expand(HEADER, source), preprocessed=True))

    def test_only_the_complete_unchanged_header_is_accepted(self):
        source = INCLUDE + BODY
        one = 'static __inline__ void CpuEnableInt(void) { __asm__ __volatile__("ei"); }\n'
        for changed in (
            HEADER.replace('"sync"', '"sync.p"'),
            HEADER.replace('"sync"', '"sync\\n\\tnop"'),
            HEADER.replace('"+r"(quad)', '"=r"(quad)'),
            HEADER.replace("__asm__ __volatile__(\n", "__asm__(\n"),
            HEADER.replace("qpack", "pack"),
            HEADER.replace("#endif", one + "#endif"),
            HEADER[:HEADER.index("/* qpack")] + "#endif\n",
        ):
            with self.subTest(changed=changed[-60:]):
                self.assertNotEqual(changed, HEADER)
                self.assertTrue(policy.helper_header_errors(changed))
                self.assertTrue(policy.policy_errors(expand(changed, source), preprocessed=True))
        # A second copy behind the included one is a local copy.
        twice = expand(HEADER, source) + expand(HEADER, "")
        self.assertTrue(policy.policy_errors(twice, preprocessed=True))

    def test_a_changed_header_or_pin_stops_the_check(self):
        with patch.object(policy, "HELPER_HEADER_SHA256", "0" * 64):
            policy._helper_tokens.cache_clear()
            try:
                with self.assertRaisesRegex(ValueError, "differs from its reviewed text"):
                    policy.policy_errors(expand(HEADER, BODY), preprocessed=True)
            finally:
                policy._helper_tokens.cache_clear()

    def test_repository_check_accepts_one_file_only(self):
        def check(name: str, text: str) -> list[str]:
            with tempfile.TemporaryDirectory() as directory:
                path = Path(directory) / name
                path.parent.mkdir(parents=True)
                path.write_text(text, encoding="utf-8")
                with patch.object(check_repository, "ROOT", Path(directory)), patch(
                        "subprocess.run", return_value=SimpleNamespace(stdout=name.encode() + b"\0")):
                    return check_repository.check()
        self.assertEqual(check(policy.HELPER_HEADER, HEADER), [])
        self.assertIn("reviewed text", check(policy.HELPER_HEADER, HEADER + "\n")[0])
        for name in ("src/boot/ee_helpers.h", "src/levels/frontend/ee_helpers.h", "nonmatching/boot/pack.h"):
            self.assertEqual(len(check(name, HEADER)), len(HELPERS), name)


class HelperGateTests(unittest.TestCase):
    """Both gates stage the header, check the expansion and only then start the compiler."""

    def tools(self, commands: list[str]):
        def run(command, cwd, log, stdout=None):
            commands.append(Path(command[0]).name)
            if stdout is None:
                raise RuntimeError("compiler reached")
            source = next(cwd.glob("unit.c"))
            stdout.write_text(expand((cwd / "ee_helpers.h").read_text(encoding="utf-8"),
                                     source.read_text(encoding="utf-8")), encoding="utf-8")
        return run

    def boot(self, root: Path, header: str, include: str) -> list[str]:
        source = root / "unit.c"
        source.write_text(include + BODY, encoding="utf-8")
        (root / "ee_helpers.h").write_text(header, encoding="utf-8")
        item = SimpleNamespace(name="unit", source_sha256=boot.normalized_digest(source))
        profile = {"id": "synthetic", "flags": {"cpp": [], "cc1": [], "as": []}}
        commands: list[str] = []
        with patch.object(boot, "check_profile", return_value=profile), \
             patch.object(boot.cflags, "load", return_value={}), \
             patch.object(boot, "REPLACEMENTS", (item,)), \
             patch.object(boot, "source_path", return_value=source), \
             patch.object(boot, "run", side_effect=self.tools(commands)):
            boot.compile_objects(Path("cpp"), Path("cc1"), Path("as"), root / "out", None)
        return commands

    def level(self, root: Path, header: str, include: str) -> list[str]:
        name = "src/levels/shared/unit.c"
        source = root / name
        source.parent.mkdir(parents=True, exist_ok=True)
        source.write_text(include + BODY, encoding="utf-8")
        source.with_name("ee_helpers.h").write_text(header, encoding="utf-8")
        row = {"source": name, "profile": "pinned", "as": level.BODY_ASSEMBLER,
               "source_sha256_lf": level.normalized_digest(source), "object_sha256": "0" * 64}
        args = SimpleNamespace(output_dir=root / "work", cpp=Path("cpp"), cc1=Path("cc1"),
                               gnu_as=Path("as"), jobs=1, refresh_bodies=False)
        base = {"flags": {"cc1": []}, "extra_compilers": {}}
        commands: list[str] = []
        with patch.object(level, "ROOT", root), patch.object(level, "OUTPUT", root / "out"), \
             patch.object(level.cflags, "load", return_value={}), \
             patch.object(level, "run", side_effect=self.tools(commands)):
            level.compile_body_sources([row], args, {}, {}, base, {})
        return commands

    def test_gates_accept_the_header_and_refuse_a_changed_one(self):
        changed = HEADER.replace('"sync"', '"sync.p"')
        for gate in (self.boot, self.level):
            with self.subTest(gate=gate.__name__), tempfile.TemporaryDirectory() as directory:
                root = Path(directory)
                with self.assertRaisesRegex(RuntimeError, "compiler reached"):
                    gate(root, HEADER, INCLUDE)
                # The pin of the source covers the header: another content stops the gate,
                with self.assertRaisesRegex(ValueError, "pinned header differs"):
                    gate(root, changed, INCLUDE)
                # and a new pin does not make another content acceptable.
                with self.assertRaisesRegex(ValueError, "preprocessed input: .*" + ASSEMBLY):
                    gate(root, changed, pinned(changed))


if __name__ == "__main__":
    unittest.main()
