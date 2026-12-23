# Matching blockers

Start here before retrying a mismatch or changing a compiler route. Each entry
describes the current diagnosis, where it applies, and what would justify a
retry. The [measurement records](matching-blockers-findings.md) contain the
source links, dated comparisons and experiments behind these entries.

## How to contribute

- Check current master, the retained source in `nonmatching/` and the relevant
  [measurements](matching-blockers-findings.md) before retrying. Use
  [issue #99](https://github.com/OpenRAC/rac5-sm-decomp/issues/99) to verify
  reservations for matching work.
- Add a finding under the relevant mechanism or existing family in the
  measurement records. Give the release, scope, route, hypothesis, measured
  result, first meaningful difference and remaining question. Link the source
  and the evidence from the PR or commit. Record a failed trial when it rules
  out a hypothesis.
- Update this page when evidence changes a diagnosis, status or reopening
  condition. Add a blocker ID when the cause and next test are distinct. Keep
  existing IDs stable across edits. Leave function-specific detail with the
  source or measurement record.
- Any contributor can edit either page through a normal topic branch and PR in
  English. Check and reconcile the affected entries when a fix lands. For two
  PRs on the same blocker, reconcile their conclusions against current master
  before merging. One PR can record evidence for several mechanisms by linking
  back to the same finding.

Use **open** for an unresolved mechanism, **partial** for a remedy with
documented limits, and **recipe** for a demonstrated technique or working rule.
Give the evidence level too. Use retained near miss, local exact body,
linked provisional witness, or accepted C. A merged PR can contain any of
these. Check [progress](../../progress/README.md) and the qualified build for
matching credit.

## Investigations to prioritize

These are starting points for contributors working across matching attempts.
Take one mechanism per investigation and agree who will run its controls
before retrying the same hypothesis in parallel. Report the outcome in a
focused PR. Reserve bodies under test through the existing coordination process.

| Investigation | First useful test | Completion evidence |
| --- | --- | --- |
| Nested short-loop padding ([02](#blocker-02)) | Rebuild the experimental compiler that counts the pads it has already inserted. Replay the exact SIG witness and accepted same-route controls. | A reviewed per-source route and an exact qualifying BOOT gate. |
| Shared REL bindings ([13](#blocker-13)) | Use the configured assembler for the control object. Check complete and low-half address constraints and verify the callee and import identities. | Twenty loader placements pass the normal complete-module gate. |
| FP padding ([09](#blocker-09)) | Compile the two linked BOOT SQRT-only witnesses and the open mixed-padding REL bodies with a plain compiler and `-g`, one statement per line. | Measured per-source routes and complete-program checks for affected placements. |
| Host-sensitive assembler hashes ([15](#blocker-15)) | Re-run a known Ps2EeAs failure with identical input and binary in the qualified host environment. Compare the complete objects. | A reproducible invocation and the affected section. Any proposed alternate hash needs source and route binding and unchanged loadable bytes. |
| Register ties set before allocation ([01](#blocker-01)) | Take a retained body whose argument moves or stack stores are ordered by the first scheduling pass. Find a source shape that changes which values die at that point. | An exact body without scheduling flags, and the shape recorded as a recipe. |
| 128-bit value generation ([16](#blocker-16)) | Recover the last matrix register (`a0` against `v1`) on the no-fold route. Capture the incoming upper half of the tag register at representative callers in an emulator. | A byte-exact matrix witness with independent controls, and a measured input contract for the tag store. |

## Topic index

- **Code generation.** [Registers](#blocker-01), [delay slots](#blocker-02),
  [prologues](#blocker-03), [store order](#blocker-04), [FP padding](#blocker-09),
  [conditional moves](#blocker-10), [quadwords and traps](#blocker-16).
- **Source and placement.** [Reloads](#blocker-05), [scalar copies](#blocker-06),
  [aggregate copies](#blocker-07), [float copies](#blocker-08),
  [symbol pages](#blocker-11), [multiple bodies](#blocker-12),
  [calls and ABI](#blocker-13), [absolute addresses](#blocker-14),
  [ownership and alignment](#blocker-18),
  [frame space and unread values](#blocker-19).
- **Build profiles.** [Assemblers](#blocker-15), [compiler routing](#blocker-17).

## Blockers

### Blocker 01

**Partial — register allocation and live ranges.** Rule out contract and
symbol errors first ([13](#blocker-13)). A retained body of the retail size
whose differing words differ only in register fields is the usual starting
point; the [register near-miss pass](matching-blockers-findings.md#usa-register-only-near-misses-10-december-2026)
lists how to find them.

- **Remedies that produced exact bodies.**
  - Declare a callee, or a callee reached through a function pointer, as
    returning `int` when its ignored result keeps `v0` live.
  - Give each value its own variable, or split a reused pointer into one
    variable per region of use.
  - Write one assignment block where retail appears to repeat it: the copy in
    a branch delay slot is the filler's duplicate, not a second source block.
  - Change allocation priority with a small `static` inline helper or a
    separate constant local.
  - Recover the loop shape from the control flow. When two loop cursors are
    set in the wrong order, count from 1 and use the previous element
    ([boot heap nodes](matching-blockers-findings.md#usa-boot-bodies-accepted-from-the-retained-sources-21-december-2026)).
- **Ties set before allocation.** The order of argument moves before a call,
  and of two stack stores, can come from the first scheduling pass, which
  prefers moves whose source register dies there. A diagnostic build with
  that pass disabled gives retail's registers, so the next test is a source
  shape that changes which values die at that point. Two such bodies were
  settled on 22 December 2026 by a callee that returns `int` and by writing a
  shared exit in both arms instead of using a `goto`.
- **Coupled store order and registers.** For two global stores, every
  measured reordering that fixes the store order also swapped their base
  registers. The three measured bodies were settled on 22 December 2026: one
  by the return type of a callee, two by small inline predicates that change
  the number of instructions, and with it the order in the GCSE hash table.
  Because that order also depends on local symbol names, twelve copies of
  [`LEVEL_01_0181A8`](../../src/levels/01_pokitaru/LEVEL_01_0181A8.c)
  and two of [`LEVEL_01_0D0EC0`](../../src/levels/01_pokitaru/LEVEL_01_0D0EC0.c)
  stay open. See the
  [measurements](matching-blockers-findings.md#usa-register-only-near-misses-10-december-2026).
- **Stopping signal.** Changing compiler profile does not resolve a
  floating-point allocation difference. A tie that survives three
  formulations is a stopping signal, not a prompt for a fourth identical
  trial.

See the [near-miss shapes](matching-blockers-findings.md#usa-level-near-miss-source-shapes-910-december-2026)
and [measurements](matching-blockers-findings.md#blocker-01).

**Unsigned selection.** Resolved for the USA BOOT `init_mix_info` on
21 December 2026. An inline predicate that returns 1 or 0 for the channel
count keeps the retail comparison with the pinned compiler, and the body is
[accepted boot C](matching-blockers-findings.md#usa-boot-bodies-accepted-from-the-retained-sources-21-december-2026).
The [compiler experiments](matching-blockers-findings.md#usa-boot-unsigned-selection-01-12-december-2026)
are not needed for it.

### Blocker 02

**Partial — call scheduling and delay slots.** Correct argument recovery has
resolved some apparent scheduling failures. A store before a call can occupy
the delay slot. For genuine scheduling ties, identify which pass changes the
order after the call contract is established. The 48-byte
[`LEVEL_16:0x022C28`](../../src/levels/16_multiplayer_01/LEVEL_16_022C28.c)
example is now accepted after correcting the getter call and adopting a
returning-branch guard. See the [getter review](matching-blockers-findings.md#context-assisted-structural-search-27-november-2026)
and [call scheduling measurements](matching-blockers-findings.md#blocker-02).

**Repeated arguments and decrements around calls.** Resolved for
`BLOOM_Downsample` and `BLOOM_Upsample` on 23 December 2026. In both, one step
written as a statement macro leaves a loop note that gives the order of the
game. No compiler change is needed
([accepted boot bodies](matching-blockers-findings.md#usa-boot-bodies-accepted-with-the-original-compiler-line-23-december-2026)).
The compiler experiments remain on record:
[repeated arguments](matching-blockers-findings.md#usa-boot-repeated-arguments-13-december-2026)
and [scheduling around calls](matching-blockers-findings.md#usa-boot-scheduling-around-calls-02-12-december-2026).

**Nested loops.** Counting previously inserted padding in the post-delay-slot
pass reproduces the 216-byte `SIG_CalcCaseInsensitiveSignature` witness.
All 764 accepted default-route BOOT sources emit identical assembly between
the two measured builds, as do the 1,576 accepted default-route REL sources
selected for multiple loops. See the
[audit](matching-blockers-findings.md#usa-boot-and-rel-blocker-audit-10-december-2026).
The body is accepted since 23 December 2026 with the SN compiler, which needs no
change ([accepted boot bodies](matching-blockers-findings.md#usa-boot-bodies-accepted-with-the-original-compiler-line-23-december-2026)).

**Nested calls.** Move a final call out of an inner `if` when its delay slot
is empty and the branch offset is off. Assign a pointer argument to its own
local before the guarding `if` when it lands in a branch delay slot. See the
[near-miss shapes](matching-blockers-findings.md#usa-level-near-miss-source-shapes-910-december-2026).

### Blocker 03

**Partial — prologue and entry ordering.** The divpad route reproduces the
measured GPR/FPR save order. Entry-local materialization and 128-bit callee
saves are separate questions. The experimental quadword-save route reproduces
the 244-byte `MCPFONT_DrawTextureSimpleArea` body in the complete USA BOOT.
All 23 accepted BOOT controls on the original GNU trial route emit different
assembly when quadword saves are enabled. The font routine and
`UTIL_Draw3DTexturedQuad` are accepted with `gnu-ee-trial-stack-slots`, one
route per source ([accepted boot bodies](matching-blockers-findings.md#usa-boot-bodies-accepted-with-the-original-compiler-line-23-december-2026)). See the [audit](matching-blockers-findings.md#usa-boot-and-rel-blocker-audit-10-december-2026)
and [prologue measurements](matching-blockers-findings.md#blocker-03).

### Blocker 04

**Partial — store ordering.** Record initialization can require a full store
permutation. Use a bounded search of semantically independent stores once
field offsets, types and destination aliases are established.
[Measurements](matching-blockers-findings.md#blocker-04)

### Blocker 05

**Recipe — preserve measured reloads and distinct globals.** Recover the
holder and global boundaries from their actual accesses. A display list
addressed through byte offsets, as in accepted sources, keeps a load behind a
global store where structure members do not
([fade rendering](matching-blockers-findings.md#usa-boot-bodies-accepted-from-the-retained-sources-21-december-2026)). The boot camera
examples show when repeated access through a one-member holder preserves
retail reloads. Declaring a global `const`, or as an array read at `[0]`,
restores the retail order of global loads around structure accesses; see the
[near-miss shapes](matching-blockers-findings.md#usa-level-near-miss-source-shapes-910-december-2026).
The [sound-test checks](matching-blockers-findings.md#usa-sound-test-and-bounded-scan-source-checks-14-december-2026)
also show how a read-only row table and a read-only view of a scalar sound
slot affect scheduling. Both bodies are accepted since 22 December 2026.
[Measurements](matching-blockers-findings.md#blocker-05)

### Blocker 06

**Recipe — 16-byte scalar copies.** Aligned scalar `TImode` assignments
reproduce measured `lq`/`sq` copies. Generating a computed value in that
mode remains a separate problem under [16](#blocker-16).
[Measurements](matching-blockers-findings.md#blocker-06)

### Blocker 07

**Recipe — four-byte-aligned aggregate copies.** Use a structure assignment
when the measured alignment and retail `ldl`/`ldr` sequence agree. The
class has accepted placements from [PR #103](https://github.com/OpenRAC/rac5-sm-decomp/pull/103).
[Measurements](matching-blockers-findings.md#blocker-07)

### Blocker 08

**Recipe — fieldwise float copies.** Match field order and the measured float
argument and return contract. The approach has placement evidence in
[PR #104](https://github.com/OpenRAC/rac5-sm-decomp/pull/104) and
[PR #106](https://github.com/OpenRAC/rac5-sm-decomp/pull/106).
[Measurements](matching-blockers-findings.md#blocker-08)

### Blocker 09

**Partial — FP padding.**

- **Per-source routing.** [PR #317](https://github.com/OpenRAC/rac5-sm-decomp/pull/317)
  merged selectors for ten boot witnesses, including `CAMERA_Reset`,
  `func_1E92B40` and the two WAD/sound block-move cases. All ten are now
  accepted boot C, `CAMERA_Reset` since 21 December 2026.
- **Debug line labels.** Since 22 December 2026, `-g` is an accepted
  per-source option. `cc1` then emits a label per source line, and the pinned
  assembler counts from the last label when it pads `div.s` and `sqrt.s`. The
  plain compilers give 0, 1 or 2 nops this way, which settled
  several measured mixed level cases. The result depends on how the source is split into lines
  ([measurements](matching-blockers-findings.md#debug-line-labels-and-floating-point-padding-22-december-2026)).
- **Two tools together.** `MCPTRANS_UpdateCamera` and `SpiralSphere_Start`
  need the division padding of `gnu-ee-trial-divpad` and Ps2EeAs, which adds no
  hazard padding before a label. Try this pair when a body differs only in padding
  ([accepted boot bodies](matching-blockers-findings.md#usa-boot-bodies-accepted-from-the-retained-sources-21-december-2026)).
- **Mixed padding.** Resolved for `CAMERA_SetFovX`, `VEC_AngleBetweenVectors` and
  `DISPLAY_CalcFovX` on 23 December 2026. The debug line labels of the SN compiler
  line decide the padding ([accepted boot bodies](matching-blockers-findings.md#usa-boot-bodies-accepted-with-the-original-compiler-line-23-december-2026)).
  Earlier counterexamples are in the
  [boot retries](matching-blockers-findings.md#retained-usa-boot-near-misses-revisited-28-november-2026).
  See also the [divpad measurements](matching-blockers-findings.md#blocker-09).

### Blocker 10

**Recipe — conditional moves.** A conditional pointer selection reproduces
the measured `movn` pattern. Retry a concrete family only if the remaining
operands, lifetimes and placement support that form. When retail keeps a
real branch instead, the forms tried so far are not accepted. A dead
statement in the `if` body, such as clearing the tested value, linked
`LEVEL_02_1B4A28`, `LEVEL_02_1B6E58` and `LEVEL_02_1B7200` exactly, but
[#481](https://github.com/OpenRAC/rac5-sm-decomp/pull/481) was closed
without merge on 11 December 2026: working rule 6 excludes a statement
added only to steer the jump passes. Since 22 December 2026 the three bodies
are accepted without one: an inline helper that passes or returns the chosen
value as `unsigned char` keeps the branch
([source shapes](matching-blockers-findings.md#usa-level-near-miss-source-shapes-910-december-2026)).
[Measurements](matching-blockers-findings.md#blocker-10)

### Blocker 11

**Recipe — symbol addresses and relocations.** Decode signed low halves, then
check actual symbol identity and page-base expressions. Compare the linked
relocation fields before diagnosing register scheduling.
[Measurements](matching-blockers-findings.md#blocker-11)

### Blocker 12

**Recipe — recover multiple bodies inside one search interval.** Check the
second entry, return and references independently before defining the ownership
of each range. See [18](#blocker-18) for ambiguous tails.
[Measurements](matching-blockers-findings.md#blocker-12)

### Blocker 13

**Partial — call identity, ABI and integration.**

- **Import identity.** Preserve the named SNR2 import at each call relocation,
  including calls linked to zero before runtime loading. Check the full module
  and import identities when sharing source. [PR #323](https://github.com/OpenRAC/rac5-sm-decomp/pull/323)
  proves `get_reg_addr` in `FRONTEND` and `LEVEL_01`.
- **Call contract.** Compare live GPR/FPR arguments, return use and accepted
  callees. Changes in declarations may also require rechecking all members of
  an accepted source-role family.
- **Other loader and local calls.** Classify the relocation/site before
  assigning a binding. Reopen when a standalone link passes but the full
  resolver cannot represent a measured site, with a minimal reproduction and
  complete-module controls. [Measurements](matching-blockers-findings.md#blocker-13)
- **Relocation sites.** Reassemble the accepted control with its recorded
  assembler before using object offsets to recover another placement's
  bindings. A signed LO16 can share an earlier HI16 and must constrain that
  same base. The
  [FRONTEND loader replay](matching-blockers-findings.md#usa-boot-and-rel-blocker-audit-10-december-2026)
  reproduces 20 USA level copies with that check. Subtract the implicit
  addend stored in the control object before naming the local base.

### Blocker 14

**Recipe — placement-specific absolute addresses.** Each shared source must
link to the correct address independently at every placement. A literal that
must differ and has no supported placement binding needs placement-specific
source. [Measurements](matching-blockers-findings.md#blocker-14)

### Blocker 15

**Partial — assembler selection and object reproducibility.**

- **Routing.** Select the measured assembler per source. The `li.d`/`dli`
  choice is made by the compiler. The public `r5900-mfc1` rebuild recipe has a
  measured immediate-expansion fix under [PR #307](https://github.com/OpenRAC/rac5-sm-decomp/pull/307).
- **Host metadata.** Ps2EeAs can vary the complete object hash in `.mdebug`.
  Reproduce in the qualified environment first and use only verified pins or
  bound alternatives. The recorded invocation differs by host and target.
  [Measurements](matching-blockers-findings.md#blocker-15)

### Blocker 16

**Partial — separate code-generation limitations.**

- **Sound-state traps.** Resolved on 11 December 2026. The pinned
  `gnu-ee-trial-debug-break` compiler adds `__builtin_rac5_debug_break`,
  which emits `break 1` and its following `nop` as one two-word
  instruction and keeps the fall-through into the next call. With
  Ps2EeAs it reproduces all five retail bodies, now accepted boot C
  ([#479](https://github.com/OpenRAC/rac5-sm-decomp/pull/479)). The measured
  `__builtin_trap` routes reject that builtin, and its GCC expansion does
  not return.
- **Zero quadword stores.** Disabling the GNU EE trial's post-reload TI-zero
  fold restores the retail `por` and the 308-byte extent of
  `SYSTEM_UploadMatrix`. With one display-list pointer per packet, the body
  differs from retail in two words, one register choice. The same change
  restores the zero materialization and extent of `FlushTexTransform`, whose
  accepted route is ProDG. Both bodies are accepted with the SN compiler, which
  keeps the zero quadword ([accepted boot bodies](matching-blockers-findings.md#usa-boot-bodies-accepted-with-the-original-compiler-line-23-december-2026)). See the
  [two-body comparison](matching-blockers-findings.md#usa-boot-and-rel-blocker-audit-10-december-2026).
- **Packed tags.** Resolved on 23 December 2026 by a rule, not by a C form. The
  boot and the 21 level modules pack a 128-bit tag at 253 places with the same
  six instructions (`dsll32` and `or`, three times), next to each other in all
  253. 110 C and C++ forms on 18 compiler routes do not give this block. The
  project owner took over the rule of OpenRAC/rac1-decomp and
  OpenRAC/rac2-decomp for shared inline-assembly helpers. The helper for this
  block, `qpack()` in
  [`ee_helpers.h`](../../src/levels/shared/ee_helpers.h), does not exist there:
  it is an addition of the same kind. Its result keeps the incoming upper half
  of the register, as in retail, so the earlier question about that half in
  `dlib_displist_add_call` needs no runtime capture. The project owner accepted
  this addition on 23 December 2026. One form of the helper gives the tag in
  every source that uses it: 21 are
  [accepted](matching-blockers-findings.md#usa-functions-that-call-the-reviewed-ee-helpers-23-december-2026),
  and two more have a [marked statement](matching-blockers-findings.md#usa-level-functions-accepted-with-the-rule-of-the-fakematch-mark-23-december-2026).
- **`sync` in game code.** Resolved on 23 December 2026 by the helper
  `CpuSync()`, which RAC1, RAC2 and RAC3 have under the same name. It settles the
  bodies that need the SN compiler, whose code has no form for `sync`. Accepted
  library bodies on `sdk991111sync` keep `__builtin_rac5_sync`.
- **A path around the last flush.** Resolved on 23 December 2026.
  `LEVEL_01:0x088350` and its boot copy `SKIN_DrawMesh` are exact with a second
  test of the end flag, of which retail shows no instruction. This dead branch
  has a `FAKEMATCH` mark ([blocker 19](#blocker-19)).
- **A copy of 48 bytes on fixed registers.** Resolved on 23 December 2026.
  `LEVEL_01:0x08A0A0` holds one block of three loads and three stores of
  quadwords with `nop` between them. It is not the quadword copy of RAC1 and
  RAC2, and no helper here covers it, so the block stands in the function with
  a mark. [Measurements](matching-blockers-findings.md#blocker-16)
- **`$gp`, `ei`, `sync.p` and a direct `plzcw`.** Resolved on 23 December 2026 by
  the boot helpers of
  [`ee_boot_helpers.h`](../../src/boot/ee_boot_helpers.h), which OpenRAC/rac1-decomp,
  OpenRAC/rac2-decomp and OpenRAC/rac3-decomp have under the same names. They settle
  [15 boot functions](matching-blockers-findings.md#usa-boot-functions-that-call-the-helpers-of-rac1-rac2-and-rac3-23-december-2026).
  With `CpuGetCount()` of RAC3 `RADTimerRead` followed [the same day](matching-blockers-findings.md#usa-boot-functions-accepted-with-the-rule-of-the-fakematch-mark-23-december-2026).

### Blocker 17

**Recipe — select and qualify compiler profiles.** Use measured source-specific
routes and check the affected accepted controls. A boot body that needs
`-fexceptions` for its block layout also needs `-fsjlj-exceptions`, which keeps
the frame table out of the object
([accepted boot bodies](matching-blockers-findings.md#usa-boot-bodies-accepted-from-the-retained-sources-21-december-2026)). See the
[compiler status](../compiler/compiler-status.md) for available profiles and
[build instructions](../build/building.md) for qualification.
On an open level body, try the unmodified ProDG compiler early: `prodg2953`
with `-fopt-stack`, with and without `-g`. It is measured to be
[close to the retail compiler](../compiler/compiler-status.md#the-prodg-compiler-on-level-sources-22-december-2026),
and its global common subexpression pass treats every store and call as
killing every load.
[Measurements](matching-blockers-findings.md#blocker-17)

### Blocker 18

**Partial — ownership, padding and anonymous integration.**

- **Reviewed named bodies.** A shorter body can be admitted at its measured
  extent. Any following bytes need separate ownership and any verified
  alignment is excluded from compiled-body credit.
- **Anonymous boot bodies.** Resolved on 21 December 2026. `func_1E92AB0`,
  `func_1E92D78`, `func_1E92E60` and `func_1E92F40` are accepted boot C, each
  with one zero alignment word after the body. The entry evidence includes
  two reviewed callback registrations. The same review admitted
  [the other unnamed boot bodies](matching-blockers-findings.md#usa-boot-bodies-accepted-from-the-retained-sources-21-december-2026)
  of that date. On 23 December 2026 another 238 were accepted. For functions that
  nothing calls directly, the entry evidence is an address that the program keeps
  ([functions without a symbol](matching-blockers-findings.md#usa-boot-functions-without-a-symbol-23-december-2026)).
- **Compare only the body.** A search interval can hold other code after the
  body. Compare the compiled length first; several retained boot bodies were
  recorded as near misses because of the code behind them.
- **Internal joins.** The `LEVEL_16:0x16BB98` measurements show a
  difference inside the body and conflicting caller contracts. Reopen on a
  measured join or ABI correction. [Measurements](matching-blockers-findings.md#blocker-18)

### Blocker 19

**Rule — frame space, values that nobody reads and the `FAKEMATCH` mark.** C whose
only purpose is to steer the compiler is a last resort and carries a mark
([working rule 6](../../AGENTS.md#seven-working-rules)). Two kinds of statement look like
that and need no mark, because the retail program itself holds them:

- **Reserved frame space.** The retail frame keeps bytes that no instruction reads or
  writes: an unused local of the original, or a scoped C++ object whose constructor and
  destructor are empty in the release. An unused local, or such an object, may stand for
  them when the size and the place of the gap are measured in the retail body, no
  instruction touches it, and no form without it is exact. Its declaration says so, for
  example `/* unused; the retail frame reserves these 16 bytes */`. RAC1 and RAC2 accept
  the same: `float pad[4]; /* unused; keeps the frame layout */` in
  `src/overlays/l14_oltanis/bolt_thief_and_path_cameras.c` of OpenRAC/rac1-decomp, and
  the unused vectors of `src/game/0032EB28-turret-g8.c` and
  `src/levels/09_dobbo/L09_002F8BA0-g8.c` of OpenRAC/rac2-decomp. Neither file has a
  mark there.
- **Operations that retail executes.** A value, compare or call whose result nobody
  reads is original behavior when the retail body executes the operation: it makes the
  call, does the compare, loads or computes the value, or stores it. The comment names
  the instruction.

Everything else is a fakematch and needs its mark: an ignored compare or call without a
retail instruction, a second write that leaves none, an empty `if` or loop, a dead
assignment or initializer, a `do { } while (0)` group, `volatile` without a second writer,
a label that repeats the name of its own variable.
Two cases are easy to get wrong:

- **A trace is not the operation.** Sometimes retail holds only a remainder that such a
  statement would explain: a constant loaded early, the upper half of an address, one more
  copy of a register, a spilled value. The statement is then a guess about the original and
  has a mark. Its reason names the remainder.
- **Macros.** A `do { } while (0)` around the several statements, or the `if`, of a macro
  that is used more than once is the usual way to write such a macro and needs no mark. Around a
  single plain statement, or in a macro with one use, it is a group with a name and needs one.
  Macros of public library sources stay as upstream has them, without a mark.

A form counts only when the bytes differ without it. A `do { } while (0)`, a dead write or a
no-op expression that changes nothing is not marked but taken out.

Until 23 December 2026 this entry refused all of these forms, and it accepted a trace without
a mark. The bodies that were held under it are
[accepted](matching-blockers-findings.md#usa-level-functions-accepted-with-the-rule-of-the-fakematch-mark-23-december-2026)
now, most of them with a mark, and the accepted sources that hold such forms
have their marks.

## Closed walls

See the [established remedies](matching-blockers-findings.md#closed-walls)
for mechanisms with demonstrated solutions. Original assembly has its own
[classification evidence](matching-blockers-findings.md#original-assembly-classification-26-november-2026),
[later additions](matching-blockers-findings.md#original-assembly-behind-accepted-bodies-23-december-2026),
[count as finished code](matching-blockers-findings.md#original-assembly-counted-as-finished-23-december-2026)
and [tracked table](../../config/handwritten_asm.tsv).

## What is left

Current totals live in [progress](../../progress/README.md) and the
[generated snapshot](../../progress/status.json). For recorded additions and
superseded counts, see the [dated measurements](matching-blockers-findings.md#dated-measurement-log).

## Provenance

The [historical provenance](matching-blockers-findings.md#provenance)
records the import of earlier findings from retired issue #98.

## Dated measurement log

See the [dated measurement log](matching-blockers-findings.md#dated-measurement-log)
for historical comparisons and retained attempts.
