# Instructions for contributors and AI agents

Read `README.md`, `LEGAL.md` and `docs/contributing/roadmap.md` before changing this project.
This repository adopts RAC2's **evidence standard and source layout**, not its
compiler settings or level-format assumptions.

- Use only a legally obtained disc, public documentation, licensed code, and
  your own reverse engineering. Never use leaked or NDA source, Sony SDK
  source, samples or headers.
- A compiler from an SDK may be used as a private build tool; that does not
  authorize publishing source from the SDK. For reused public code, identify
  the public upstream version and file, preserve its copyright, license and
  exception notices, and describe local adaptations. A path into a local SDK
  source tree is not public provenance. Verify any SDK-bundled GNU routine
  against a public GNU release before importing it.
- Never commit disc images, retail executables, extracted levels, disassembly,
  assets, proprietary tools, build output or secrets. This includes instruction
  listings inside C comments. Keep them under the ignored local directories.
- Keep one authored definition per function in `src/`, using C or C++ only
  after the corresponding compiler profile is measured. Before parking a
  function or moving to another target, retain its best useful, publishable
  C/C++ attempt in `nonmatching/` on the contribution branch, with its measured
  difference and a reason to retry. A private scratch copy is not the shared
  record. Do not count a retained attempt as a match.
- C/C++ evidence must come from compiler-generated instructions: no global
  assembly, no raw instruction words and no edits to compiler output. Inline
  assembly, register variables and empty barriers are allowed in two cases only,
  both in working rule 6: the reviewed EE helpers, and the last steps of a
  `FAKEMATCH` in an accepted source. Provisional witnesses and public
  `nonmatching/` attempts have no such site: describe in words what a pin or a
  block would settle there. Preserve hybrid experiments privately;
  leave their retail intervals in the assembly baseline without C credit. Real
  handwritten assembly requires separate evidence and maintainer classification,
  never automatic C acceptance. The units that `config/handwritten_asm.tsv` proves
  count as finished code in the progress report, as in RAC1, RAC2 and RAC3, and
  never as C: give the exact C alone next to every percentage, and beside it the
  number of `FAKEMATCH` sites and functions. File-scope assembler-name labels on declarations
  are permitted solely to name retail ELF symbols; they must emit no instructions. A label
  that repeats the name of its own variable only steers the compiler and needs a mark.
  Public runtime-library target primitives (for example GCC's original
  `longlong.h` multiplication primitive) may be retained with their upstream
  provenance and licence, as in OpenRAC/rac1-decomp and OpenRAC/rac2-decomp;
  `tools/c_source_policy.py` accepts each reviewed primitive only in its exact
  upstream form. A primitive is not a match: its compiled bytes are checked at
  every linked place.
- Check OpenRAC/rac1-decomp and OpenRAC/rac2-decomp before rejecting a source
  method. Methods those projects accept as matching evidence are available here,
  subject to the same sourcing, provenance and strict-build checks; cite their
  rule in the pull request. As in RAC2, `volatile` belongs on hardware
  registers and memory that another context writes; anywhere else it is a
  `FAKEMATCH` (working rule 6).
- Do not infer this game's compiler, flags, function boundaries or level layout
  from RAC2. Record the evidence for each before changing the build.
- A match requires the qualified toolchain to reproduce the complete retail
  program bytes at every applicable placement. A source file compiling, a
  similar disassembly, or a masked comparison is not sufficient.
- Regenerate catalogues and progress with their tools. `tools/rel.py` and
  `tools/boot_symbols.py` generate symbol metadata, not function or progress
  claims. Never hand-edit generated claims.
- Run the relevant tests and `python tools/check_repository.py` before a
  commit. Describe what was verified and what remains provisional.
- Work on a branch for contributions. Keep game data and private paths out of
  commits and pull requests. The owner merges manually.

## Seven working rules

1. **Bounds and ownership.** Each replacement range has one owner, no overlaps
   or duplicate names. A compiled prefix or next-label interval is not proof of
   a complete function. Unknown extents remain provisional and uncounted.
2. **Explicit promotion.** Count C only when the claimed body is actually linked
   at every reviewed placement and the complete-program gates pass. Assembly
   fallback preserves the baseline but earns no C credit. One proven zero word
   of linker alignment may follow a complete body, but count only compiled
   body bytes after boundary and semantic review; promote separately.
