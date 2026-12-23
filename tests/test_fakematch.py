"""FAKEMATCH marks: what a mark allows, what stays refused, and the table of every site."""
import json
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
import fakematch
import level_c_gate as level

ROOT = Path(__file__).resolve().parents[1]
UNIT = "src/levels/shared/unit.c"
ASSEMBLY = "assembly or fixed-register"
PIN = 'register int *slot __asm__("$16") = state; /* FAKEMATCH: retail keeps slot in $s0 */'
BARRIER = '/* FAKEMATCH: keeps the copy before the store */ __asm__ __volatile__("");'
BLOCK = ('/* FAKEMATCH: no C form gives this order of the two moves */\n'
         '    __asm__ __volatile__("move %0, %1\\n\\taddiu %0, %0, 1" : "=r"(next) : "r"(*state));')


def body(*statements: str) -> str:
    lines = "".join(f"    {statement}\n" for statement in statements)
    return f"int func_000100(int *state)\n{{\n    int next = 0;\n\n{lines}    *state = next;\n    return next;\n}}\n"


def expanded(source: str) -> str:
    """What the preprocessor makes of a source without macros: line markers and no comments."""
    return '# 1 "unit.c"\n' + re.sub(r"/\*.*?\*/", " ", source, flags=re.S)


class Listed:
    """A repository whose table has these sites."""

    def __init__(self, *rows: tuple[str, str], path: str = UNIT):
        self.rows = [(path, "func_000100", kind, reason) for kind, reason in rows]

    def __enter__(self):
        self.directory = tempfile.TemporaryDirectory()
        table = Path(self.directory.name) / "fakematch.tsv"
        table.write_text(fakematch.render(self.rows), encoding="utf-8")
        self.patch = patch.object(policy, "FAKEMATCH_TABLE", table)
        self.patch.start()
        return self

    def __exit__(self, *_error):
        self.patch.stop()
        self.directory.cleanup()


SITES = {
    "register": (PIN, "retail keeps slot in $s0"),
    "barrier": (BARRIER, "keeps the copy before the store"),
    "assembly": (BLOCK, "no C form gives this order of the two moves"),
}


