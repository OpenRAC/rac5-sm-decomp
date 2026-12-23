# Contributing

Thanks for helping. The rules live in [`AGENTS.md`](AGENTS.md) and
[`LEGAL.md`](LEGAL.md); this page is the short version and the workflow.

1. **Set up.** Python 3.12 or newer, your own lawful copy of the pinned USA
   disc and, for the assembly and gate work, the toolchain: the GNU tools are
   rebuilt from public sources by `bash tools/compiler/build_gnu_ee.sh`
   ([getting the tools](docs/contributing/toolchain.md),
   [docs/build/building.md](docs/build/building.md)). The pinned USA input and the SNR2 and
   boot metadata are verified: **1,687** narrowly accepted boot placements
   (475,304 bytes), one 476-byte frontend function, two shared level
   functions and, counted separately, 107,988 accepted level-body placements.
   The level compiler profiles, the complete function catalogue and
   the game-wide progress build remain open.
2. **Choose a scope.** Check the open issues and pull requests, and keep one
   comment in the [coordination issue](https://github.com/OpenRAC/rac5-sm-decomp/issues/99)
   that lists your own reservations; there is no automated matching queue. The
   [matching blocker register](docs/contributing/matching-blockers.md) records
   current diagnoses and reopening conditions. Add measured results to the
   [findings](docs/contributing/matching-blockers-findings.md) in the relevant PR.
3. **Match.** Once the applicable compiler, program format and function
   boundary are qualified, write matching C or C++ in `src/`, with one
   definition per function. Before parking a function, commit its best useful,
   publishable C/C++ body in `nonmatching/` and explain its measured difference
   and reopening condition. Add the [function role](#function-roles) and
   regenerate its index before submitting the change.
4. **Check.** Run `python tools/check_source.py` for the public source and
   progress checks. It runs without a disc or private tools.
   Regenerate metadata and progress with the relevant tool; never hand-edit
   generated tables or progress claims. After a regenerated snapshot,
   `python tools/check_doc_figures.py --write` carries the new totals into the
   documents that restate them.
5. **Open a pull request.** Branch from `master` of your fork, use short,
   focused commits, and include your input version, evidence, commands,
   results and remaining limitations in the description. Keep **one open
   pull request** at a time: while it is open, push further work to its
   branch as new commits instead of opening another
   ([rule](AGENTS.md#one-open-pull-request-per-contributor)).
   **The maintainer merges accepted PRs manually.**

For a game-derived finding, verify your own lawful USA disc against
`config/target.json` and identify the exact program, address, method and
uncertainty. Share a measured hypothesis in an issue or a focused change to
the tools or documentation. Do not add guessed function matches or claim
progress from symbol names.


## Rules

- **Sources.** Use the retail programs of your own disc, compatible open-source
  code under its licence, public decompilations and tools, and public hardware
  documentation. Never use Sony's SDK source, samples or headers, or leaked or
  NDA material, not even as a reference ([LEGAL.md](LEGAL.md)).
- **Never commit game data**: ISO images, retail programs, level modules,
  assembly listings, build output or the proprietary toolchains. They stay in
  ignored places.
- **Never post game data either**, not in an issue, a pull request, the
  Discord or anywhere else, including files a tool generated from your own copy
  of the disc. Describe what you see in words; retail bytes are not.
- **Plain C first.** No global assembly, no raw instruction words and no patched
  compiler output to force a match. Hybrid
  experiments stay private, and their original instructions remain in the
  assembly baseline with no C credit. [Working rule 6](AGENTS.md#seven-working-rules)
  has two exceptions, both from OpenRAC/rac1-decomp, OpenRAC/rac2-decomp and
  OpenRAC/rac3-decomp:
  - A function may call a reviewed helper of
    [`ee_helpers.h`](src/levels/shared/ee_helpers.h), a boot function also one of
    [`ee_boot_helpers.h`](src/boot/ee_boot_helpers.h). Include the header with its
    pin, `#include "ee_helpers.h" /* sha256: ... */`, and leave the assembly in it.
  - Code that only steers the compiler is a **`FAKEMATCH`**: a last resort, in the
    order ordinary form, register variable or empty barrier, small assembly block. Write
    `/* FAKEMATCH: <what it does and why> */` at every site and run
    `python tools/fakematch.py --write`. The function counts as matched C, and
    every percentage names the number of such sites and functions.

  A declaration may use an assembler-name
  label for a retail ELF symbol (including C++ names); this names a symbol and
  does not emit instructions. The repository check and the boot and level gates
  enforce these rules, including a check of the preprocessed input.
- **C++ where it is natural.** A `.cc` source selects the pinned C++ compiler
  (`prodg2953cxx`), follows the rules above and defines one external function in
  `extern "C"`. Inline functions, templates and class members may serve it, but the
  object may hold nothing else that is loaded
  ([rules](docs/compiler/compiler-status.md#one-command-line-for-the-level-code-c-and-short-loops-22-december-2026)).
- **A function is matched only when the complete retail program bytes
  reproduce at every applicable placement.** The boot-only scope and its
  remaining caveats are documented in
  [`docs/gates/boot-match-scope.md`](docs/gates/boot-match-scope.md).
- **One flag set per source file**, in
  [`config/cflags.txt`](config/cflags.txt); never per function.
- **Keep scratch work private.** `scratch/`, `_scratch*/`, personal disc
  paths, generated screening output and toolchain experiments stay out of Git.
  Keep useful variants under `nonmatching/` with their provenance, without
  turning them into matching credit.

## Function roles

Document each new or edited game function, including retained attempts,
alternatives and promotions. Write the comment once in the source file.
The [searchable index](config/function_roles.tsv) is generated from it.
Keep existing licence notices and matching notes. For a shared source,
describe the common behavior once and state which copies were checked.

```c
/* RAC5 role
 * Symbol: func_1D9570
 * Name: FindNextOccupiedSlotValue
 * Kind: descriptive
 * Subsystem: Table traversal
 * Confidence: high
 * Behavior: Scans up to seven slots from the saved cursor. Records each
 *   visited index and advances with wraparound before returning the first
 *   non-null value. Returns null if all seven slots are empty.
 * Evidence: The loop updates previous and next before the result test.
 *   The type of object stored in each slot still needs caller evidence.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1D9570, one isolated link
 */
```

Use the defined C/C++ identifier for `Symbol` and a readable label for
`Name`. Keep the label separate from the compiled symbol. Give the release,
program, address or module offset and known placement scope. Describe the
inputs, state changes and return value that matter to a reader. Cite a
caller, callee, symbol, table or observed side effect. Record gaps explicitly.

| Kind | When to use it |
| --- | --- |
| `recovered` | The original name is attested. Identify its source and address correspondence. |
| `descriptive` | The name summarizes behavior established by code and data. |
| `inferred` | The proposed role is tentative. State what would confirm it. |

Use `high`, `medium` or `low` confidence for the role. When only the
mechanism is known, describe that mechanism and leave the wider purpose
open. Keep byte comparisons and reopening conditions in the matching notes.
A nonmatching function can have well-established behavior.

Stage new source files so Git can find them. Run
`python tools/function_roles.py --write`, review the generated rows, then
stage the index and run `python tools/function_roles.py --check --base origin/master`.
The PR check covers added and modified C/C++ body files. Existing files
enter the index as they are documented. A move or promotion carries its
comment to the new path. A change to a pinned source also needs refreshed
source hashes and the applicable gate. Reviewers check the interpretation
and the evidence, including any proposed original name.

## Shortlist USA level candidates

Use the tracked shape catalogue to find a few candidates by size, module count
or symbol lead. This report runs with Python and the public checkout.

```sh
python tools/level_candidate_report.py --max-size 200 --min-modules 2 --limit 3
```

The address identifies the catalogue representative. `rep C` flags one that
already has accepted C when a shape is partially matched. The module count covers all
modules with that shape, and `left` uses the catalogue's per-module
multiplicity. Review function bounds, prior attempts in `nonmatching/` and the
[blocker register](docs/contributing/matching-blockers.md). Check
[issue #99](https://github.com/OpenRAC/rac5-sm-decomp/issues/99) before reserving work.

Use `--named` to require a symbol lead, `--json` for machine-readable output, or
`--check-status progress/status.json` to check the totals against the snapshot.

## Start from the call-graph frontier

A body whose local callees are all accepted C is easier to match: the callees'
accepted sources give its call contracts, including the return types that
decide `v0`/`v1` use after a call. This report needs your pinned disc:

```sh
python tools/level_call_frontier.py PINNED_ISO --max-size 600 --min-placements 10
```

It lists one placement per unmatched masked body, with the number of
placements that share it, and writes the full table with each callee's accepted
source to `build/level-call-frontier.tsv`. It screens out two kinds of entries
before they cost an attempt:

- `tail`: the body restores the stack before allocating it. A data pointer,
  such as an exception table entry, points into the end of another function;
  this is not a function start, although the candidate inventory lists it as
  `pointer_only`.
- blocker signatures: VU0 coprocessor words, callee-saved quadword stores to
  the stack ([blocker 03](docs/contributing/matching-blockers.md#blocker-03)),
  a `por` zero feeding a quadword store ([blocker 16](docs/contributing/matching-blockers.md#blocker-16)),
  and bodies classified in `config/handwritten_asm.tsv`.

Add `--all` to see the screened bodies. Short leaf entries can still be the
shared tail of a `switch` whose cases branch into them; check the code before
them. The report does not know about open pull requests, so check those and
[issue #99](https://github.com/OpenRAC/rac5-sm-decomp/issues/99) before
starting. Matching one body of the frontier can move its callers onto it.

## Preserve measured properties during corrections

For bounded source search, see the [level-C permuter backend](docs/contributing/permuter.md).
For field-layout proposals from an existing known structure, see
[Ghidra structure recovery](docs/contributing/ghidra-structure-recovery.md).
Both are optional development tools; their output does not grant matching credit.

For automated source refinement, compare a measured baseline with the next
candidate using [`tools/candidate_regression_guard.py`](tools/candidate_regression_guard.py).
The input must come from trusted compiler and behavioral checks, rather than
claims made by a code generator. The tool does not run those checks itself.

Each JSON evaluation contains `target_id`, `reference_sha256`, `contract_sha256`,
`source_sha256`, an optional `byte_diff_words`, and a `checks` object. Check values
are `pass`, `fail` or `unknown`. The required check names are `source_policy`,
`toolchain_pins`, `entry_identity` and `named_imports`; add the named behavioral
properties actually measured. The contract digest must identify the reference
placements and bindings, compiler route, test domain and check definitions.
Changed contracts or check sets require a new baseline.

```sh
python tools/candidate_regression_guard.py baseline.json candidate.json
```

A property that passed must keep passing: a smaller instruction difference cannot
override its regression, and an unknown result is not a pass. An improvement
permits further local work only; no decision grants matching credit or replaces
the type, boundary, placement and complete-program reviews.

With `--restore --baseline-source baseline.c --working-source candidate.c
--archive-dir rejected`, a rejected candidate is retained before the working file
is restored. Both sources must match their measured hashes. Use a single writer:
the stale-source check is not a cross-process lock. An integrating worker must
also restore the corresponding recipe and measurement, rather than attach the
rejected candidate's measurement to the restored source. A successful command exit means that the comparison ran;
read its `decision` field to determine the outcome.

## Checking documentation links

Run `python tools/check_doc_links.py` to check relative Markdown destinations in
`README.md`, `LEGAL.md`, `CONTRIBUTING.md` and `docs/**/*.md`. It needs only
Python's standard library and no game inputs. Diagnostics use repository-relative
source paths and line numbers; exit status is 1 when a destination is missing or
outside the repository, otherwise 0. Existing directories are valid destinations.

`python tools/check_doc_figures.py` also needs no game input. It checks that the
current totals restated in the progress, contributing, compiler and gate documents
equal `progress/status.json` and `config/boot/witness_boundaries.tsv`, and that
tracked Markdown other than `AGENTS.md` avoids the private working terms *wave*,
*lot* and *kit*. Dated measurements are history and are not checked. When a
listed sentence is reworded, update its pattern in the tool's `CLAIMS`.

The scanner supports inline links/images, balanced parentheses, angle-delimited
paths and single-line reference definitions (full, collapsed and shortcut uses).
It decodes URL escapes and HTML entities, and ignores query strings and fragments
when checking existence. External URLs, site-absolute paths and anchor-only links
are skipped. Code spans, standalone fenced/indented code and HTML comments are
ignored. This is not a complete CommonMark parser: nested block containers,
multiline reference definitions and HTML links are outside its scope. It does not
verify anchors, external resources, spelling case on case-insensitive filesystems,
or whether a linked file supports the surrounding claim.

This is a manual audit tool, not a CI gate. Review each finding before changing
a reference; a missing historical source is not evidence for a replacement path.

## Checking text encoding

Run `python tools/check_text_encoding.py` to check every tracked text file for
invalid UTF-8 and for double encoding, where UTF-8 bytes were read as
Windows-1252 or Latin-1 and saved again (an en dash then shows as three
characters: a circumflexed `a`, a euro sign and a quotation mark). It
reports a run only when re-encoding it yields one valid UTF-8 character, so
correct accented text passes. `--fix` repairs those runs in place; invalid
UTF-8 must be corrected by hand. CI runs this check.

## Review and promotion

For boot candidates, run the [promotion audit](docs/gates/boot-promotion.md) after the
complete private gate. It explains each owner's mechanical blockers and creates
a shortlist for semantic review; it never accepts a function automatically.

Use the seven rules in `AGENTS.md` throughout a small, coherent change:

- Identify the program, reference symbol and owned byte range before editing.
  Account for padding, aliases, callees and any bytes following a compiled body.
  Keep uncertain boundaries provisional; neither a terminal call nor a matching
  prefix proves a complete retail function.
- Promotion is a separate reviewed step. Show that the accepted source supplies
  the claimed range, not the retained assembly baseline. Recompile with the pinned
  profile and run the complete-program gate at every applicable placement after
  integration. Record the tested commit and real output. If inputs change, repeat
  the affected gates; a failed run must not preserve a previous passing claim.
- Justify every compiler/profile change using a classified mismatch and source
  provenance. Keep source and object controls from the previous qualified profile;
  check that wrong tools, flags or inputs are rejected. Recompile all affected
  accepted bodies before changing qualification. A patch to compiler source is
  different from inserting dead C operations or editing emitted instructions.
- Preserve the reference linker symbol when giving C a descriptive alias. Recover
  prototypes from both callers and callees; verify layout, access width and sign
  across users before introducing a shared struct. Use target-compatible size and
  offset assertions where practical. Meaningful names and semantic correctness
  are review obligations, not facts inferred from a passing linter.
- Compare one hypothesis at a time and keep the best source. After three unchanged
  mismatch classifications, revisit types/ABI/context, choose another approach,
  or park the attempt. Record the first difference, profile, attempted shapes and
  a reopening trigger in its existing near-miss entry. Keep raw logs privately;
  no committed campaign queue or experiment ledger is needed.
- Cleanup must preserve qualified output and original behavior. Recheck affected
  callers after type/header changes. Do not fix retail bugs or introduce PC
  behavior into a matching change. Platform ports and
  deliberate behavior fixes need separate scope and validation.
- Look for code that only steers the compiler: a value that nobody reads, a second
  write, a group, a branch that is never taken. Each one is a `FAKEMATCH` site with a
  reason, or an operation that retail executes too, or it goes. Ask what the earlier steps
  of working rule 6 left different, and prefer the pull request that removes a mark.
- Keep the public change focused: named source, useful explanations, maintained
  tools and their tests. `scratch/`, `_scratch*/`, private paths, generated screening
  output and toolchain experiments stay out of Git. Preserve useful variants under
  `nonmatching/` with provenance, without turning them into matching credit.

The repository, compiler and program gates cover machine-checkable invariants.
The PR review must cover the remaining boundary, naming, ABI and behavioral evidence;
CI without game inputs is not a full-image validation.

## Working with other people

A decompilation is a big job: thousands of functions, each of which has to come
out as exactly the same bytes as the original. Nobody finishes that alone, and
nobody is competing for a prize. When another project figures out a function, it
is not a point lost for us: it is one more piece of the game that all of us now
understand. So:

- **Disagree kindly.** Projects make different choices, and that is fine. Argue
  about the code, never about the person.
- **Credit what you reuse.** If you learned something from another project, a
  file or a function, say so in the source and in the commit, and name its
  licence ([THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)).
- **Share what you find.** A symbol name, a structure, a compiler quirk: it
  helps everyone, whichever release or approach they work on.
- **Welcome newcomers.** Every one of us started out not knowing how any of this
  works. Reviewing, documenting function behavior and improving the tooling all
  help, not just writing matches.
- **Be patient with people's work.** A pull request is someone's evening.
  Review it when you can, say why it does not match, and expect the same back.

## AI-assisted contributions

Tools that write code with a model's help are welcome here; this project is
written for agents as much as for people, and `AGENTS.md` holds their rules.
Two things follow from that:

- **You are responsible for what you contribute.** A pull request written with
  an AI is yours, the same as one written by hand: it has to match retail, it
  has to follow the rules above, and you have to be able to explain it.
- **The rules do not relax for generated code.** It is still your contribution,
  and the sourcing rules apply to it exactly as they apply to anything else.

## Questions, or a problem

The [OpenRAC Discord](https://discord.gg/Sfd2B54PDG) is open to everyone, and
`info@openrac.dev` reaches the maintainers privately. If you have a question,
run into gate issues, or want to collaborate, either works. Please do not open
a public issue to report a problem with someone; write instead.