3. **Evidence-based profiles.** Compiler routes, options and patches require a
   measured cause, known provenance and regression controls. Do not select a
   compiler just because one sample matches. Requalify affected accepted bodies.
4. **Proven names and types.** Keep reference ELF symbols stable. Descriptive
   aliases, prototypes, field sizes, offsets and signedness need evidence from
   symbols, code, callers or data. Share definitions rather than inventing layouts.
   In SNR2 modules, different named imports can all link to address zero before
   loading. Preserve the import name at each call relocation: equal linked
   instruction bytes do not justify a generic `func_000000` call or a
   contradictory prototype.
5. **Bounded experiments.** Change one hypothesis at a time. After three attempts
   with the same mismatch class, recover context, change approach or park the
   best source with its first difference and a concrete reopening condition.
6. **Original behavior and `FAKEMATCH`.** Preserve original behavior, including
   bugs, in matching work. Bug fixes and PC platform adaptations belong in
   explicitly separate work and earn no PS2 matching credit. Write the code that
   the authors probably wrote. Code that only steers the compiler is allowed as a
   last resort, always with a mark.

   **The mark.** Code that matches retail but is probably not what the authors
   wrote is a fakematch. It counts as matched C. Every site carries
   `/* FAKEMATCH: <what it does and why> */` on its line or directly above it,
   in plain words, and has a row in
   [`config/fakematch.tsv`](config/fakematch.tsv), which
   `python tools/fakematch.py --write` generates. Take the forms in this order and
   stop at the first one that is exact:

   1. plain C or C++, with the types, prototypes and inline functions that the
      evidence supports. It needs no mark;
   2. ordinary forms: an unread value, compare or call, a second write, a no-op
      expression, a `do { } while (0)` group, a dead branch, a `volatile` that no
      second writer explains;
   3. register variables (`register int x __asm__("$16")`) and empty barriers
      (`__asm__ __volatile__("")`);
   4. a small assembly block of the instructions that stay wrong, inside the C
      function or in a `static __inline__` function of the same file that is one
      such operation, with the mark at its definition. The rest stays C. A block
      holds no return, no call and no branch that leaves it.

   Name in the pull request what the earlier steps left different. A whole
   function as assembly stays forbidden here, and so does assembly at file scope,
   in a macro or in a header. The one exception is a function of a single marked
   instruction whose return the compiler writes, like the empty hooks of the
   debugger library. Do not add a form that changes nothing: the bytes
   must differ without it. Where retail itself executes the operation, the code is
   original and needs no mark ([blocker 19](docs/contributing/matching-blockers.md#blocker-19)
   draws the line).

   This rule comes from OpenRAC/rac1-decomp (`docs/contributing/style.md`),
   OpenRAC/rac2-decomp and OpenRAC/rac3-decomp (`AGENTS.md` of both). RAC3 alone
   has the steps 3 and 4; it also accepts a whole function as assembly, which is
   not taken over. The project owner decided it on 23 December 2026. It replaces
   two older sentences of this rule: "Do not add purposeless C tricks to steer code
   generation", and the one that forbade every assembly statement, register
   variable and empty barrier in a function.

   **The EE helpers.** A function may call a shared helper where retail has the
   operation and no C form gives it. The project owner took this from the same
   three projects on 23 December 2026. Such a call is no fakematch and needs no
   mark. The helpers are in two headers,
   [`ee_helpers.h`](src/levels/shared/ee_helpers.h) for all sources and
   [`ee_boot_helpers.h`](src/boot/ee_boot_helpers.h) for the boot. The list is
   closed:
   - `CpuSync()` is the `sync` instruction. RAC1, RAC2 and RAC3 have it under the
     same name.
   - `qpack()` packs a 128-bit DMA tag. RAC1 and RAC2 do **not** have it. It is an
     addition of the same kind as their quadword helpers, made because retail
     holds this block at 253 places and no C form gives it. The project owner
     accepted this addition on 23 December 2026, knowing that difference.
   - Boot only, each under its name in RAC1 (`include/common.h`) or RAC3
     (`include/cpu.h`, `include/vu0.h`): `CpuSyncP()` and `CpuEnableInt()` are
     `sync.p` and `ei`; `CpuGetGp()`, `CpuGp()`, `CpuSwapGp()`, `CpuStoreGp()`,
     `CpuLoadGp()` and `CpuSetGp()` read, store and switch `$gp`; `plzcw_asm()` is
     `plzcw` on a 32-bit register; `CpuGetCount()` reads the cycle counter.

   Their other helpers (`qcopy`, `qcopy_nc`, `qzero`, `CpuDisableInt` and
   the like) are not included, because no body here is exact
   with one so far. A new or changed helper needs a maintainer's decision, retail
   evidence in the header, operands that leave to the compiler every register that
   varies in retail, a new pin in `tools/c_source_policy.py`, and a new measurement
   of every body that calls it. Never copy a helper into another file, and never
   write its operation out in a function: call it. A helper is not a match, and
   neither is a mark: the compiled bytes are checked at every linked place.
7. **Public hygiene.** Keep scratch directories, probes, generated lists and raw
   reports private. Preserve the best useful, publishable C/C++ attempt for
   each parked function in `nonmatching/`; keep distinct useful alternatives
   under that area's `alternatives/` directory. Do not publish forbidden
   material to satisfy this rule: rewrite it as legal C/C++ or describe the
   blocker without including the private material.
   Reusable tools belong in `tools/` with tests; public text is English.
   Do not commit campaign machinery or a document per batch of work: no
   committed queues, lot registers, reservation databases, owner-local
   publication routes or merge-queue scripts. Lasting knowledge belongs in
   the matching blocker register, its measurements or an existing document. Put transient
   notes in the commit message. Do not use private working vocabulary (*wave*, *lot*,
   *campaign*, *root*, *kit*) in repository text; describe a scope and a date.

## Function roles

Document every game function you add, revise, retain or promote in `src/`
or `nonmatching/`, including BOOT, FRONTEND and shared level code. Put an
English `RAC5 role` comment in its C or C++ file using the
[contribution format](CONTRIBUTING.md#function-roles). Describe observable
behavior, evidence, uncertainty and placement scope. Keep the compiled
symbol stable. Reserve `recovered` for original names with direct evidence,
use `descriptive` for verified behavior and `inferred` for hypotheses.
A role description earns no matching credit.

Regenerate [the role index](config/function_roles.tsv) with
`python tools/function_roles.py --write` and commit it with the sources.
Run `python tools/function_roles.py --check --base origin/master` before
review. Backfill older bodies as you touch them. Recheck the affected
source pins and gates when editing a qualified source, even for comments.

## Shared blocker knowledge

Read the [matching blocker register](docs/contributing/matching-blockers.md),
its linked [measurements](docs/contributing/matching-blockers-findings.md),
the retained source and current `origin/master` before retrying. Start a
new trial when the hypothesis, input or evidence has changed.

Any contributor may edit either page in the relevant code or documentation
PR. Update the register when a diagnosis, status or reopening condition
changes. Add reusable measurements under the existing mechanism or family,
with the release, compiler/assembler profile, placement coverage, result,
remaining difference and next test. Link the actual checks and PR or
commit and distinguish a retained near miss, a local exact body, a linked
provisional witness and accepted C. Reconcile the affected entries when
a fix lands and preserve earlier measurements as dated evidence.

Keep the best useful C in `nonmatching/`. Keep game data, trial objects,
assembly and raw logs private. [Issue #98](https://github.com/OpenRAC/rac5-sm-decomp/issues/98)
preserves historical evidence. The wiki points to the repository records.
[Issue #99](https://github.com/OpenRAC/rac5-sm-decomp/issues/99) is the sole
reservation board and applies to focused blocker investigations that retry
bodies.

## Coordinating work between contributors

All contributors actively matching bodies must coordinate through the shared
GitHub issue:

https://github.com/OpenRAC/rac5-sm-decomp/issues/99

The purpose of this issue is to prevent contributors and their AI agents from
duplicating work.

This is a lightweight coordination noticeboard only. It is **not** a task
queue, campaign register, reservation database, match proof or source of truth
for completed work. The repository and `master` remain authoritative.

### Every active contributor must have one comment

Each contributor working on the project must have exactly **one persistent
coordination comment** in issue #99.

If you are beginning work and do not already have your own comment in that
issue, you are **required to create one before starting matching work**.

Each contributor edits only their own comment. Do not modify another
contributor's comment.

Do not create a new comment every time work changes. Update your existing
comment in place.

AI agents acting on behalf of a contributor must verify that their
contributor has a coordination comment before beginning or assigning matching
work. If no comment exists, create one before continuing.

### Describe only your own reservations

List only your own current reservations in your comment. Do not copy other
contributors' claims, add lists of scopes you promise not to touch, or state
that another contributor still reserves a scope. Those copies become stale
when its owner finishes or releases the work.

Before choosing work, check the other contributors' current comments for
overlap. Each contributor's own comment is the reference for that
contributor's active reservations; another person's comment does not reserve
work on their behalf. Update your own comment when you finish, release or
replace your scope.

### Scope selection and reservation limit

Reserve a manageable amount of work that you intend to attempt next. Prefer
small, clearly defined scopes rather than entire modules.

Each contributor may reserve a maximum of **500 unfinished bodies at one
time**, counted across all their active scopes, branches, worktrees and AI
agents combined. This is a per-contributor limit, not a per-agent or
per-comment limit.

Count each distinct retail body once, whatever the number of placements it
has: the 416-byte `Quat_Slerp` body is one body at twenty placements. Bodies
already accepted on current `origin/master` do not count toward the limit.

A scope may be a level module, an authored body file, a compiler profile, or
an explicit list of bodies, provided its total does not exceed the
contributor's remaining allowance. If a module holds too many unfinished
bodies, reserve a smaller sub-scope or list the specific bodies being
reserved.

Do not reserve additional bodies indirectly through broad module claims,
multiple comments, alternate branches or additional AI agents.

### Bringing existing reservations within the limit

Contributors currently reserving more than 500 unfinished bodies must update
their existing coordination comment to retain no more than 500 and explicitly
release the remainder. This requirement applies to existing reservations as
well as new ones.

Until an oversized reservation is narrowed, other contributors must request
coordination rather than assume which bodies have been released. The
contributor holding the oversized reservation must identify the retained scope
clearly; a maintainer should resolve any dispute or lack of response.

### Updating a reservation

Contributors may request additional bodies at any time, provided the
resulting active reservation never exceeds 500 unfinished bodies.

Before adding or replacing reserved bodies:

1. Fetch `origin/master` and check which bodies remain unfinished.
2. Read the current comments in issue #99 and check for overlapping
   reservations.
3. Release enough existing bodies if necessary to remain within the limit.
4. Update your one persistent coordination comment with the retained,
   released and newly reserved scopes.
5. Re-check for overlap before starting work.

A body remains reserved until its implementation reaches `origin/master` or
the contributor explicitly releases it. Local matches, local commits and open
pull requests still count toward the limit while the body remains unfinished
upstream.

### Active scopes are exclusive

Do not work inside another contributor's active scope without their explicit
agreement. Module and file claims include their unfinished bodies, subject to
the 500-body limit.

An individual-body reservation does not reserve the surrounding source file.
Coordinate edits when contributors work on different bodies in the same file.

AI agents must verify their contributor's current scope and combined
reservation count before beginning or assigning matching work. Agents must
not expand a reservation beyond 500 bodies or modify another contributor's
comment.

Contributors with oversized reservations must narrow them before starting or
assigning further matching attempts. They may finish attempts already in
progress, but must not start new ones until their reservation complies with
the limit.

These rules apply to all matching work, including AI-assisted work and
matches carried from another OpenRAC decompilation.

### One open pull request per contributor

Each contributor keeps at most **one open pull request** at a time, counted
across all their branches, forks and AI agents combined.

While that pull request is open, add further work to it as new commits on
its branch: more matches, a tool, documentation, or fixes after review. Do
not open another pull request for it. Update the description so that it
lists everything the pull request contains.

Open a new pull request only after the maintainer has merged or closed the
previous one, or when the maintainer asks for a change to be split out.

AI agents must check whether their contributor already has an open pull
request before opening one. If one exists, push the work to its branch.

See [CONTRIBUTING.md](CONTRIBUTING.md#review-and-promotion) for the review steps.
Checks enforce structural invariants, not semantic truth: names/types, patch
justification, intent and original behavior still require evidence and review.
No check finds a steering form that has no mark; the reviewer looks for it.