class MarkedAssemblyTests(unittest.TestCase):
    def test_each_kind_needs_its_mark_and_its_row(self):
        for kind, (statement, reason) in SITES.items():
            source = body(statement)
            with self.subTest(kind=kind):
                with Listed((kind, reason)):
                    self.assertEqual(policy.policy_errors(source, path=UNIT), [])
                    self.assertEqual(policy.policy_errors(source, path=ROOT / UNIT), [])
                    self.assertEqual(policy.policy_errors(
                        expanded(source), preprocessed=True, path=UNIT, original=source), [])
                    # Without its path a text is an attempt, not an accepted source.
                    self.assertTrue(policy.policy_errors(source))
                    self.assertTrue(policy.policy_errors(source, path="src/levels/shared/other.c"))
                    self.assertTrue(policy.policy_errors(source, path=Path("/elsewhere/unit.c")))
                    # The preprocessed text never speaks for itself.
                    self.assertTrue(policy.policy_errors(expanded(source), preprocessed=True, path=UNIT))
                    self.assertTrue(policy.policy_errors(source, preprocessed=True, path=UNIT))
                    bare = re.sub(r"/\*.*?\*/", "", source)
                    self.assertRegex(policy.policy_errors(bare, path=UNIT)[0], "no FAKEMATCH mark")
                for rows in ((), ((kind, "another reason"),), (("ordinary", reason),)):
                    with Listed(*rows):
                        self.assertTrue(policy.policy_errors(source, path=UNIT))
                        self.assertTrue(policy.policy_errors(
                            expanded(source), preprocessed=True, path=UNIT, original=source))

    def test_a_mark_belongs_to_one_statement(self):
        reason = "keeps the copy before the store"
        mark = f"/* FAKEMATCH: {reason} */"
        with Listed(("barrier", reason)):
            for accepted in (f'{mark}\n    __asm__("");', f'__asm__(""); {mark}',
                             f'/* why */ {mark}\n    __asm__("" : : "r"(next));',
                             f'if (next)\n        {mark}\n        __asm__("");',
                             f'__asm__(""); {mark}\n    {mark}\n    __asm__("");'):
                with self.subTest(accepted=accepted):
                    self.assertEqual(policy.policy_errors(body(accepted), path=UNIT), [])
            for refused in (f'{mark}\n    next = 1;\n    __asm__("");', f'__asm__("");\n    {mark}',
                            f'{mark}\n    __asm__(""); __asm__("");', f'{mark} __asm__(""); {mark}',
                            f'next = 1; {mark}\n    __asm__("");',
                            '/* FAKEMATCH: */ __asm__("");', '/* a barrier */ __asm__("");',
                            '// FAKEMATCH: keeps the copy before the store\n    __asm__("");'):
                with self.subTest(refused=refused):
                    self.assertTrue(policy.policy_errors(body(refused), path=UNIT))

    def test_forms_that_no_mark_allows(self):
        reason = "it matches"
        mark = f"/* FAKEMATCH: {reason} */"
        rows = [(kind, reason) for kind in policy.FAKEMATCH_KINDS]
        whole = f'{{ int r; {mark} __asm__("move %0, $4\\n\\taddiu %0, %0, 1" : "=r"(r)); return r; }}'
        for source in (
                f'{mark} __asm__("");\n' + body(),
                f'{mark}\nregister int state __asm__("$16");\n' + body("next = state;"),
                f'extern "C" {{\n{mark}\n__asm__("nop");\n}}\n',
                f"int func_000100(int *state) {whole}\n",
                f"static int Move(int a) {whole}\n" + body("next = Move(*state);"),
                f"__inline__ int Move(int a) {whole}\n" + body("next = Move(*state);"),
                f"static __inline__ int Move(int a) {whole}\nint func_000100(int a) {{ return Move(a); }}\n",
                f'void func_000100(void) {{ {mark} __asm__ __volatile__("nop\\n\\tnop"); }}',
                f'void func_000100(void) {{ {mark} __asm__("nop"); {mark} __asm__("nop"); }}',
                f'#define MOVE() {mark} __asm__("move $2, $4")\n' + body("MOVE();"),
                f'#define HIDDEN __asm__\n' + body(f'{mark} HIDDEN("nop");'),
                body(f'{mark} __asm__(".word 0x40026000");'),
                body(f'{mark} __asm__("nop\\n\\t.byte 1");'),
                body(f'{mark} __asm__("1: b 1b");'),
                body(f'{mark} __asm__(".section .data");'),
                body(f'{mark} __asm__(MOVE);'),
                body(f'{mark} extern int other __asm__("func_000200");'),
                body(f'{mark} int pin __asm__("$16");'),
                body(f'{mark} register int pin __asm__("slot");'),
                body(f'{mark} register int a __asm__("$16"), b __asm__("$17");'),
                body(f'{mark} __asm__("" : "=r"(({{ __asm__("nop"); next; }})));')):
            with self.subTest(source=source), Listed(*rows):
                self.assertTrue(policy.policy_errors(source, path=UNIT))
        with Listed(*rows):
            allowed = body(f'{mark} __asm__(".set noreorder\\n\\tnop\\n\\t.set reorder");')
            self.assertEqual(policy.policy_errors(allowed, path=UNIT), [])
        with Listed(*rows, path="src/levels/shared/unit.h"):
            self.assertTrue(policy.policy_errors(body(f'{mark} __asm__("");'),
                                                 path="src/levels/shared/unit.h"))

    def test_a_static_inline_function_may_be_one_operation(self):
        helper = ("static __inline__ int Pack(int high, int low)\n{\n    int result;\n\n"
                  "    /* FAKEMATCH: the builtin function copies both words first */\n"
                  '    __asm__("pextlw %0, %1, %2" : "=r"(result) : "r"(high), "r"(low));\n'
                  "    return result;\n}\n\n")
        source = helper + body("next = Pack(state[0], state[1]);", "next += Pack(state[2], 0);")
        row = ("assembly", "the builtin function copies both words first")
        with Listed(row):
            self.assertEqual(policy.policy_errors(source, path=UNIT), [])
            self.assertEqual(policy.policy_errors(expanded(source), preprocessed=True,
                                                  path=UNIT, original=source), [])
            self.assertTrue(policy.policy_errors(source.replace("FAKEMATCH: ", ""), path=UNIT))
            # The mark at the call does not help, and a call alone does not make a function C.
            self.assertTrue(policy.policy_errors(
                helper + "int func_000100(int *state)\n{\n    return Pack(state[0], state[1]);\n}\n",
                path=UNIT))
        with Listed():
            self.assertTrue(policy.policy_errors(source, path=UNIT))
        with Listed(row, path="src/levels/shared/unit.h"):
            self.assertTrue(policy.policy_errors(helper, path="src/levels/shared/unit.h"))
        self.assertEqual(fakematch.sites(source)[0], [("Pack", *row)])

    def test_a_function_may_be_one_instruction_and_the_return_of_the_compiler(self):
        mark = "/* FAKEMATCH: retail has a nop in front of the return */"
        with Listed(("assembly", "retail has a nop in front of the return")):
            for template, good in (("nop", True), (".set noreorder\\n\\tnop\\n\\t.set reorder", True),
                                   ("sync", True), ("nop\\n\\tnop", False), ("jr $31", False)):
                source = f'void func_000100(void)\n{{\n    {mark}\n    __asm__ __volatile__("{template}");\n}}\n'
                with self.subTest(template=template):
                    errors = policy.policy_errors(source, path=UNIT)
                    self.assertEqual(errors == [], good, errors)
            bare = 'void func_000100(void)\n{\n    __asm__("nop");\n}\n'
            self.assertRegex(policy.policy_errors(bare, path=UNIT)[0], "no FAKEMATCH mark")

    def test_a_block_does_not_hand_on_control(self):
        mark = "/* FAKEMATCH: it matches */"
        with Listed(("assembly", "it matches")):
            for lines, refused in (
                    (["jr $31"], "a return"), (["nop", "jr $ra", "nop"], "a return"),
                    (["eret"], "a return"), (["jal func_000200"], "a call"), (["jalr %0"], "a call"),
                    (["bal .+8", "nop"], "a call"), (["bgezal $4, .+8", "nop"], "a call"),
                    (["syscall"], "a call"), (["j func_000200"], "a jump"),
                    (["b func_000200"], "names no distance"), (["beqz $8, 1f"], "names no distance"),
                    (["beqz $8, %l0"], "names no distance"),
                    (["beqz $8, .+8", "nop"], "leaves the block"),
                    (["nop", "bnez $8, .-8", "nop"], "leaves the block"),
                    (["bnez $8, .+6", "nop", "nop"], "leaves the block"),
                    (["bnez $8, .+12", "li $8, 0x12345678", "nop", "nop"], "leaves the block"),
                    (["\\x6ar $31"], "an escape"), (["%0"], "without the name"),
                    (["bnez $8, .+12", "li $8, 2", "nop", "nop"], None),
                    (["nop", "nop", "bnezl $8, .-0x8", "nop"], None),
                    (["break"], None), (["lw $8, 0(%0)", "movz $9, $0, $8"], None)):
                source = body(f'{mark}\n    __asm__ __volatile__("' + "\\n\\t".join(lines) + '" : : "r"(state));')
                with self.subTest(lines=lines):
                    errors = policy.policy_errors(source, path=UNIT)
                    if refused is None:
                        self.assertEqual(errors, [])
                    else:
                        self.assertRegex(" ".join(errors), refused)

    def test_preprocessed_text_adds_nothing_to_the_marked_statements(self):
        source = body(PIN, BARRIER, BLOCK)
        rows = [(kind, reason) for kind, (_statement, reason) in SITES.items()]
        text = expanded(source)

        def errors(changed: str) -> list[str]:
            return policy.policy_errors(changed, preprocessed=True, path=UNIT, original=source)
        with Listed(*rows):
            self.assertEqual(errors(text), [])
            # A branch that the preprocessor leaves out takes its statement with it.
            self.assertEqual(errors(text.replace('__asm__ __volatile__("");', "")), [])
            for changed in (
                    text.replace("*state = next;", '__asm__("nop"); *state = next;'),
                    text.replace("*state = next;", '__asm__ __volatile__(""); *state = next;'),
                    text.replace('"$16"', '"$17"'),
                    text.replace("addiu %0, %0, 1", "addiu %0, %0, 2"),
                    text.replace('"=r"(next)', '"=r"(*state)'),
                    text.replace("register int *slot", "register int slot"),
                    text + 'void other(void) { __asm__("sync"); }\n',
                    text.replace('__asm__ __volatile__("");', "", 1) + '__asm__ __volatile__("");\n'):
                with self.subTest(changed=changed):
                    self.assertNotEqual(changed, text)
                    self.assertTrue(errors(changed))

    def test_helper_headers_and_marks_work_together(self):
        header = (ROOT / policy.HELPER_HEADER).read_text(encoding="utf-8")
        source = body("CpuSync();", BARRIER)
        plain = re.sub(r"(?m)^#[^\n]*\n", "", re.sub(r"/\*.*?\*/", " ", header, flags=re.S))
        with Listed(("barrier", SITES["barrier"][1])):
            self.assertEqual(policy.policy_errors(plain + expanded(source), preprocessed=True,
                                                  path=UNIT, original=source), [])
            self.assertTrue(policy.policy_errors(
                plain.replace('"sync"', '"sync.p"') + expanded(source), preprocessed=True,
                path=UNIT, original=source))

    def test_accepted_cxx_source(self):
        source = ('extern "C" {\nint func_000100(int *state)\n{\n    int next = *state;\n'
                  f"    {BARRIER}\n    return next + 1;\n}}\n}}\n")
        path = "src/levels/shared/unit.cc"
        with Listed(("barrier", SITES["barrier"][1]), path=path):
            policy.require_source(source, path, "unit")
            policy.require_source(expanded(source), path, "unit", preprocessed=True, original=source)

    def test_a_table_with_another_header_is_refused(self):
        with tempfile.TemporaryDirectory() as directory:
            table = Path(directory) / "fakematch.tsv"
            table.write_text("file\tfunction\treason\n", encoding="utf-8")
            with self.assertRaisesRegex(ValueError, "header"):
                policy.read_fakematch_table(table)


