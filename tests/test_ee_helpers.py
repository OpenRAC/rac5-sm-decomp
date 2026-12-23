"""Two reviewed headers may hold inline assembly, and sources may only call their helpers."""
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
BOOT_HEADER = (ROOT / policy.BOOT_HELPER_HEADER).read_text(encoding="utf-8")
INCLUDE = f'#include "ee_helpers.h" /* sha256: {policy.HELPER_HEADERS[policy.HELPER_HEADER]} */\n'
BOOT_INCLUDE = (f'#include "ee_boot_helpers.h" /* sha256: '
                f'{policy.HELPER_HEADERS[policy.BOOT_HELPER_HEADER]} */\n')
BODY = ("void func_000100(u128 *out, unsigned int size)\n"
        "{\n    *out = qpack(0, 0, 0, size);\n    CpuSync();\n}\n")
BOOT_BODY = ("void func_01000100(void **slot, void *(*function)(void))\n"
             "{\n    void *old = CpuLoadGp(slot);\n    *slot = function();\n    CpuSetGp(old);\n"
             "    CpuSync();\n    CpuEnableInt();\n}\n")
ASSEMBLY = "assembly or fixed-register"
# The closed lists. A new helper needs its evidence in the header and a review of this rule.
HELPERS = ("CpuSync", "qpack")
BOOT_HELPERS = ("CpuSyncP", "CpuEnableInt", "CpuGetGp", "CpuGp", "CpuSwapGp", "CpuStoreGp",
                "CpuLoadGp", "CpuSetGp", "plzcw_asm",
                "CpuGetCount")


def pinned(text: str, name: str = "ee_helpers.h") -> str:
    return f'#include "{name}" /* sha256: {hashlib.sha256(text.encode()).hexdigest()} */\n'


def expand(header: str, source: str, name: str = "ee_helpers.h") -> str:
    """What a preprocessor makes of SOURCE: line markers, no comments, no directives."""
    def plain(text: str) -> str:
        text = re.sub(r"/\*.*?\*/", " ", text, flags=re.S)
        return re.sub(r"(?m)^#[^\n]*\n", "", text)
    return (f'# 1 "unit.c"\n# 1 "{name}" 1\n{plain(header)}\n# 2 "unit.c" 2\n{plain(source)}')


def expand_both(header: str, boot_header: str, source: str) -> str:
    """A boot source that includes both headers."""
    return expand(header, "") + expand(boot_header, source, "ee_boot_helpers.h")