class GateTests(unittest.TestCase):
    """Both gates accept a listed site and stop before the compiler at every other assembly."""

    CASES = (("listed", True, None), ("not listed", False, None),
             ("a macro adds assembly", True, '__asm__("nop"); *state = next;'))

    def run_gate(self, name: str, listed: bool, added: str | None, compile_unit) -> None:
        source = body(PIN, BARRIER, BLOCK)
        rows = [(kind, reason) for kind, (_statement, reason) in SITES.items()] if listed else []
        text = expanded(source)
        if added:
            text = text.replace("*state = next;", added)

        def fake_run(command, cwd, log, stdout=None):
            if stdout is None:
                raise RuntimeError("the compiler starts")
            stdout.write_text(text)
        good = listed and added is None
        with self.subTest(case=name), Listed(*rows), \
                self.assertRaisesRegex(RuntimeError if good else ValueError,
                                       "the compiler starts" if good else ASSEMBLY):
            compile_unit(source, fake_run)

    def test_level_gate(self):
        def compile_unit(source: str, fake_run) -> None:
            with tempfile.TemporaryDirectory() as directory:
                root = Path(directory)
                (root / UNIT).parent.mkdir(parents=True)
                (root / UNIT).write_text(source, encoding="utf-8")
                row = {"source": UNIT, "source_sha256_lf": level.normalized_digest(root / UNIT),
                       "object_sha256": "0" * 64, "profile": "pinned", "as": level.BODY_ASSEMBLER}
                args = SimpleNamespace(output_dir=root / "out", cpp=Path("cpp"), cc1=Path("cc1"),
                                       gnu_as=Path("as"), jobs=1, refresh_bodies=False)
                profile = {"flags": {"cpp": [], "cc1": [], "as": []}, "extra_compilers": {}}
                with patch.object(level, "ROOT", root), patch.object(level, "run", side_effect=fake_run), \
                        patch.object(level, "require_private_output", side_effect=lambda path: path), \
                        patch.object(level.cflags, "load", return_value={}), \
                        patch.object(level, "body_object_alternates", return_value={}), \
                        patch.object(level, "select_body_assembler", return_value=(Path("as"), [])):
                    level.compile_body_sources([row], args, {}, {}, profile, {},
                                               export_dir=root / "export")
        for case in self.CASES:
            self.run_gate(*case, compile_unit)

    def test_boot_gate(self):
        def compile_unit(source: str, fake_run) -> None:
            with tempfile.TemporaryDirectory() as directory:
                root = Path(directory)
                path = root / UNIT
                path.parent.mkdir(parents=True)
                path.write_text(source, encoding="utf-8")
                item = SimpleNamespace(name="unit", source_sha256=boot.normalized_digest(path))
                profile = {"id": "synthetic", "flags": {"cpp": [], "cc1": [], "as": []}}
                with patch.object(policy, "ROOT", root), \
                        patch.object(boot, "check_profile", return_value=profile), \
                        patch.object(boot.cflags, "load", return_value={}), \
                        patch.object(boot, "REPLACEMENTS", (item,)), \
                        patch.object(boot, "source_path", return_value=path), \
                        patch.object(boot, "run", side_effect=fake_run):
                    boot.compile_objects(Path("cpp"), Path("cc1"), Path("as"), root / "out", None)
        for case in self.CASES:
            self.run_gate(*case, compile_unit)


SOURCE = """\
#define GROUP(x)      \\
    do { /* FAKEMATCH: the group holds one call */ \\
        Call(x);      \\
    } while (0)

/* FAKEMATCH: the unread value moves the first load. */
static __inline__ int Helper(int *state)
{
    return *state;
}

int func_000100(int *state)
{
    int next = Helper(state);

    do { /* FAKEMATCH: the group has no code
          * of its own */
        next++;
    } while (0);
    GROUP(next);
    /* FAKEMATCH: keeps next in $s0 */
    __asm__("" : : "r"(next));
    return next; /* the word FAKEMATCH alone is no mark */
}
"""


class TableTests(unittest.TestCase):
    def test_sites_have_their_function_kind_and_reason(self):
        found, problems = fakematch.sites(SOURCE)
        self.assertEqual(problems, [])
        self.assertEqual(found, [
            ("func_000100", "ordinary", "the group holds one call"),
            ("Helper", "ordinary", "the unread value moves the first load"),
            ("func_000100", "ordinary", "the group has no code of its own"),
            ("func_000100", "barrier", "keeps next in $s0")])

    def test_wrong_marks_are_reported(self):
        for comment in ("/* FAKEMATCH: */", "/* Fakematch: steers */", "// FAKEMATCH: steers",
                        "/* see FAKEMATCH: steers */"):
            with self.subTest(comment=comment):
                found, problems = fakematch.sites(f"int f(void)\n{{\n    {comment}\n    return 0;\n}}\n")
                self.assertEqual(found, [])
                self.assertEqual(len(problems), 1)
                self.assertTrue(problems[0].startswith("line 3: the mark "))

    def test_a_header_counts_once_for_each_source_that_includes_it(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            shared = root / "src/levels/shared"
            shared.mkdir(parents=True)
            (root / "src/boot").mkdir()
            (shared / "slot_body.h").write_text(
                "static int Slot(int a)\n{\n    /* FAKEMATCH: a dead test */\n    if (a) ;\n    return a;\n}\n")
            (shared / "slot_outer.h").write_text('#include "slot_body.h" /* sha256: 0 */\n')
            for name in ("a", "b", "c"):
                header = "slot_outer.h" if name == "b" else "slot_body.h"
                (shared / f"{name}.c").write_text(
                    ("" if name == "c" else f'#include "{header}" /* sha256: 0 */\n')
                    + f"int func_{name}(int a) {{ return Slot(a); }}\n")
            texts = {path.relative_to(root).as_posix(): path.read_text() for path in shared.iterdir()}

            def grep(pattern: str, *options: str) -> list[str]:
                return sorted(name for name, text in texts.items() if pattern in text)
            with patch.object(fakematch, "ROOT", root), patch.object(fakematch, "git_grep", grep):
                rows, problems = fakematch.collect()
        self.assertEqual(problems, [])
        self.assertEqual(rows, [
            ("src/levels/shared/a.c", "func_a", "ordinary", "a dead test (in slot_body.h)"),
            ("src/levels/shared/b.c", "func_b", "ordinary", "a dead test (in slot_body.h)")])
        self.assertEqual(fakematch.marked_sources(rows), {row[0]: 1 for row in rows})

    def test_the_table_survives_a_round_trip_and_describes_itself(self):
        rows = sorted([("src/b.c", "f", "ordinary", 'a "quoted" reason'),
                       ("src/a.c", "g", "assembly", "the last two moves")])
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "fakematch.tsv"
            path.write_text(fakematch.render(rows), encoding="utf-8", newline="\n")
            self.assertEqual(fakematch.read_table(path), rows)
        self.assertEqual(fakematch.describe(rows), "2 FAKEMATCH sites (1 ordinary, 0 register, "
                                                   "0 barrier, 1 assembly) in 2 accepted sources")

    def test_check_compares_the_table_with_the_marks(self):
        rows = [("src/a.c", "f", "ordinary", "a dead write")]
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "fakematch.tsv"
            path.write_text(fakematch.render(rows), encoding="utf-8", newline="\n")
            with patch.object(fakematch, "TABLE", path):
                with patch.object(fakematch, "collect", return_value=(rows, [])):
                    self.assertEqual(fakematch.check(), [])
                with patch.object(fakematch, "collect", return_value=([], ["src/a.c: line 1: x"])):
                    self.assertEqual(len(fakematch.check()), 2)

    def test_repository_table_is_current(self):
        self.assertEqual(fakematch.check(), [])
        for row in fakematch.read_table():
            self.assertTrue((ROOT / row[0]).is_file(), row)
            self.assertIn(row[2], policy.FAKEMATCH_KINDS)

    def test_repository_check_accepts_a_listed_site_only(self):
        source = body(BARRIER)

        def check() -> list[str]:
            with tempfile.TemporaryDirectory() as directory:
                root = Path(directory)
                (root / UNIT).parent.mkdir(parents=True)
                (root / UNIT).write_text(source, encoding="utf-8")
                listing = SimpleNamespace(stdout=UNIT.encode() + b"\0")
                with patch.object(check_repository, "ROOT", root), \
                        patch.object(check_repository.subprocess, "run", return_value=listing):
                    return check_repository.check()
        with Listed(("barrier", SITES["barrier"][1])):
            self.assertEqual(check(), [])
        with Listed():
            self.assertRegex(check()[0], "does not list its mark")


if __name__ == "__main__":
    unittest.main()