class HelperPolicyTests(unittest.TestCase):
    def test_headers_are_pinned_and_hold_the_closed_lists_only(self):
        self.assertEqual(list(policy.HELPER_HEADERS),
                         [policy.HELPER_HEADER, policy.BOOT_HELPER_HEADER])
        for name, text, helpers in ((policy.HELPER_HEADER, HEADER, HELPERS),
                                    (policy.BOOT_HELPER_HEADER, BOOT_HEADER, BOOT_HELPERS)):
            with self.subTest(name=name):
                self.assertEqual(policy.helper_header_errors(text, name), [])
                self.assertEqual(policy.helper_header_errors(text.replace("\n", "\r\n"), name), [])
                code = re.sub(r"/\*.*?\*/", " ", text, flags=re.S)
                self.assertEqual(tuple(re.findall(r"(\w+)\([^)]*\)\s*\{", code)), helpers)
                self.assertEqual(len(re.findall(r"\b(?:asm|__asm|__asm__)\b", code)), len(helpers))
                self.assertNotRegex(code, r'__asm__[^;]*\(\s*""\s*[:)]')
                self.assertEqual(code.count("static __inline__"), len(helpers))
                # One register variable: CpuGp() names $gp, which is fixed for the compiler anyway.
                self.assertEqual(re.findall(r"\bregister\b[^;]*;", code),
                                 ['register void *gp __asm__("$28");'] if "CpuGp" in helpers else [])

    def test_no_helper_exists_twice(self):
        self.assertEqual(set(HELPERS) & set(BOOT_HELPERS), set())
        with self.assertRaises(KeyError):
            policy.helper_header_errors(HEADER, "src/boot/other.h")
        self.assertTrue(policy.helper_header_errors(BOOT_HEADER))

    def test_a_source_may_include_the_header_and_call_a_helper(self):
        source = INCLUDE + BODY
        self.assertEqual(policy.policy_errors(source), [])
        self.assertEqual(policy.policy_errors(expand(HEADER, source), preprocessed=True), [])
        for folder in ("src/levels/shared", "src/levels/frontend", "src/boot"):
            staged = pinned_headers(ROOT / folder / "unit.c", source.encode())
            self.assertEqual(list(staged), ["ee_helpers.h"])

    def test_a_boot_source_may_include_both_headers(self):
        source = INCLUDE + BOOT_INCLUDE + BOOT_BODY
        self.assertEqual(policy.policy_errors(source), [])
        expanded = expand_both(HEADER, BOOT_HEADER, source)
        self.assertEqual(policy.policy_errors(expanded, preprocessed=True), [])
        self.assertTrue(policy.policy_errors(expanded))
        staged = pinned_headers(ROOT / "src/boot/unit.c", source.encode())
        self.assertEqual(list(staged), ["ee_helpers.h", "ee_boot_helpers.h"])
        # The second header stands beside the boot sources: a level source cannot include it.
        with self.assertRaises(FileNotFoundError):
            pinned_headers(ROOT / "src/levels/shared/unit.c", source.encode())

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
        for changed in (
            BOOT_HEADER.replace('"$28"', '"$16"'),
            BOOT_HEADER.replace(' : "memory"', "", 1),
            BOOT_HEADER.replace('"ei"', '"di"'),
            BOOT_HEADER.replace("#endif", 'static __inline__ void CpuDisableInt(void) '
                                '{ __asm__ __volatile__("di"); }\n#endif'),
        ):
            with self.subTest(changed=changed[-60:]):
                self.assertNotEqual(changed, BOOT_HEADER)
                self.assertTrue(policy.helper_header_errors(changed, policy.BOOT_HELPER_HEADER))
                self.assertTrue(policy.policy_errors(expand_both(HEADER, changed, BOOT_BODY),
                                                     preprocessed=True))
        # A second copy behind the included one is a local copy.
        for twice in (expand(HEADER, source) + expand(HEADER, ""),
                      expand_both(HEADER, BOOT_HEADER, BOOT_BODY) + expand(BOOT_HEADER, "")):
            self.assertTrue(policy.policy_errors(twice, preprocessed=True))

    def test_a_changed_header_or_pin_stops_the_check(self):
        with patch.dict(policy.HELPER_HEADERS, {policy.HELPER_HEADER: "0" * 64}):
            policy._helper_tokens.cache_clear()
            try:
                with self.assertRaisesRegex(ValueError, "differs from its reviewed text"):
                    policy.policy_errors(expand(HEADER, BODY), preprocessed=True)
            finally:
                policy._helper_tokens.cache_clear()

    def test_repository_check_accepts_the_two_files_only(self):
        def check(name: str, text: str) -> list[str]:
            with tempfile.TemporaryDirectory() as directory:
                path = Path(directory) / name
                path.parent.mkdir(parents=True)
                path.write_text(text, encoding="utf-8")
                with patch.object(check_repository, "ROOT", Path(directory)), patch(
                        "subprocess.run", return_value=SimpleNamespace(stdout=name.encode() + b"\0")):
                    return check_repository.check()
        self.assertEqual(check(policy.HELPER_HEADER, HEADER), [])
        self.assertEqual(check(policy.BOOT_HELPER_HEADER, BOOT_HEADER), [])
        self.assertIn("reviewed text", check(policy.HELPER_HEADER, HEADER + "\n")[0])
        self.assertIn("reviewed text", check(policy.HELPER_HEADER, BOOT_HEADER)[0])
        self.assertIn("reviewed text", check(policy.BOOT_HELPER_HEADER, BOOT_HEADER + "\n")[0])
        self.assertEqual(len(check("src/levels/shared/ee_boot_helpers.h", BOOT_HEADER)), len(BOOT_HELPERS))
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
            text = source.read_text(encoding="utf-8")
            if (cwd / "ee_boot_helpers.h").exists():
                text = expand((cwd / "ee_boot_helpers.h").read_text(encoding="utf-8"), text)
            stdout.write_text(expand((cwd / "ee_helpers.h").read_text(encoding="utf-8"), text),
                              encoding="utf-8")
        return run

    def boot(self, root: Path, header: str, include: str, boot_header: str = "") -> list[str]:
        source = root / "unit.c"
        source.write_text(include + (BOOT_BODY if boot_header else BODY), encoding="utf-8")
        (root / "ee_helpers.h").write_text(header, encoding="utf-8")
        if boot_header:
            (root / "ee_boot_helpers.h").write_text(boot_header, encoding="utf-8")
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

    def test_boot_gate_accepts_both_headers_and_refuses_a_changed_one(self):
        changed = BOOT_HEADER.replace('"ei"', '"di"')
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            with self.assertRaisesRegex(RuntimeError, "compiler reached"):
                self.boot(root, HEADER, INCLUDE + BOOT_INCLUDE, BOOT_HEADER)
            with self.assertRaisesRegex(ValueError, "pinned header differs"):
                self.boot(root, HEADER, INCLUDE + BOOT_INCLUDE, changed)
            with self.assertRaisesRegex(ValueError, "preprocessed input: .*" + ASSEMBLY):
                self.boot(root, HEADER, INCLUDE + pinned(changed, "ee_boot_helpers.h"), changed)


if __name__ == "__main__":
    unittest.main()
