# Shared level and frontend C witnesses

`func_00000100` is an independently authored 8-byte C body returning `1`.
The same two retail instructions occupy module offset `0x100` in all twenty
numbered USA `LEVEL_*.REL` files. The source has **one definition** in
[`src/levels/shared/func_00000100.c`](../../src/levels/shared/func_00000100.c).
Its name describes the measured offset; its game-level purpose is unknown.

`func_shared_zero_buffer` is a second independently authored, 72-byte C body.
It reads two level-local pointer records and calls the imported `memset` to
clear a rounded buffer length. Its module offset differs among the twenty
levels, so the [trial profile](../../config/levels/compiler_trial.json) pins each
placement. The two addressed data objects also move independently. The gate
resolves their local HI16/LO16 fixups at each placement and requires their
64-byte data windows to be identical across levels and unique within each
module. This verifies the particular data references used by this function;
it does not establish semantic identity for other masked families.

The narrowly scoped [level compiler trial](../../config/levels/compiler_trial.json)
reuses the hash-pinned RAC5 GNU EE tools and `-O2 -G0` flags. It accepts these
two shared functions and one frontend function. Two independent forms serve as
uncounted controls:
an indexed global-array read at `LEVEL_01.REL:0x190` (24 bytes) and a global
store at `FRONTEND.REL:0x2CD8` (12 bytes). Their C remains under
`nonmatching/levels/`. Matching these short forms does not identify the
original compiler or qualify arbitrary level functions.

`tools/level_c_gate.py` recompiles all five sources on a native Linux
filesystem, requires pinned object hashes, links each object at its measured
module offset with the pinned SN linker, and compares every body byte. At all
twenty level placements it checks that offset `0x100` is a direct call target,
the adjacent `0x108` is separately called, no **direct** jump or branch enters
the body interior, and no named or packed relocation touches its eight bytes.
For the 72-byte body, it also checks the imported `memset` relocation, the
four local data fixups, the return boundary and direct control-flow entries.
It links the same C object separately at each measured module address using
the corresponding data-symbol addresses. It then replaces both C bodies in
each complete private SNR2 module and requires
all **20/20 complete module SHA-256 values** to match the pinned disc. The
two control functions also preserve their complete frontend/level 01 files,
and the previously measured relocated-image hashes at those two bases.
`func_00002F80` is an independently authored **476-byte** frontend New Game
initializer at module offset `0x2F80`. The [Archipelago Size Matters
research](https://github.com/Panguu/Archipelago-RaCSM/blob/SM-Main/worlds/rac_size_matters/core/patches/starting_planet.py)
identified that entry and its first three instructions; they match the pinned
USA module. A separate Ghidra boundary pass proposed the complete contiguous
body, and the pinned frontend has four direct callers with no direct jump or
branch from outside into its interior. The source keeps offsets where field
names and structure sizes are not yet proven; no Archipelago code or runtime
patch is imported. The gate checks the compiled symbol's complete 476-byte
extent, the six named imports, local fixups, complete FRONTEND.REL file and the
previously measured relocated-image hash. This qualifies that **one frontend
placement**, not a general frontend compiler profile or gameplay equivalence.

## First level-body scope (19 October 2026)

`config/levels/bodies.tsv` records **210 placements** (13,128 module bytes)
carried by **158 sources**: 157 author files (since moved into the per-module
directories of [`src/levels/`](../../src/levels/README.md)) plus the shared
`func_00000100.c`. The placements cover all 21 modules (the frontend and the
twenty numbered levels). Eight translation batches measured them; three placements
proved independently by two batches (`LEVEL_02.REL` `0x3EE08`, `0x23A28`,
`0x7F4A0`) appear once in the table.

Each row is one placement: module, offset, size, source, source SHA-256 (LF),
object SHA-256, compiler profile and assembler. The gate compiles every source
once, links it at each placement, compares every body byte with the pinned
retail module, replaces the body in the complete module, and then requires the
pinned module SHA-256. All 21 complete module hashes and the two previously
measured relocated images still match.

Six compiler profiles are declared. `pinned` is the
`compiler-no-pad-20261015` cc1 already used by the boot trial. `gnu-ee-trial`
is the same GNU EE build without the RAC2 increasing-callee-saved-saves patch
(cc1 SHA-256 `37704f48…`); some retail prologues save `$ra` before a
floating-point register. `gnu-ee-trial-divpad` reverts
that option and adds the R5900 division padding, so that the prologue saves
the general purpose registers first and every single-precision division is
preceded by two nops (cc1 SHA-256 `d7f3fb64…`). The opt-in
`gnu-ee-trial-divpad-blockmove` also qualifies 32-byte block-move loop
padding.
`prodg2953` uses the ProDG 3.01 `cc1.exe` already pinned by the boot profile.
Pass it as `--extra-cc1 prodg2953=path/to/cc1.exe`. On Linux the same Windows
executable compatibility layer used for the SN linker can run this compiler.
The level gate uses the pinned GNU preprocessor and assembler.
A source may include the [reviewed EE helpers](boot-match-scope.md) with their
pin. A source that `config/fakematch.tsv` lists may hold [marked
sites](boot-match-scope.md) of assembly. The gate checks the source and its
preprocessed text and refuses all other inline assembly.
`prodg2953cxx` is the C++ compiler `cc1plus.exe` of the same package. It serves
`.cc` sources only, and a `.cc` source accepts no other profile
([rules](../compiler/compiler-status.md#one-command-line-for-the-level-code-c-and-short-loops-22-december-2026)).
`gnu-ee-trial-stack-slots` is the rebuilt GNU compiler with the code generation of the SN
compiler and 16-byte save slots in functions that receive a parameter on the stack,
described in the same section.

`sdk991111cxx` is the C++ compiler of the same SDK sources as `sdk991111`. Only the C++
runtime sources that its pin lists may select it, and the gate compares their exception
tables and frame records with retail
([rules](../compiler/compiler-status.md#one-command-line-for-the-level-code-c-and-short-loops-22-december-2026)).

`sdk991111` and `sdk991111sync` are the Sony EE-GCC 2.9-ee-991111 builds the
boot trial profile already pins (cc1 SHA-256 `1305725c…` and `eaf94d2a…`); a few
level bodies only match under them — the game compiler of the sibling
projects is a lever here too — and they are selected per source, never
globally. Most rows use the pinned GNU `gnu-ee-trial-20261015` assembler;
two measured sources select separately pinned `r5900-mfc1` and `ee-frozen`
routes.

Symbol resolution is deliberately narrower than the 19 October 2026 harness. An
undefined name resolves from the module import table (address 0), the module
export table (its measured offset), or the name itself
(`func_/D_<address>`). The gate never reads a symbol address from the retail
bytes it is proving. Forty-three placements (26 batch sources) used placeholder
names (`level_data_a`, `sub_target`, …) that the harness had resolved from
retail relocation sites; those bodies were renamed once into address-carrying
names, with one file per placement where the address differs, and the original
batch source is named in a header comment. The byte comparison proves each
renamed source exactly like the others.

### Absolute linker symbols

A program can take the size of an embedded file from a symbol that its assembler or
linker defines (`name_size = name_end - name`). Such a symbol has a value and no section.
C uses it as an address that is never read: `extern char D_00032880_size[];` and
`(int)D_00032880_size`. The compiler writes `lui`/`addiu` with a HI16/LO16 relocation pair.
The linker resolves the pair completely, so the module has no relocation there. A plain
constant looks different: all pinned compilers build it with `lui`/`ori`.

The [absolute symbol table](../../config/levels/absolute_symbols.tsv) lists the reviewed
names. A row gives module, source, symbol, value, measured object, body-relative
relocation offsets and evidence. `tools/level_absolute_symbols.py` requires that

- the value equals the length that the embedded file states in its own blocks,
- the body refers to that file with a relocated address,
- the object builds the number with plain `lui`/`addiu` pairs at the listed offsets, and
- retail has the same pairs, and neither a packed nor a named relocation touches them.

Any other name of this form stays unresolved, and the link fails. The gate also requires a
retail relocation of the same kind at every other place where a body refers to an outside
name. The bytes do not show that: `D_00044100` gives the same words as the number. In the 21 modules only
one function has such pairs, two of them, in `FRONTEND.REL` at `0x011978` and `0x0119A0`.
The boot is independent evidence for the mechanism. Its symbol table holds five symbols of
this kind: `_heap_size` and `_stack_size` (`0x8000`), `_jmsheap_start` (`0x100000`),
`_code_size`, and `_end` rounded to a page. `_start` and `func_01E8FDB8` build
the first three with `lui`/`addiu` too.

### Placement-local C symbols

The [local call table](../../config/levels/local_c_calls.tsv) binds an
address-named call through accepted C controls. Each row names the reference
and local sources and gives the body-relative call sites. With callee
controls, the local address comes from the callee's accepted placement.
With caller controls, the row also names a symbol and call offset in the
accepted caller. Its compiled object must call that symbol at the recorded
offset, and the module's packed relocation must agree. The C controls
must match after normalizing their symbol addresses. A row can also use
an accepted caller in its own module as the address control by leaving
both reference fields empty. This form requires a recorded call site and
symbol in the accepted caller. The compiled control relocation and the
packed call at that site must agree with the candidate's packed call.

A repeated, identical callee can be identified by an independently reviewed
neighbor. In this form, `control_call_offset` is `after` and `control_symbol`
names the local callee address. The reference and local controls name the
accepted bodies immediately before the two callees. The callee in each module
must begin at the end of its control and use the same accepted C source.
The candidate's packed call must agree with those addresses.

The [local call graphs](../../config/levels/local_c_call_graphs.json) cover
calls whose targets lack their own accepted C bodies. The graph compares
closed callee extents in the two pinned modules. Each local call must lead
to a reviewed pair or to corresponding calls in independently accepted C.
Named references retain their symbol and addend. Local data targets require
matching controls in accepted C. Register calls through object fields must
have the same instruction sequence, with the target register preserved from
the field load to the call. The candidate is then linked and compared at all
recorded placements using those verified call targets.

The [local data table](../../config/levels/local_c_data.tsv) records the
data names used by an independent accepted control in each module. The table
selects the corresponding reference in otherwise equivalent C. The gate
checks that the compiled controls use the selected data names in HI16/LO16
relocations. The reviewed local control name supplies the address. For
a measured word-aligned data block with no independent C reader, the content
form records the size and SHA-256 instead. The same content proof must cover
the reference and every placement of the source. In each pinned module the
identified bytes must match the digest and occur once at an aligned loaded
data address. The compiler and retail HI16/LO16 checks still apply.

The optional anchor columns identify a nearby data symbol used by each
accepted control. The targets must have the same displacement from their
anchors in the reference and local modules. The gate checks the compiled
controls' references to the anchors and the candidate's packed references
to the target. Rows may omit unused trailing fields.

For either table the candidate object must use the reviewed symbol at
the associated packed relocation sites. Each control source has one
placement in its named module. If the caller source has multiple
placements in a module, every placement must use the same reviewed target
and pass the relocation checks at its own address. Named module imports and exports
keep their existing resolution. The gate compares every linked body byte
and the complete module hashes as before. Isolated replays use the same
bindings for recorded sources and include those inputs in their cache
checks.

**A body that carries an absolute address is not portable.** The twelve-byte
bodies of the shape `lui $v0,hi / jr $ra / sw $a0,lo($v0)` exist at dozens
of placements, and the retail spells the address differently at each of them:
`0x27E90` in the frontend, **`0` in all twenty levels**, then `0x2BE50`,
`0x3E628` and `0x10BE50` elsewhere. One source per family is therefore only
valid for a body that carries no address; the others need one file per
placement, with the address the retail uses written into the symbol name. The
immediate of a load or a store is signed, so the address read from the retail
bytes is `(lui << 16) + sign_extended(offset)`.

**A claim is a hypothesis, not a proof.** Two batches may produce different
sources for the same placement, and the first one written is not necessarily
the one that reproduces the retail bytes. Every candidate source of a
placement is therefore replayed at that placement, and the row is dropped when
none of them proves.

The three pre-existing accepted functions and two controls keep their original
scope: **556 unique C body bytes** (8 + 72 shared, 476 frontend) and **2,076
placement bytes**. The 19 October 2026 bodies are a separate scope: **210 placements**,
**13,128 placement bytes**, and **10,560 bytes** of distinct source (a source
counted once). Do not add the scopes together: 20 of those rows are the already
counted `0x100` eight-byte body, re-proved from the batches' own sources.

The rest of each module is supplied by the pinned retail input. No game bytes,
compiler binaries or linked outputs are committed.

## Expanded level-body scope (20 October 2026)

At the October 2026 snapshot, `config/levels/bodies.tsv` recorded **7,997 placements** (384,676 module
bytes) carried by **1,658 sources**, on top of the 19 October 2026 ones, and all 21
complete module hashes still match. The placements name their source; the
source's own two hashes, its compiler profile and its assembler live once per
source in `config/levels/body_sources.tsv`, so a body carried by hundreds of
placements does not repeat them hundreds of times.

If retail placements need different input layouts, thin C sources can
share the implementation in a local header. The include carries its
SHA-256 over LF-normalized bytes. The gate checks this pin and copies the
header into the isolated compiler directory. The source-table digest
covers the include and its pin, and each layout has its own object pin.

On 20 October 2026 the levels were worked again with a wider queue: 601 bounded
candidates over the 21 modules, taken from the same
`level_function_inventory` bounds, ranked by the number of placements that
carry the same raw body. Fourteen translation batches produced the bodies, and
the shared families were then expanded: for every accepted body, the 21
modules were searched for the candidate placements that carry the same body
bytes, and each one was proved on its own by compiling the same source,
linking it at that offset and comparing every byte with the retail module.
Nothing is counted on the strength of matching bytes alone.

Most of the added placements belong to a small number of shared families:
eight-byte accessors and stubs (`jr $ra` with the useful instruction in the
delay slot), the `base + index * stride` selectors, the angle-wrapping
helper and the `memset`-plus-counter ring buffer. One authored source
therefore carries many placements, which is why the placement count grows
much faster than the number of sources.

The 20 October 2026 scope is separate from the 19 October 2026 one: **7,997 placements**,
**384,676 placement bytes** and **120,444 bytes** of distinct source (a source
counted once). The two scopes are not added together: the 210 earlier rows
are part of the 7,997, and 20 of them are the already counted `0x100`
eight-byte body re-proved from the batches' own sources.

### The `Quat_Slerp` body and a fourth compiler

The 416-byte `Quat_Slerp__FP4QUATPC4QUATT1f` body is carried at **twenty
placements** by one source. It is byte-identical to the boot routine of the
same name, which gives it a prototype the levels do not have on their own.

Its measurement produced a fourth compiler chain. The reconstruction matched
the retail for the first fifty-one instructions and then differed only by two
register numbers, and the prologue was wrong in the same way: the retail saves
the general purpose registers before the floating point ones. The pinned chain
carries the RAC2 "increasing callee-saved saves" patch, which walks the save
registers upward, and the chain that matches reverts it. On top of the
project's own division padding patch, two anchored edits are collected in
`tools/compiler/patches/0003-rac5-upstream-saves-divpad.patch`; the profile is
pinned per source as `gnu-ee-trial-divpad` and
[described in the compiler status](../compiler/compiler-status.md). The change is
additive: the 177 level bodies accepted before it recompile to byte-identical
objects under the new `cc1`.

Three hundred and forty bodies in the 20 October 2026 queue are larger than 412
bytes, a band the 19 October 2026 scope never attempted. Most of that band stays
unmatched: the instruction sequence of those bodies is right, but GCC 2.9
allocates the floating-point registers differently from the retail code.
That is an allocator difference, not a source difference, and it is parked
with its first difference and a reopening condition rather than counted.

### The sixty-four byte copy, and what the sibling projects had already solved

The `FRONTEND.REL:0x0061C0` body was parked for a whole pass: it copies
sixty-four bytes, and the retail does it with four `lq` and four `sq` — the
sixteen-byte moves of the R5900. Every attempt had tried `mode(TF)`,
`aligned(16)` and `vector_size(16)` on their own and none of them produced
those instructions.

The sibling projects had already answered the question. Ratchet & Clank 1
writes its sixteen-byte values as

```c
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
```

and the machine description of the pinned compiler says when `lq` and `sq`
come out: they are the `movti_internal` pattern, so they belong to a
**scalar** of mode `TImode`. An assignment of an **aggregate** — a struct or
an array — is not a scalar move: the compiler cuts it into eight-byte pieces
and writes `ld`/`sd`. The retail's sixty-four bytes are therefore four
separate quadwords, copied one at a time:

```c
    dst->q0 = src->q0;
    dst->q1 = src->q1;
    dst->q2 = src->q2;
    dst->q3 = src->q3;
```

That produced the retail's instructions, one byte of difference left: the
retail keeps the global's address in `$a1` and the pointer it loads in
`$a2`, the attempt had them the other way round. The order in which the two
registers are taken follows the order the source first needs them, and a
pointer variable makes the *pointer* come first. Naming the global directly,
twice, puts the global's address first:

```c
    Block *dst = D_0010EA90.dst;
    ...
    *(char *)((char *)&D_0010EA90 + D_0010EA90.off + 8) = 1;
```

The body is then byte-identical to the retail, all sixty-four bytes, and it
is counted with the pinned compiler. The lesson is recorded for later
passes: `lq`/`sq` mean a **scalar** `TImode` value, and a register that is
merely inverted is an order of creation, not an allocator difference.

### Sixteen-byte move families (first 21 October 2026 pass)

That lesson opened a whole class, and the class was measured before it was
cut up: of the bounded candidates of the twenty-one modules, **1,089
families** carry a sixteen byte move, at **1,511 placements**. Eighteen
translation batches took them, and the integrator **re-proved every claimed row
itself**, at its own placement and under its own profile, before anything
entered the repository. The pass added **469 placements** and left **198
measured failures**, each with its cause.

The form the pass measured is not "a copy of floats". The `ldl`/`ldr`
pair is an **aggregate aligned on four bytes**, copied by a structure
assignment, which the compiler cuts into **eight byte pieces** (`ldl` at
base+7, `ldr` at base), plus one word when the rest is not a multiple of
eight. The member types are irrelevant; the type's alignment decides
between `ldl`/`ldr` and `ld`/`sd`. A contiguous copy is a **single**
assignment: the retail loads every quadword before it stores any.

The order of the assignments, and the order of the operands of a pointer
arithmetic, decide the registers, and naming a global **directly** puts its
address in the first register. The address of a global reads
`(high << 16) + sext16(low)`, and a non canonical page needs a symbol **at
the page**.

What the pass also found is the sense the levels had stripped: the modules
import the shared game code **by name** — `BinkOpen`, `LIGHT_BeginFrame__Fv`,
`MBOX_Receive__FiPP12HigMsgPacketPUi`,
`dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl` — and the relocation
table says where each call is. That map anchored the candidates, and it is
why a body could be written as game code instead of guessed.

Three things the retail does that the compiler does not remain the open
part: reloading a global after each store (the aliasing of GCC 2.9 merges
the reads), a 128-bit constant that is *computed* rather than literal (the
pinned `cc1` refuses the conversion), and `movn`.

### Float-copy families (second 21 October 2026 pass)

The float class is much larger than the sixteen byte one — **14,184
families** at 18,068 placements — and twenty batches took the first 2,400 of
them, ranked by the number of placements they carry. The integrator re-proved
every claimed row itself, and the pass added **2,383 placements** plus
**three of the twelve bodies** that had been parked for two passes
because they are larger than 412 bytes.

The form the pass measured is the twin of the sixteen byte one. The
float copy of the retail is an assignment **field by field**, in the
retail's exact order; a structure assignment gives `ldl`/`ldr`, which is the
*other* class. The order of the assignments is the order of the
instructions, and it is a **rotation** of the source order — the retail
writes `+0, +0xC, +4, +8` for four fields, so the source writes `f_00,
f_0C, f_08, f_04`, because the compiler swaps the last two stores. The
products of a matrix-vector product have to live in **named locals**, or the
compiler recycles the registers and the body comes out shorter.

The **polarity** of a branch is in the condition: `if (a1 == 0xFFFF)` gives
the retail's inverted branch, and a float comparison written with `>` gives
`c.lt.s` and `bc1tl`, where `<` gives `bc1fl`. A global whose address the
retail spells with a **non canonical page** needs a symbol **at the page**
with the offset in the expression. And to make the compiler **reload** a
global pointer after a write, the global has to be a **structure**.

One of the three parked bodies turned out to be a **profile** wall, not a
source wall: the source written on 20 October 2026, unchanged, gives
504 bytes under the pinned compiler and **512 exact bytes** under
`gnu-ee-trial-divpad`. That is a correction to what the earlier passes
concluded, and it is recorded in
[`matching-blockers.md`](../contributing/matching-blockers.md).

### Remaining float-copy families (third 21 October 2026 pass)

The third pass changed the way the work is divided: each agent proves
a family at **one** placement, and the integrator extends it afterwards, proving
every placement on its own bytes. Twenty batches took the first 2,400 of the
remaining float families, and the integrator re-proved every claimed row itself.

What the pass measured, beyond what the second pass had:

- the **order of the assignments** is a **rotation** of the source order: for
  the retail's `R1..Rn` the source writes `R1..R(n-2), Rn, R(n-1)`;
- the **order of the parameters** decides the schedule: putting the float
  first reproduces the retail where `(void *, void *, float)` does not;
- a **local pointer to the global** (`float *dst = &D_00383770;`) makes the
  global's page live across a call, so the compiler materialises it
  **before** the call, in a callee-saved register, as the retail does;
- the value written after a call must be **the return of the call**, not a
  constant;
- a global has **two addressing forms** in the retail — the page alone for
  the access at offset zero, the materialised address for the others — and
  a field at `+0x10` is often a **distinct symbol**;
- the `jal` target of the retail reads `(imm26 << 2) | (PC & 0xF0000000)`,
  not the PC-relative formula.

## With your own lawful pinned USA disc and matching local tools, run in WSL:

```sh
python3 tools/level_c_gate.py baserom/SCUS_976.15.iso \
  --boot baserom/SCUS_976.15 \
  --cpp build/toolchain/pinned/cpp --cc1 build/toolchain/pinned/cc1 --as build/toolchain/pinned/as \
  --linker /mnt/c/path/to/ld.exe \
  --extra-cc1 gnu-ee-trial=build/toolchain/gnu-ee-trial/cc1 \
  --extra-cc1 gnu-ee-trial-stack-slots=build/toolchain/gnu-ee-trial-stack-slots/cc1 \
  --extra-cc1 gnu-ee-trial-divpad=build/toolchain/gnu-ee-trial-divpad/cc1 \
  --extra-cc1 gnu-ee-trial-divpad-division-only=build/toolchain/gnu-ee-trial-divpad-division-only/cc1 \
  --extra-cc1 gnu-ee-trial-divpad-blockmove=build/toolchain/gnu-ee-trial-divpad-blockmove/cc1 \
  --extra-cc1 gnu-ee-trial-divpad-mulfeed=build/toolchain/gnu-ee-trial-divpad-mulfeed/cc1 \
  --extra-cc1 gnu-ee-trial-divpad-loadfeed=build/toolchain/gnu-ee-trial-divpad-loadfeed/cc1 \
  --extra-cc1 gnu-ee-trial-divpad-loadwriteback=build/toolchain/gnu-ee-trial-divpad-loadwriteback/cc1 \
  --extra-cc1 gnu-ee-trial-addu-inplace=build/toolchain/gnu-ee-trial-addu-inplace/cc1 \
  --extra-cc1 gnu-ee-trial-move-order=build/toolchain/gnu-ee-trial-move-order/cc1 \
  --extra-cc1 gnu-ee-trial-arg-clear=build/toolchain/gnu-ee-trial-arg-clear/cc1 \
  --extra-cc1 gnu-ee-trial-p2align=build/toolchain/gnu-ee-trial-p2align/cc1 \
  --extra-cc1 sdk991111=build/toolchain/sdk991111/cc1 \
  --extra-cc1 sdk991111cxx=build/toolchain/sdk991111cxx/cc1plus \
  --extra-cc1 sdk991111sumstore=build/toolchain/sdk991111sumstore/cc1 \
  --extra-cc1 sdk991111sync=build/toolchain/sdk991111sync/cc1 \
  --extra-as r5900-mfc1=build/toolchain/r5900-mfc1/as \
  --extra-as r5900-loop6=build/toolchain/r5900-loop6/as \
  --extra-as ee-frozen=build/toolchain/ee-frozen/as \
  --extra-as ps2eeas=/mnt/c/path/to/ProDG-2.0/ee/bin/Ps2EeAs.exe \
  --output-dir /home/you/rac5-level-c-trial
```

Each route needs its tool once a source selects it, also `--extra-cc1
prodg2953=PATH/cc1.exe` and `--extra-cc1 prodg2953cxx=PATH/cc1plus.exe` from ProDG
3.01. `--windows-runner PATH` starts these tools and the linker through a pinned
loader instead of WSL interop
([details](../contributing/toolchain.md#starting-the-windows-tools-without-interop)).

With the GNU tools rebuilt by `tools/compiler/build_gnu_ee.sh`
([getting the tools](../contributing/toolchain.md)), add `--unpinned-tools`: the gate
records each compiler or per-source assembler whose SHA-256 differs from its pin,
still requires every object and module hash, and reports `"qualifying_tools": false`.

`--refresh-bodies` rewrites the two hash columns of `body_sources.tsv` after a
full pass. Keep it out of ordinary runs: a stale hash must fail, not be repaired
silently. It refuses `--unpinned-tools`: hashes recorded with other tools would not
qualify.

The gates drop the build directory that `cc1 -g` records, for Windows paths too. On
22 December 2026 this changed the recorded object hashes of 42 `prodg2953` sources with
`-g`, which had held the directory of one PC in their debug symbols. Their code,
relocations and symbols are the same as before. A `-g` source whose hash was recorded
by an older gate through a Windows path needs one `--refresh-bodies` run.

`--jobs N` compiles independently named body sources concurrently and, in the
default linking mode, links their objects concurrently within each module.
The default is one job; compiled source and object hashes are still checked,
and linked placements are still
checked in order against the complete module hash. A local comparison with
four jobs reproduced the same 21 exact module hashes as the sequential pass.

`--batch-link-size 25` opts into multi-object SN links within each module;
`0` keeps individual links. A batch excludes conflicting global symbols and
repeated uses of one object, verifies each object hash before linking, then
checks each output section's address, size, body bytes and named import calls.
The complete module hash remains mandatory. The 25-object route reproduced
all 21 USA modules and 33,620 accepted placements with 2,398 SN link invocations;
at the 26 November 2026 snapshot it covers 79,703 placements with 4,617 invocations;
batch links run serially to avoid contention in the pinned linker.

A C function with compiler-emitted switch tables owns two ranges. The
function's body remains in the normal body catalogue, and
`config/levels/switch_tables.tsv` records its read-only section at every
placement. The gate checks a packed HI16/LO16 pair for each dispatch and
requires each case to be a packed local pointer inside the function.
Multiple tables can share the section, with only zero alignment words
between them. The provisional USA FRONTEND body at `0x01DAC0` uses two
40-byte tables with eight alignment bytes between them. The gate links
both sections from the same pinned object, compares their bytes,
substitutes both ranges into the module and checks the full image hash.
The tables contribute to placement data bytes in the gate report. Only
the compiled function body contributes to C code progress.

A row of four bytes is a float literal, not a table. The compilers used here
load most float constants with integer instructions, but `-0.0f` becomes a
word in `.rodata`. The gate accepts that word only when the object's word
equals the retail word at the recorded address, no relocation touches it,
every reference of the function loads it with `lwc1`, and no other body
refers to it. Every other read-only section must still be a switch table.

The function inventory starts an entry at every case label, so its entries
show such a function in pieces. Take the start, the end and the jump tables
from `config/levels/function_bounds.tsv` instead and place the whole function.
`python tools/level_function_bounds.py --check` refuses accepted C that covers
only part of a listed function, and a `switch_tables.tsv` row whose table is
not the measured one.


The ignored `build/level-c-gate/report.json` starts as `incomplete` with zero
matches on every run. A full pass reports the original scope (three accepted
functions: **556 unique C body bytes**, **2,076 placement bytes**) and the
level-body scope (at the 27 November 2026 snapshot, **82,771 placements** in **65,498 sources**,
**10,413,564 placement bytes**, **9,019,840 distinct-source bytes**). These are scoped matches, not a
qualified game-wide percentage. More functions require their own boundaries,
compiler controls and complete-program checks before their C bytes can be
counted.

`src/levels/shared/` contains the two explicitly authored witnesses from the
initial shared-level compiler trial. Later accepted bodies live in their
module's directory, or in `src/levels/shared/` when one source is linked in
several modules ([layout](../../src/levels/README.md)). The placement table
records that reuse, and the progress report counts each source
once in its distinct-source byte total.

Another 267 reviewed 28-byte placements link exactly from 253 C sources
(7,476 placement bytes, 7,084 distinct-source bytes). Each has one local
HI16 and one local LO16 relocation. Each retail interval ends with a return
at body byte 20 and its delay-slot instruction at byte 24; Ghidra identified
a function at every entry. Fourteen placements reuse an identical
source only after that source linked exactly at both sites. This includes
`FRONTEND:0x020968`, whose signed positive mask comparison retains the
retail instructions. All 21 complete USA modules remain exact.

Another 209 reviewed 28-byte call wrappers link exactly from 201 C sources
(5,852 placement bytes, 5,628 distinct-source bytes). Their single call
relocation preserves the local target or the named import. Eight duplicate
source placements were relinked at both sites before the complete-module
gate. Every retail interval has a return at byte 20 and its delay slot at
byte 24. The other 23 reviewed call bodies remain uncounted with C attempts
under `nonmatching/levels/`.

Another 81 reviewed 28-byte local-data placements link exactly from 76 C
sources (2,268 placement bytes, 2,128 distinct-source bytes). Their three or
four local relocations cover paired global reads, conditional updates, byte
extraction and a pointer-based difference. Five identical sources link at two
level placements each. Every reviewed retail interval returns at byte 20 with
its delay slot at byte 24, and all 21 complete modules remain exact.

Another 246 reviewed 32-byte call wrappers link exactly from 238 C sources
(7,872 placement bytes, 7,616 distinct-source bytes). The single call
relocation at each site preserves its local target or the named `memset`
import. Eight identical sources were relinked at a second placement. Every
retail interval returns at byte 24 with its delay slot at byte 28; the full
21-module gate remains exact.

Another 131 reviewed 32-byte local-data placements link exactly from 125 C
sources (4,192 placement bytes, 4,000 distinct-source bytes). Each has one
local HI16/LO16 pair. Six identical sources were relinked at their other
placement. All 151 reviewed retail intervals return at byte 24 with their
delay slot at byte 28; the 20 halfword-mask candidates that remain
nonmatching are retained under `nonmatching/levels/` and receive no C credit.

Another 94 reviewed 32-byte placements with three, four or six body
relocations link exactly from 90 C sources (3,008 placement bytes, 2,880
distinct-source bytes). Twenty named `SND_Fixup` calls keep their import
identity, and the local calls keep their measured targets. Four identical
sources were relinked at both sites. Every retail interval returns at byte
24 with its delay slot at byte 28, and all 21 modules remain exact.

Another 209 reviewed 36-byte call bodies link exactly from 182 C sources
(7,524 placement bytes, 6,552 distinct-source bytes). Their local calls keep
the measured targets. Twenty-seven placements reuse an identical source only
after exact relinking at the other site. The floating-point, unsigned literal
and output-pointer parameter forms reproduce the retail argument registers.
Every retail interval returns at byte 28 with its delay slot at byte 32, and
the complete 21-module gate remains exact.

Another 186 reviewed 36-byte placements with two body relocations link
exactly from 179 C sources (6,696 placement bytes, 6,444 distinct-source
bytes). They include local data references and two-call forms. Seven identical
sources were relinked at their other placements. All 190 reviewed retail
intervals return at byte 28 with their delay slot at byte 32; four remaining
pointer-condition bodies have retained C under `nonmatching/levels/` and
receive no C credit.

Another 230 reviewed 36-byte placements with three to eight body relocations
link exactly from 222 C sources (8,280 placement bytes, 7,992 distinct-source
bytes). The 20 named `SND_FixupSoundSignaturesIOP` imports retain their exact
identity, and local calls keep their measured targets. Eight identical
sources were relinked at both sites. Every retail interval returns at byte
28 with its delay slot at byte 32, and all 21 modules remain exact.

Another 226 reviewed 40-byte call bodies link exactly from 204 C sources
(9,040 placement bytes, 8,160 distinct-source bytes). Thirteen named
`SignalSema` calls keep their import identity; the other calls keep their
measured local targets. Twenty-two identical sources were relinked at a
second placement. Every retail interval returns at byte 32 with its delay
slot at byte 36, and all 21 modules remain exact.

Another 256 reviewed 40-byte placements with two body relocations link
exactly from 256 C sources (10,240 placement and distinct-source bytes).
They include local data, two-call bodies and 11 named
`g_bRenderPlayerShadow` data relocations. All 274 reviewed retail intervals
return at byte 32 with their delay slot at byte 36. The 18 sign-test and
boolean candidates retained under `nonmatching/levels/` receive no C credit;
all 21 complete modules remain exact.

Another 91 reviewed 40-byte placements in levels 19–24 link exactly from
91 C sources (3,640 placement and distinct-source bytes). Their local data,
two-call and named-data forms extend the preceding 40-byte evidence. Seven
other reviewed placements have retained C attempts for the same signed-test
and boolean-conversion differences and receive no C credit. All 98 retail
intervals return at byte 32 with their delay slot at byte 36, and all 21
complete modules remain exact.

Another 226 reviewed 40-byte placements with three or more relocations link
exactly from 216 authored C sources (9,040 placement bytes and 8,640 distinct
source bytes). Ten sources serve both levels 15 and 21; each source linked
exactly at both sites before the complete 21-module gate. The 15 other
reviewed placements retain C under `nonmatching/levels/` and earn no C credit.
Every retail interval returns at byte 32 with its delay slot at byte 36.

Another 108 reviewed 44-byte placements with one call relocation link exactly
from 96 authored C sources (4,752 placement bytes and 4,224 distinct-source
bytes). Twelve additional placements reuse an identical source after that
source linked exactly at each site. Five integer-modulo bodies require the
existing per-source `-mno-check-zero-division` flag; the level-body gate now
applies these opted-in flags. The other 80 reviewed C attempts remain under
`nonmatching/levels/` without match credit. Every retail interval returns at
byte 36 with its delay slot at byte 40. All 21 complete modules remain exact.

Another 200 reviewed 44-byte placements with two relocations link exactly
from 192 authored C sources (8,800 placement bytes and 8,448 distinct-source
bytes). Eight additional placements reuse an identical source only after the
canonical source linked exactly at both sites. The other 83 reviewed C
attempts remain under `nonmatching/levels/` without match credit. Every
retail interval returns at byte 36 with its delay slot at byte 40; all 21
complete modules remain exact.

Another 155 reviewed 44-byte placements with three relocations link exactly
from 146 authored C sources (6,820 placement bytes and 6,424 distinct-source
bytes). Nine additional placements reuse an identical source only after the
canonical file linked exactly at both sites. One further call wrapper has
retained C under `nonmatching/levels/` without match credit. Every retail
interval returns at byte 36 with its delay slot at byte 40, and all 21
complete modules remain exact.

Another 115 reviewed 44-byte placements with four relocations link exactly
from 109 authored C sources (5,060 placement bytes and 4,796 distinct-source
bytes). Six additional placements reuse an identical source after the
canonical file linked exactly at both sites. The named
`PS2HEAP_Free__FPv` import remains named at its 20 call placements. Twenty
other reviewed C attempts stay in `nonmatching/levels/` without match credit.
All 135 retail intervals return at byte 36 with their delay slot at byte 40;
all 21 complete modules remain exact.

All 130 reviewed 44-byte placements with five or six relocations link exactly
from 124 authored C sources (5,720 placement bytes and 5,456 distinct-source
bytes). Six placements reuse a source only after the canonical file linked
exactly at both sites. The two-global call wrappers require two natural C
evaluation orders: 60 read the second value into a local before the call,
while 20 link with direct arguments. Twenty other bodies copy quadwords from
the first call's result using 64-bit C types. Each retail interval returns at
byte 36 with its delay slot at byte 40; all 21 complete modules remain exact.

Another 342 reviewed 48-byte placements with one or two relocations link
exactly from 329 authored C sources (16,416 placement bytes and 15,792
distinct-source bytes). Thirteen additional placements reuse an identical
source after exact relinks with the canonical file. Four signed-modulo
wrappers use the measured per-source division flag; the 20 null-guarded
wrappers qualify their error callee as nonreturning, matching the retail
control flow. A packed C structure reproduces one unaligned 16-byte copy.
Eleven reviewed C attempts remain under `nonmatching/levels/` without match
credit. Every retail interval returns at byte 40 with its delay slot at byte
44; all 21 complete modules remain exact.

Another 116 reviewed 48-byte placements with three relocations link exactly
from 111 authored C sources (5,568 placement bytes and 5,328 distinct-source
bytes). Five additional placements reuse an identical source after exact
relinks with the canonical file. Two other reviewed address forms retain C
under `nonmatching/levels/` without match credit. Every retail interval
returns at byte 40 with its delay slot at byte 44; all 21 complete modules
remain exact.

Another 99 reviewed 48-byte placements with four or more relocations link
exactly from 95 authored C sources (4,752 placement bytes and 4,560
distinct-source bytes). Four additional placements reuse an identical
source only after it linked exactly at both sites. Fifty named `memset`
imports retain their names. Forty-three other reviewed C attempts stay in
`nonmatching/levels/` without match credit. Every retail interval returns
at byte 40 with its delay slot at byte 44; all 21 complete modules remain
exact.

Another 82 reviewed relocation-bearing placements of 176–196 bytes link
exactly from 78 authored pure C sources (15,492 placement bytes and 14,736
distinct-source bytes). Four placements reuse a canonical source after an
independent exact link and equal object hash at each placement. The four
source forms initialize pointer fields, update a bounded range, update an
effect state and guard a state transition. Sixteen other representative C
attempts stay in `nonmatching/levels/` with measured first differences and
reopening conditions; the other 327 candidate sites receive no C credit.
All 21 complete USA modules remain exact.

Another 122 reviewed relocation-bearing placements of 76–80 bytes link
exactly from 107 authored pure C sources (9,512 placement bytes and 8,324
distinct-source bytes). Fifteen placements reuse canonical C after an
independent exact link and object-hash check. Six source forms cover a
four-call sequence, a six-call sequence, allocation followed by the named
`memset` import, a callback wrapper, a guarded frontend state update and a
frontend forwarding wrapper with its stack argument. The other 14
representative C attempts remain under `nonmatching/levels/` without match
credit; 280 candidate sites remain unaccepted. All 21
complete USA modules remain exact.

Another 101 reviewed relocation-bearing placements of 68–72 bytes link
exactly from 96 authored pure C sources (7,192 placement bytes and 6,836
distinct-source bytes). Five placements reuse canonical C after independent
exact links and object-hash checks. The five forms cover a frontend loop,
the named `memset` import, a global-table search, guarded calls and a
stack-buffer call. Fifteen other representative C attempts remain under
`nonmatching/levels/` without match credit; 301 candidate sites remain
unaccepted. All 21 complete USA modules remain exact.

Another 120 reviewed 68-byte placements link exactly from 97 authored pure C
sources (8,160 placement bytes and 6,596 distinct-source bytes). Twenty-three
placements reuse canonical C after independent exact links and object-hash
checks. A single C definition for two named `memset` calls serves twenty
raw-identical placements; other forms update globals, test state, forward
calls and preserve a shared record layout. Thirteen other representative C
attempts remain under `nonmatching/levels/` without match credit; 159
candidate sites remain unaccepted. All 21 complete USA modules remain exact.

Another 158 reviewed relocation-bearing placements of 72–84 bytes link
exactly from 153 authored pure C sources (12,236 placement bytes and 11,844
distinct-source bytes). Five placements reuse canonical C after independent
exact links and object-hash checks. Nine source forms cover hashed-value
stores, repeated calls, state initialization, two table scans and a measured
0x58-byte record with its writable field at offset 0x3c. Eleven other
representative C attempts remain under `nonmatching/levels/` without match
credit; 195 candidate sites remain unaccepted. All 21 complete USA modules
remain exact.

Another 119 reviewed relocation-bearing placements of 80–100 bytes link
exactly from 113 authored pure C sources (11,120 placement bytes and 10,560
distinct-source bytes). Six placements reuse canonical C after independent
exact links and object-hash checks. Two dispatchers compare symbolic function
addresses, three forms issue direct call sequences, and a named ATRAC stop
wrapper passes the instance from its list entry. The former retained ATRAC C
has been promoted into the level body tree. Fifteen other representative C
attempts remain under `nonmatching/levels/` without match credit; 266
candidate sites remain unaccepted. All 21 complete USA modules remain exact.

Another 124 reviewed relocation-bearing placements of 120–128 bytes link
exactly from 118 authored pure C sources (15,204 placement bytes and 14,468
distinct-source bytes). Six placements reuse canonical C after independent
exact links and object-hash checks. Five forms cover a frontend file-close
loop, UI state handling, named `sscanf`, guarded frees and two conditional
calls. Fifteen other representative C attempts remain under
`nonmatching/levels/` without match credit; 354 candidate sites remain
unaccepted. All 21 complete USA modules remain exact.

Another 410 bounded USA relocation-bearing candidate sites of 129–175 bytes
have Ghidra-corroborated complete body extents: all 410 match the inventory.
Thirteen pure C forms reproduce **268 placements from 237 authored sources**
(44,324 placement bytes and 176,948 distinct-source bytes). One form is exact
only under the qualified `gnu-ee-trial-divpad` profile, and one form uses the
measured per-source `-mno-check-zero-division` flag. The forms include a
one-element pool-alignment loop, a heap sift-down, a heap extraction pass, a
state `switch`, a parameter decoder, an ordered-insertion loop, a 64-bit flag
update with two calls, a dispatcher, a list insertion and destruction pair, a
table loop and a sound-bank teardown.

Seven other representative C attempts were retained with measured first
differences and reopening conditions. The [lowercase copy](../../src/levels/shared/FRONTEND_01C9C0.c)
now links all 160 bytes in each of its 21 USA placements. The
[heap extraction helper](../../src/levels/01_pokitaru/LEVEL_01_036F58.cc) linked 148 of
160 bytes then, and matches as C++ since 22 December 2026. The other 142 candidate sites receive no match credit. All 21
complete USA modules remain exact. The
[frontend range lookup](../../src/levels/frontend/FRONTEND_014838.c) has since
been matched at its frontend placement.

Another 1,666 bounded USA relocation-bearing candidate sites of 129–200 bytes
have Ghidra-corroborated complete body extents: all 1,666 match the inventory.
Seventeen pure C forms reproduce **361 placements from 344 authored sources**
(60,892 placement bytes and 204,070 distinct-source bytes). Thirty-nine
placements are exact only under the qualified `gnu-ee-trial-divpad` profile
and twenty under `sdk991111`; the rest use the pinned chain. The forms include
a table-scan loop, a frontend pad/state sequence, a guarded index loop, a
float wrapper, a pool-element append, a list teardown, a sound dispatcher and
several dispatch chains.

Forty-seven other representative C attempts remain under `nonmatching/levels/`
with measured first differences and reopening conditions; the remaining
candidate sites receive no match credit. All 21 complete USA modules remain
exact.

Another 1,206 bounded USA candidates of 104–200 bytes were selected in two
later scopes (647 and 559 sites), each with Ghidra-corroborated body extents.
Twenty forms reproduce **459 placements from 388 authored sources** (79,056
placement bytes and 265,765 distinct-source bytes). One form uses the
qualified `gnu-ee-trial` profile, one `gnu-ee-trial-divpad`, one the
`-mno-check-zero-division` flag, and one the newly qualified `ps2eeas`
assembler route; the rest use the pinned chain.

Twenty-eight other representative C attempts remain under
`nonmatching/levels/` with measured first differences and reopening
conditions; the remaining candidate sites receive no match credit. All 21
complete USA modules remain exact.

Another 559 bounded USA candidates of 148–192 bytes were selected with
Ghidra-corroborated extents. Eighteen forms reproduce **334 placements from
288 authored sources** (54,792 placement bytes and 185,262 distinct-source
bytes). One form uses `gnu-ee-trial`, one `gnu-ee-trial-divpad`, one
`sdk991111`, and one the `ps2eeas` assembler with the measured
`-malign-functions=2` flag; the rest use the pinned chain. Twelve other
representative C attempts remain under `nonmatching/levels/` with measured
first differences and reopening conditions. All 21 complete USA modules
remain exact.

Another 80 selected masked leads of at most 200 bytes covered 1,533 USA
candidate sites. Boundary review split one apparent 124-byte interval into a
64-byte called function and a separate 60-byte address-taken `qsort` callback
at each of twenty modules; the composite interval earns no credit. Thirty-one
other forms and both split functions reproduce **618 placements from 561 C
sources** (72,464 placement bytes and 65,748 distinct-source bytes). One
132-byte form uses five source variants on the already hash-pinned, per-source
`ps2eeas` assembler route at twenty placements. The 66 corrected declarations
in already accepted C sources retain their prior object hashes.

Forty-eight representative C forms remain under `nonmatching/levels/`, with
their measured first differences and reopening conditions. They cover 414
individually tested nonmatching sites; another 521 sites in the selection have
not been claimed exact. A resource-selection form is withheld even though an
earlier C version linked exactly at twenty sites: its variable C shift lacked
a proven input bound and could be undefined. All 21 complete USA modules
remain exact. No PAL placement is counted here.

Another 80 selected USA masked leads of at most 200 bytes covered 1,420
candidate sites. Thirty-five forms reproduce **612 placements from 590 authored
C sources** (62,224 bytes by placement and 60,316 distinct-source bytes). One
124-byte form has seven exact placements and twelve defined C nonmatches; the
seven exact callers use one separately verified typed 8-byte stub source. Only
those seven accepted stub rows change source, leaving 2,226 placements on the
original shared stub. Thirty-two previously accepted C sources received
corrected prototypes for the 132-byte callback family; their 33 linked
placements retain the same object hashes. The already pinned `ps2eeas`
assembler is selected for 36 new
canonical sources covering two measured 32- and 112-byte forms, not globally.

Forty-five representative C attempts are retained under `nonmatching/levels/`
with measured first differences and reopening conditions. Their forms include
460 individually tested nonmatching sites; another 329 selected sites remain
untested. At that snapshot, nineteen locally exact 68-byte setter placements
remained uncredited while the accepted caller ABI chain was reviewed. All 21 complete USA modules
remain exact; no PAL placement is counted here. The distinct-function
denominator is still unqualified.

The previously held 68-byte setter now reproduces **nineteen USA
placements from eighteen authored C sources** (1,292 bytes by placement and
1,224 distinct-source bytes). Its direct accepted-C caller graph was closed
over 322 edges: 153 accepted sources received consistent prototypes while
retaining their object hashes at 160 placements; 36 already compatible
sources remained unchanged. The terminal 80-byte getters and related callees
serve as boundary and ABI witnesses, not new C matches. All 21 complete USA
modules remain exact; no PAL placement is credited. The distinct-function
denominator remains unqualified.

Another 80 reviewed USA masked leads of at most 200 bytes covered 1,229
candidate sites. Thirty-three forms reproduce **489 placements from 474
authored C sources** (53,516 bytes by placement and 52,020 distinct-source
bytes). Three dependencies were promoted together with their callers: 23
accepted C sources received corrected prototypes or a bounded float array
while keeping their object hashes at 25 accepted placements, and seven 8-byte
stub placements now use one typed C source. The other 2,219 placements keep
their original shared stub. Existing qualified compiler profiles suffice;
the 21 complete USA modules remain byte-exact.

Forty-two representative measured differences and five additional defined C
witnesses under semantic review remain in `nonmatching/levels/`. Of the 1,229
selected sites, 669 have measured nonmatching C and 71 remain semantic holds;
none is untested. Locally equal bytes in a held source earn no C credit.
No PAL placement is counted, and the distinct-function denominator remains
unqualified.

Another 309 reviewed USA bounded candidates of 68–76 bytes, from the
40–76-byte candidates whose relocation-masked form had no retained attempt,
link exactly from 248 authored pure C sources (22,440 placement bytes and
18,004 distinct-source bytes). Seventy representative sources carry 131
placements: 61 of them reuse an identical source only after an independent
exact link at each site. The other 178 placements use one source each, a copy
of an exact representative whose address-carrying names are rewritten for that
placement and which then links exactly on its own bytes. One 72-byte two-word
record return is exact at its thirteen placements only with the already pinned
per-source `ps2eeas` assembler. Nine representative C attempts remain under
`nonmatching/levels/` with measured first differences and reopening
conditions. Twenty-five further forms covering 78 placements link byte-exact
but are held for ABI review, because their prototypes disagree with accepted
callers or callees; their representative C is retained under
`nonmatching/levels/` and earns no credit. All 21 complete USA modules remain
exact; no PAL placement is counted, and the distinct-function denominator
remains unqualified.

Another 644 reviewed USA bounded candidates of 80–200 bytes link exactly
(58,800 placement bytes): 572 new authored pure C sources (51,608
distinct-source bytes) and eight already accepted sources, each relinked at
its new placement. The selection covers the relocation-masked forms of 61–120
bytes that had no retained attempt and the forms of up to 200 bytes that
already had an accepted placement. Fifty-nine placements reuse an identical
new source after an independent exact link at each site; the other per-placement
sources are copies of an exact representative whose address-carrying names
are rewritten for that placement and then linked on its own bytes. Six
hundred and seventeen placements use the pinned chain, 20 the qualified
`gnu-ee-trial-divpad` profile and seven `gnu-ee-trial`; two placements of
one modulo body use the existing per-source `-mno-check-zero-division` flag,
with a constant non-zero divisor. Eleven near misses keep their best C under
`nonmatching/levels/` with measured first differences; 219 further
placements in 63 forms link byte-exact but are held for ABI review, with one
representative source each under `nonmatching/levels/` where the form had no
accepted source. All 21 complete USA modules remain exact; no PAL placement
is counted, and the distinct-function denominator remains unqualified.

A further 697 reviewed USA bounded candidates of 100–200 bytes link exactly
(88,376 placement bytes) from 670 new authored pure C sources (84,800
distinct-source bytes). They come from the 748 relocation-masked forms of
100–200 bytes that had no retained attempt (213 of 100–120 bytes and 535 of
124–200 bytes), worked in parallel on two machines and verified again before
integration. Twenty-seven placements reuse an identical new source after an
independent exact link at each site; the other per-placement sources are
copies of an exact representative whose address-carrying names are rewritten
for that placement and then linked on their own bytes. Six hundred and
seventy-three placements use the pinned chain and 24 `gnu-ee-trial`. One
divisor-search helper with variable divisors uses the existing per-source
`-mno-check-zero-division` flag at its twelve placements, because those retail
bodies carry no divide-by-zero trap. A further 748 placements in 104 forms
link byte-exact but are held for ABI review, with one representative source
each under `nonmatching/levels/`. All 21 complete USA modules remain exact; no
PAL placement is counted, and the distinct-function denominator remains
unqualified.

The ABI holds of the three previous selections were reviewed again with two
prototype rules that leave every linked byte unchanged. A held caller that
declared a callee `void` where the accepted definition returns a value now
declares the definition's return class. Where held callers pass arguments to
an accepted parameterless constant stub, that callee placement moves to a typed
stub source with the callers' argument classes, but only after every accepted
and held caller of it agrees: six typed stub sources now carry 127 accepted
placements that previously used `FRONTEND_001E08.c` (106), `FRONTEND_003E10.c`
(20) and `FRONTEND_0025B0.c` (1), each linked exact at its placement. This
releases **142 placements in 13 forms from 142 authored pure C sources**
(19,192 bytes by placement and distinct-source bytes alike), all on the pinned
chain; their retained representatives leave `nonmatching/levels/`. The same
review corrected the private prototype checker, which had read call statements
such as `return func_X(a);` as declarations; no source accepted in those
selections had a conflict hidden by it. A further 899 byte-exact placements in
175 forms stay held. All 21 complete USA modules remain exact; no PAL placement
is counted, and the distinct-function denominator remains unqualified.

Retry passes over the open forms of up to 200 bytes reproduce **475 further
USA placements from 424 authored pure C sources** (41,412 bytes by placement
and 39,416 distinct-source bytes) in 44 forms of 12–200 bytes. Most (330
placements) belong to forms that already had a retained attempt and were
restarted from it; the others belong to forms whose first attempt in the
earlier selections did not match. Fifty-one placements reuse an identical
source after an independent exact link at each site. Four hundred and fifty
placements use the pinned chain, 21 the qualified `sdk991111` profile and four
`gnu-ee-trial`; one modulo-by-twelve body uses the existing per-source
`-mno-check-zero-division` flag at its thirteen placements. The two prototype
rules above release 33 of these placements and move 26 accepted placements of
`FRONTEND_001E08.c` to two typed stub sources. The 211 retained attempts of
the now accepted forms leave `nonmatching/levels/`, and the blocker entries
that cited them link the accepted sources instead. A further 294 placements
in 22 forms link byte-exact but stay held for ABI review, with one
representative each under `nonmatching/levels/` (under its `alternatives/`
directory where an earlier attempt is already retained). All 21 complete USA
modules remain exact; no PAL placement is counted, and the distinct-function
denominator remains unqualified.

A further retry pass reproduces **261 USA placements from 252 authored pure C
sources** (21,100 bytes by placement and 20,432 distinct-source bytes) in 57
forms of 32–196 bytes; 220 of them belong to forms with a retained attempt.
Nine placements reuse an identical source after an independent exact link at
each site. Two hundred and fifty-three placements use the pinned chain, six
`gnu-ee-trial` and one each the qualified `gnu-ee-trial-divpad` and
`sdk991111` profiles. One accepted placement of `FRONTEND_001E08.c` moves to a
typed stub source under the prototype rules above. An exact 60-byte candidate
at `LEVEL_15`/`LEVEL_21` `0x0F78B8` is not counted: that interval holds two
functions, and its second one is already accepted on its own. The 112
retained attempts of the newly accepted forms leave `nonmatching/levels/`; a
further 203 placements in 23 forms link byte-exact but stay held for ABI
review. All 21 complete USA modules remain exact; no PAL placement is counted,
and the distinct-function denominator remains unqualified.

Two further reviews add **743 USA placements from 581 authored pure C
sources** (96,144 bytes by placement and 78,672 distinct-source bytes) in 113
forms of 20–316 bytes. A retry pass over forms with retained attempts
reproduces 578 placements, and per-placement address variants of accepted
sources reproduce 150 more placements of forms that already had an accepted
member; each variant links exactly on its own bytes. A hundred and
sixty-two placements reuse an identical source after an independent exact link
at each site. Six hundred and six placements use the pinned chain, 87 the
qualified `gnu-ee-trial-divpad` profile, 28 `sdk991111` and 22
`gnu-ee-trial`; six variants keep the per-source assembler route of their
origin source (five `ps2eeas`, one `ee-frozen`), and four keep its per-source
flag (three `-mno-check-zero-division`, one `-malign-functions=2`). The
prototype rules above release 15 of these placements and move 14 accepted stub
placements to two typed stub sources. The 216 retained attempts of the newly
accepted forms leave `nonmatching/levels/`, and a further 228 placements in 53
forms link byte-exact but stay held for ABI review. All 21 complete USA
modules remain exact; no PAL placement is counted, and the distinct-function
denominator remains unqualified.

The rest of that retry pass reproduces **765 USA placements from 535
authored pure C sources** (87,540 bytes by placement and 62,688
distinct-source bytes) in 57 forms of 28–196 bytes; 230 placements reuse an
identical source after an independent exact link at each site. Seven hundred
and forty-four placements use the pinned chain and 21 the qualified
`sdk991111` profile. Two exact forms are not counted because their C reaches
the retail bytes only through constructs that steer code generation: the
140-byte `FRONTEND:0x0249D8`, accepted in #229 through a `volatile` pointee
that forces a 64-bit load, is withdrawn, and the 140-byte clamp at
`FRONTEND:0x012600` and its 20 level copies, exact only with a local zero
temporary, is not accepted. Both are kept under
`nonmatching/levels/alternatives/`. The 148 retained attempts of the newly
accepted forms leave `nonmatching/levels/`, and a further 305 placements in
23 forms link byte-exact but stay held for ABI review. All 21 complete USA
modules remain exact; no PAL placement is counted, and the distinct-function
denominator remains unqualified.

Forms that had never been attempted, of 201–300 and 401–600 bytes, reproduce
**730 USA placements from 600 authored pure C sources** (191,992 bytes by
placement and 157,576 distinct-source bytes) in 113 forms of 204–556 bytes:
674 placements of 201–300 bytes and 56 of 401–600 bytes. A hundred and thirty
placements reuse an identical source after an independent exact link at each
site; the other per-placement sources are copies of an exact representative
whose address-carrying names are rewritten for that placement and then linked
on their own bytes. Four hundred and ninety-nine placements use the pinned
chain, 142 the qualified `gnu-ee-trial-divpad` profile, 86 `gnu-ee-trial` and
three `gnu-ee-trial-divpad-blockmove`. The prototype rules above release 46 of
these placements and move 92 accepted stub placements to five typed stub
sources. A further 395 placements in 49 forms link byte-exact but stay held
for ABI review. All 21 complete USA modules remain exact; no PAL placement is
counted, and the distinct-function denominator remains unqualified.

More of those never-attempted forms reproduce **520 USA placements from 505
authored pure C sources** (175,068 bytes by placement and 171,304
distinct-source bytes) in 60 forms of 204–536 bytes: 323 placements of
201–300 bytes and 197 of 401–600 bytes; fifteen placements reuse an identical
source after an independent exact link at each site. Three hundred and
sixty-eight placements use the pinned chain, 77 the qualified
`gnu-ee-trial-divpad` profile, 59 `gnu-ee-trial` and sixteen
`gnu-ee-trial-divpad-blockmove`. A 436-byte body that stores a float through
its integer bits is exact at its twelve placements only with the qualified
per-source `r5900-mfc1` assembler route (31 words differ with the base
assembler), and three forms use the existing per-source
`-mno-check-zero-division` flag at fourteen placements, for variable and
constant divisors whose retail bodies carry no divide-by-zero trap. The
prototype rules above release 63 of these placements and move seven accepted
stub placements to three typed stub sources. A further 472 placements in 40
forms link byte-exact but stay held for ABI review. All 21 complete USA
modules remain exact; no PAL placement is counted, and the distinct-function
denominator remains unqualified.

A further 56 never-attempted forms reproduce **339 USA placements from 274
authored pure C sources** (106,064 bytes by placement and 78,052
distinct-source bytes) of 204–560 bytes: 252 placements of 201–300 bytes and
87 of 401–600 bytes; sixty-five placements reuse an identical source after an
independent exact link at each site. One hundred and eighty-eight placements
use the pinned chain, 77 `gnu-ee-trial`, 73 the qualified
`gnu-ee-trial-divpad` profile and one `gnu-ee-trial-divpad-blockmove`; two
forms of 216 and 224 bytes use the existing per-source
`-mno-check-zero-division` flag at fourteen placements. The prototype rules
above release two of these placements and move one accepted stub placement
to a typed stub source. A further 332 placements in 44 forms link byte-exact
but stay held for ABI review. All 21 complete USA modules remain exact; no
PAL placement is counted, and the distinct-function denominator remains
unqualified.

Retries of earlier attempts and further never-attempted forms reproduce
**1,072 USA placements from 911 authored pure C sources** (287,132 bytes by
placement and 221,636 distinct-source bytes) in 191 forms of 80–728 bytes.
Six hundred and twenty-two placements of up to 200 bytes and 32 of 201–300
bytes come from forms whose earlier attempts did not match; 147 placements of
301–400 bytes, 177 of 401–600 bytes and 94 of 601–800 bytes come from forms
never attempted before. A hundred and sixty-one placements reuse an identical
source after an independent exact link at each site. Seven hundred and
forty-four placements use the pinned chain, 183 `gnu-ee-trial`, 119 the
qualified `gnu-ee-trial-divpad` profile and 26
`gnu-ee-trial-divpad-blockmove`. Bodies of 440 and 104 bytes whose retail
code branches right after an mfc1 are exact at fourteen placements only with
the qualified per-source `r5900-mfc1` assembler route, and a 120-byte body is
exact at its two placements only with the `ps2eeas` route, which places a
floating-point hazard nop after a join label; four forms use the existing
per-source `-mno-check-zero-division` flag at 43 placements. The prototype
rules above release 67 of these placements and move five accepted stub
placements to three typed stub sources. A further 631 placements in 107
forms link byte-exact but stay held for ABI review. All 21 complete USA
modules remain exact; no PAL placement is counted, and the distinct-function
denominator remains unqualified.

Further forms reproduce **1,117 USA placements from 962 authored pure C
sources** (344,828 bytes by placement and 268,728 distinct-source bytes) in
166 forms of 44–916 bytes. Six hundred and ninety-six placements in 96 forms
are new matches: 102 of up to 200 bytes, 216 of 201–300 bytes, 110 of
301–400 bytes, 196 of 401–600 bytes, 54 of 601–800 bytes and 18 of 801–1000
bytes. The other 421 placements in 70 forms were byte-exact before but held
for ABI review; their sources now declare every local callee, and define
their own function, with the ABI classes of the accepted definitions and
callers, and each was linked again at its own placement. A hundred and
fifty-five placements reuse an identical source after an independent exact
link at each site. Eight hundred and fifteen placements use the pinned
chain, 155 `gnu-ee-trial`, 126 the qualified `gnu-ee-trial-divpad` profile
and 21 `sdk991111`; a 248-byte body is exact at its seventeen placements only
with the qualified per-source `r5900-mfc1` assembler route, and five forms
use the existing per-source `-mno-check-zero-division` flag at 38
placements. The prototype rules above release 29 of these placements and
move two accepted stub placements to a typed stub source. A further 733
placements in 83 forms link byte-exact but stay held for ABI review. All 21
complete USA modules remain exact; no PAL placement is counted, and the
distinct-function denominator remains unqualified.

Prototype reconciliation and further matches reproduce **1,412 USA
placements from 1,300 authored pure C sources** (377,048 bytes by placement
and 341,460 distinct-source bytes) in 217 forms of 12–1,228 bytes. Nine
hundred and ninety-three placements in 159 forms were byte-exact before but
held for ABI review and are accepted after their sources were retyped to
agree with the accepted definitions and callers; the other 419 placements in
58 forms are new matches: 47 of up to 200 bytes, 274 of 301–400 bytes, 52 of
601–800 bytes, 34 of 801–1000 bytes and 12 of 1001–2000 bytes. A hundred and
twelve placements reuse an identical source after an independent exact link
at each site. One thousand one hundred and twenty-six placements use the
pinned chain, 136 `gnu-ee-trial`, 81 the qualified `gnu-ee-trial-divpad`
profile, 42 `sdk991111` and 27 `gnu-ee-trial-divpad-blockmove`; a 684-byte
body is exact at its two placements only with the qualified per-source
`r5900-mfc1` assembler route, and four forms use the existing per-source
`-mno-check-zero-division` flag at 54 placements. The prototype rules above
release 56 of these placements and move twenty accepted stub placements to
two typed stub sources. A further 775 placements in 74 forms link byte-exact
but stay held for ABI review. All 21 complete USA modules remain exact; no
PAL placement is counted, and the distinct-function denominator remains
unqualified.

A further **460 USA placements from 430 authored pure C sources** (194,592
bytes by placement and 184,124 distinct-source bytes) in 56 forms of
196–1,184 bytes are accepted. A hundred and ninety-one placements in 14 forms
were byte-exact before but held for ABI review and are accepted after their
sources were retyped to agree with the accepted definitions and callers; the
other 269 placements in 42 forms are new matches: 211 of 301–400 bytes, 18 of
601–800 bytes, 38 of 801–1000 bytes and two of 1001–2000 bytes. Thirty
placements reuse an identical source after an independent exact link at each
site. Three hundred and forty-five placements use the pinned chain, 73 the
qualified `gnu-ee-trial-divpad` profile, 39 `gnu-ee-trial` and three
`gnu-ee-trial-divpad-blockmove`; a 780-byte body is exact at its sixteen
placements only with the qualified per-source `r5900-mfc1` assembler route,
a 312-byte body at its two placements only with the `ps2eeas` route, and two
forms use the existing per-source `-mno-check-zero-division` flag at nine
placements. The prototype rules above release one of these placements and
move three accepted stub placements to two typed stub sources. A further 325
placements in 31 forms link byte-exact but stay held for ABI review. All 21
complete USA modules remain exact; no PAL placement is counted, and the
distinct-function denominator remains unqualified.

A further **431 USA placements from 375 authored pure C sources** (210,348
bytes by placement and 187,616 distinct-source bytes) in 47 forms of
312–1,688 bytes are accepted. Forty-seven placements in seven forms were
byte-exact before but held for ABI review and are accepted after their
sources were retyped to agree with the accepted definitions and callers; the
other 384 placements in 40 forms are new matches: 245 of 301–400 bytes, 119
of 401–600 bytes and 20 of 1001–2000 bytes. Fifty-six placements reuse an
identical source after an independent exact link at each site. A hundred and
thirty-three placements use `gnu-ee-trial`, 127 the qualified
`gnu-ee-trial-divpad` profile, 125 the pinned chain and 46
`gnu-ee-trial-divpad-blockmove`; two adjacent bodies of 380 and 384 bytes
are exact at twenty placements each only with the qualified per-source
`r5900-mfc1` assembler route, a 392-byte body at four placements only with
the `ps2eeas` route, and four forms use the existing per-source
`-mno-check-zero-division` flag at 28 placements. The prototype rules above
release 25 of these placements. A further 376 placements in 40 forms link
byte-exact but stay held for ABI review. All 21 complete USA modules remain
exact; no PAL placement is counted, and the distinct-function denominator
remains unqualified.

A further **91 USA placements from 89 authored pure C sources** (36,676
bytes by placement and 35,928 distinct-source bytes) in 14 forms of 336–580
bytes are accepted: 62 placements in seven forms after prototype
reconciliation of held byte-exact sources, and 29 placements in seven forms
as new matches of 301–600 bytes. Fifty-nine placements use the pinned
chain, 24 the qualified `gnu-ee-trial-divpad` profile and eight
`gnu-ee-trial`; a 460-byte body is exact at its placement only with the
qualified per-source `r5900-mfc1` assembler route, and one form uses the
existing per-source `-mno-check-zero-division` flag at twelve placements.
The prototype rules above release 20 of these placements and move three
accepted stub placements to a typed stub source. A further 118 placements in
ten forms link byte-exact but stay held for ABI review. All 21 complete USA
modules remain exact; no PAL placement is counted, and the distinct-function
denominator remains unqualified.

A further **695 USA placements from 619 authored pure C sources** (170,968
bytes by placement and 155,528 distinct-source bytes) in 70 forms of 28–900
bytes are accepted. The prototype review now compares declarations the way
the EE calling convention and the RAC1 and RAC2 decompilations do: 32-bit
integers and pointers share one register class, and a declaration agrees
when each register bank keeps its argument order, count and widths and the
return contract is the same. Under that rule 585 held byte-exact placements
in 62 forms no longer disagree with any accepted definition or caller and
are accepted after a new exact link at each placement; 23 further
placements in two forms were held earlier and no longer conflict at all.
Following the same projects, a nonempty `do { ... } while (0)` group of real
operations is allowed, so the two bodies refused for it earlier
(`LEVEL_01:0x1413E8` and `LEVEL_01:0x019098`) are accepted at 23 placements.
Twenty-two placements in two forms are exact only with the per-source
`-fno-gcse` option, which keeps a stack-vector address and per-arm loop
registers that global common-subexpression elimination would otherwise
share, and the other 42 are new matches of 301–400 bytes. Seventy-six
placements reuse an identical source after an independent exact link at
each site. Five hundred and fifteen placements use the pinned chain, 135
`gnu-ee-trial`, 44 the qualified `gnu-ee-trial-divpad` profile and one
`gnu-ee-trial-divpad-blockmove`; two bodies of 556 and 604 bytes are exact
at 22 placements only with the qualified per-source `r5900-mfc1` assembler
route. A further 55 placements in four forms link byte-exact but stay held
for ABI review. All 21 complete USA modules remain exact; no PAL placement
is counted, and the distinct-function denominator remains unqualified.

Correcting wrong prototypes in accepted code releases **1,325 USA placements
from 1,261 authored pure C sources** (406,180 bytes by placement and 390,744
distinct-source bytes) in 140 forms of 64–1,268 bytes. These placements were
byte-exact but held because an accepted function had been given a prototype
that its retail callers contradict: a `void` definition whose callers use the
returned register, a definition with fewer arguments than the callers pass,
or a different argument width or bank. The prototypes of 105 such functions
were corrected in 1,215 accepted sources, the definition and every accepted
declaration in every level, with each source linked again exactly at all of
its placements; unused incoming arguments were added only where the retail
callers set those registers. Sixty-four placements reuse an identical source
after an independent exact link at each site. Nine hundred and forty-nine
placements use the pinned chain, 268 `gnu-ee-trial`, 75 the qualified
`gnu-ee-trial-divpad` profile, 21 `sdk991111` and twelve
`gnu-ee-trial-divpad-blockmove`; bodies of 1,012, 664 and 304 bytes are exact
at 20 placements only with the qualified per-source `r5900-mfc1` assembler
route, a 432-byte body at 20 placements only with the `ps2eeas` route, and
four forms use the existing per-source `-mno-check-zero-division` flag at 37
placements. All 21 complete USA modules remain exact; no PAL placement is
counted, and the distinct-function denominator remains unqualified.

A second round of prototype corrections, and four large bodies matched for
the first time, add **1,086 USA placements from 1,033 authored pure C
sources** (303,420 bytes by placement and 270,872 distinct-source bytes) in
165 forms. The prototypes of 120 more accepted functions were corrected in
1,030 accepted sources, each linked again exactly at all of its placements,
and byte-exact held callers of 55 accepted functions now declare those
functions as they are defined; this releases 1,059 held placements of 48–876
bytes. Four bodies of 2,008–2,176 bytes are exact at 27 placements, with
address variants where the levels place their data differently. The
prototype review now reads an unnamed `long long` parameter as a 64-bit
argument and a multi-line `typedef struct` return as a structure; with it,
caller/callee disagreements inside the accepted tree fall from 2,159 to
1,796 and none is introduced. Eight hundred and twenty-five placements use
the pinned chain, 163 `gnu-ee-trial`, 77 the qualified `gnu-ee-trial-divpad`
profile and 21 `sdk991111`; a 412-byte body is exact at its two placements
only with the qualified per-source `r5900-mfc1` assembler route, 41
placements use the per-source `-mno-check-zero-division` flag and 15
`-fno-gcse`. All 21 complete USA modules remain exact; no PAL placement is
counted, and the distinct-function denominator remains unqualified.

A third round of prototype corrections and three more large bodies add
**127 USA placements from 127 authored pure C sources** (106,228 bytes) in 14
forms. The prototypes of 97 more accepted functions were corrected in 255
accepted sources, each linked again exactly at all of its placements, and the
byte-exact held callers of 78 more accepted functions now declare them as they
are defined; this releases 113 held placements of 56–600 bytes. Three record
and effect-definition initializers of 3,100–5,272 bytes are exact at 14
placements, with address variants where the levels place their tables
differently. Caller/callee disagreements inside the accepted tree fall from
1,796 to 1,691 and none is introduced. Ninety-four placements use the pinned
chain, 15 `gnu-ee-trial`, 14 the qualified `gnu-ee-trial-divpad-blockmove`
profile and four `gnu-ee-trial-divpad`. All 21 complete USA modules remain
exact; no PAL placement is counted, and the distinct-function denominator
remains unqualified.

A fourth round of prototype corrections and eleven more mid-size bodies add
**312 USA placements from 304 authored pure C sources** (166,972 bytes by
placement and 166,328 distinct-source bytes) in 22 forms. The prototypes of 38
more accepted functions were corrected in 419 accepted sources, each linked
again exactly at all of its placements; with the held-side declaration
corrections this releases 79 held placements of 44–640 bytes. Eleven bodies of
460–788 bytes are exact for the first time at 233 placements, with address
variants where the levels place their data differently. The 21 accepted
placement copies of the soft-float conversion at `FRONTEND:0x023200` now take
the `float` argument that their callers pass and that they hand on to the
widening helper, with unchanged bytes. The prototype review now reads `long`
and `unsigned long` as the 64-bit types they are under this compiler; with it,
caller/callee disagreements inside the accepted tree fall from 1,753 on
`master` to 1,747 and none is introduced. One hundred and seventy-nine
placements use the pinned chain, 60 `gnu-ee-trial`, 52 the qualified
`gnu-ee-trial-divpad` profile and 21 `sdk991111`; a 680-byte body is exact at
21 placements only with the qualified per-source `ps2eeas` assembler route.
All 21 complete USA modules remain exact; no PAL placement is counted, and the
distinct-function denominator remains unqualified.

Forty-two more mid-size bodies and a fifth round of held-caller corrections
add **690 USA placements from 594 authored pure C sources** (339,328 bytes by
placement and 292,112 distinct-source bytes) in 44 forms. Forty-two bodies of
404–660 bytes are exact for the first time at 668 placements, most of them
with address variants where the levels place their data differently; one
particle update keeps a nonempty `do { … } while (0)` group around its
release-and-return block at its 20 placements, as the source rules allow. The
byte-exact held callers of 61 more accepted functions now declare them as they
are defined, which releases 22 held placements of 92–412 bytes. Caller/callee disagreements inside the accepted tree stay at 1,747 and none is introduced.
Three hundred and twelve placements use the pinned chain, 219 `gnu-ee-trial`,
125 the qualified `gnu-ee-trial-divpad` profile, 21 `sdk991111` and 13 the
qualified `gnu-ee-trial-divpad-blockmove` profile; 33 sources take the
per-source `-fno-gcse` option and 22 the `-mno-check-zero-division` flag. All
21 complete USA modules remain exact; no PAL placement is counted, and the
distinct-function denominator remains unqualified.

A sixth round of prototype corrections and 24 more mid-size bodies add
**200 USA placements from 177 authored pure C sources** (117,396 bytes by
placement and 105,732 distinct-source bytes) in 31 forms. The 15 accepted
callers of the polygon slab clip at `LEVEL_01:0x00BAB0` now pass it the upper
bound that arrives, unused by them, as their own second float argument, and the
19 accepted copies of the wrapper at `LEVEL_01:0x0B7B58` forward the three
floats that their callers pass; both keep their bytes. With these corrections
and with held-side ones (callers that now declare `int` callees as `int`, and
one definition that now takes the unused argument its callers pass), 130 held
placements of 428–2,096 bytes are released, among them `LEVEL_01:0x0CAA30`
(2,096 bytes) from `nonmatching/levels/`. Twenty-four bodies of 404–708 bytes
are exact for the first time at 70 placements. Caller/callee disagreements inside the accepted tree stay at 1,747 and none is introduced. Seventy-seven
placements use the pinned chain, 82 `gnu-ee-trial`, 36 the qualified
`gnu-ee-trial-divpad` profile and five `gnu-ee-trial-divpad-blockmove`; a
456-byte body is exact at 15 placements only with the qualified per-source
`ps2eeas` assembler and a 420-byte body at three placements only with
`r5900-mfc1`, both recorded with their measured differences in
`config/levels/compiler_trial.json`. All 21 complete USA modules remain exact;
no PAL placement is counted, and the distinct-function denominator remains
unqualified.

A seventh round of prototype corrections and 19 more mid-size bodies add
**110 USA placements from 106 authored pure C sources** (54,976 bytes by
placement and 53,188 distinct-source bytes) in 23 forms. Thirty-eight accepted
functions in three families were defined without parameters although their
callers pass them arguments; they now take those arguments, unused, with
unchanged bytes. Fifty-six accepted callers that declared `void` for functions
that return `int` (15 of them with an empty parameter list) now declare them
as they are defined, also with unchanged bytes. With these corrections and with
held callers that now declare two more callees as `int`, 61 held placements of
420–656 bytes are released. Nineteen bodies of 408–712 bytes are exact for the
first time at 49 placements. Caller/callee disagreements inside the accepted tree fall from 1,747 on `master` to 1,719 and none is introduced. Eighty-two placements use the pinned
chain, 15 `gnu-ee-trial` and 13 the qualified `gnu-ee-trial-divpad` profile;
seven sources take the per-source `-fno-gcse` option. All 21 complete USA
modules remain exact; no PAL placement is counted, and the distinct-function
denominator remains unqualified.

Typed stub sources and 19 more mid-size bodies add **174 USA placements from
170 authored pure C sources** (83,440 bytes by placement and 80,624
distinct-source bytes) in 33 forms. The two shared stub sources, the empty
`void` function at `FRONTEND:0x001E08` and the return-0 function at
`FRONTEND:0x0025B0`, served 241 placements whose callers pass them one to
three arguments; those placements now use seven typed stub sources, one per
argument list, with unchanged bytes. With them, 135 held placements of
76–1,072 bytes are released. Nineteen bodies of 404–996 bytes are exact for the
first time at 39 placements. Caller/callee disagreements inside the accepted tree fall from 1,719 on `master` to 1,700 and none is introduced. One hundred and six placements use the
pinned chain, 43 `gnu-ee-trial` and 25 the qualified `gnu-ee-trial-divpad`
profile; four placements are exact only with the qualified `r5900-mfc1`
assembler and one only with `ps2eeas`, both recorded with their measured
differences in `config/levels/compiler_trial.json`, and 14 sources take the
per-source `-fno-gcse` option. All 21 complete USA modules remain exact; no PAL
placement is counted, and the distinct-function denominator remains
unqualified.

Copies of accepted shapes at candidate bodies that earlier lists left out add
**5,639 USA placements from 2,271 authored pure C sources** (301,504 bytes by
placement and 218,192 distinct-source bytes) in 264 forms. The earlier lists
offered only candidate bodies whose boundary a direct call confirms; these
placements are bodies reached only through pointers (callbacks and table
methods) or followed by nonzero bytes, with the size and relocation-masked shape
of an accepted placement. 3,368 reuse an accepted source unchanged, because
their bytes are identical, and 2,271 are address variants of one; each links
exactly at its placement. Caller/callee disagreements inside the accepted tree
stay at 1,700 and none is introduced. Counted by masked shape, accepted level
bodies rise from 694,544 bytes in 4,760 shape units to 700,772 bytes in 5,075.
Five thousand three hundred and ninety-eight placements use the pinned chain,
110 the qualified `gnu-ee-trial-divpad` profile, 93 `gnu-ee-trial` and 38
`gnu-ee-trial-divpad-blockmove`; fifteen copies are exact only with the qualified
`r5900-mfc1` assembler, like the accepted bodies they copy. All 21 complete USA
modules remain exact; no PAL placement is counted, and the distinct-function
denominator remains unqualified.

Pointer-only and nonzero-tail candidate bodies of up to 400 bytes, written as
new C this time, add **11,156 USA placements**: 1,611 placements of 582 authored
pure C sources and 9,530 address variants generated from them with each level's
callee and data names (619,680 bytes by placement, in 597 relocation-masked
forms). Nine retained drafts are exact under another qualified route, and six
`FRONTEND` bodies are exact after correcting a near copy of an accepted level
shape. Each placement links exactly. Five 8-byte forms (105 placements) start 4
bytes past an 8-byte boundary, which the 8-byte function alignment of the
qualified compilers cannot reach; they use the measured per-source
`-malign-functions=2` flag that earlier accepted sources already take. Forms
whose callers or callees disagree with an accepted prototype stay out (680
placements in 59 forms); the prototype review now reads every callee definition
whatever its name, including the boot twin names, and finds 1,917 disagreeing
caller/callee source pairs on `master` and the same 1,917 here, none
introduced. Counted by masked shape, accepted level bodies rise from 700,772 bytes
in 5,075 shape units to 792,316 bytes in 6,223. 10,623 placements use the pinned
chain, 403 the qualified `sdk991111` profile, 90 `gnu-ee-trial` and 40
`gnu-ee-trial-divpad`; four sources are exact only with the qualified `ps2eeas`
assembler and two only with `r5900-mfc1` (they differ by 1 to 42 words with the
default assembler) and are recorded in `config/levels/compiler_trial.json`. 112
of the new sources are boot twins and carry the boot symbol. All 21 complete USA
modules remain exact; no PAL placement is counted, and the distinct-function
denominator remains unqualified.

USA level bodies of at most 200 bytes, offered to new C across every candidate
kind on 14 November 2026, add **2,460 placements** (216,996 bytes by placement):
753 placements of 355 authored sources and 1,707 address variants generated from
them with each level's callee and data names. Each placement links exactly and all
21 complete USA modules remain exact. Counted by masked shape, accepted level
bodies rise from 795,872 bytes in 6,248 shape units to 831,516 bytes in 6,632.
2,366 placements use the pinned chain, 50 the qualified `sdk991111` profile, 32
`gnu-ee-trial` and 12 `gnu-ee-trial-divpad`; four authored sources (75
placements) are exact only with the qualified `ps2eeas` assembler (with the
default assembler none of the four is exact) and are recorded in
`config/levels/compiler_trial.json`. 213 sources are boot twins and carry the boot
symbol; 93 retained attempts whose placements are now accepted left
`nonmatching/levels/`. The prototype review finds 1,917 disagreeing caller/callee
source pairs on `master` and the same 1,917 here, none introduced. No PAL
placement is counted, and the distinct-function denominator remains unqualified.

The remaining results of the same 14 November 2026 attempts add **1,491 more
placements** (156,000 bytes by placement): 363 placements of 268 authored sources
and 1,128 address variants. Counted by masked shape, accepted level bodies rise to
862,044 bytes in 6,915 shape units. 1,428 placements use the pinned chain, 22
`gnu-ee-trial`, 21 `sdk991111` and 20 `gnu-ee-trial-divpad`; three authored
sources (23 placements) are exact only with the qualified `ps2eeas` assembler
(none of them with the default one) and are recorded in
`config/levels/compiler_trial.json`. 84 sources are boot twins and carry the boot
symbol; 55 retained attempts whose placements are now accepted left
`nonmatching/levels/`. 21 placements whose bytes compile exactly stay out because
they start 4 bytes past an 8-byte boundary, where the qualified compilers cannot
place a function. All 21 complete USA modules remain exact, and the prototype
review still finds the 1,917 pairs of `master`, none introduced.

Prototype reconciliation of byte-exact level forms that were held for caller/callee
disagreements, on 21 November 2026, adds **638 placements** (71,128 bytes by
placement) from 610 sources, in 32 of the 223 held forms. The fixes are: held
declarations take the accepted definition's return class; two parameterless
accepted stubs become typed stub sources with their callers' argument classes
(their 99 placements stay exact); where only return types disagreed, the held
definition takes the accepted callers' return type when that stays exact, and
otherwise 295 accepted callers that declared a `void` callee now declare the value
it returns, each edited caller still exact at all of its placements. No reviewed
family control source was edited. Counted by masked shape, accepted level bodies rise from 862,044 bytes in
6,915 shape units to 867,832 bytes in 6,964. 380 placements use the pinned chain,
232 `sdk991111`, 22 the pinned chain with `-mno-check-zero-division`, and four
other qualified profiles. All 21 complete USA modules remain exact, and the
prototype review finds 1,916 disagreeing pairs against 1,917 on `master`, none
introduced. 191 held forms remain, mostly for argument-count disagreements.

USA level bodies of 201 to 400 bytes, offered to new C across every candidate kind
on 21 November 2026, add **1,633 placements** (475,736 bytes by placement) from
1,453 sources: the exact authored bodies and the address variants generated from
them with each level's callee and data names. Counted by masked shape, accepted
level bodies rise from 867,832 bytes in 6,964 shape units to 946,520 bytes in
7,231. 1,203 placements use the pinned chain, 265 `gnu-ee-trial`, 126
`gnu-ee-trial-divpad` and 2 `gnu-ee-trial-divpad-blockmove`; 68 need `-fno-gcse`
and 49 `-mno-check-zero-division`. 20 placements are exact only with the qualified
`ps2eeas` assembler and 17 only with `r5900-mfc1`; both are recorded in
`config/levels/compiler_trial.json`. 24 sources are boot twins and carry the boot
symbol. 588 placements in 73 forms stay held for prototype disagreements. All 21
complete USA modules remain exact, and the prototype review finds the same 1,916
disagreeing pairs as before, none introduced.

Ports of byte-identical C, on 22 November 2026, add **19 placements** (5,204
bytes): level bodies whose relocation-masked bytes equal a function already
matched in C by a sister OpenRAC decompilation (mostly OpenRAC/rac2-decomp's GCC
runtime: exception handling, frame tables and soft-float in `FRONTEND`) or by this
project's own boot sources. Each source cites the file it was ported from in its
first line; upstream notices are listed in `THIRD_PARTY_NOTICES.md`. Three of them
use `-fexceptions`, the option OpenRAC/rac2-decomp compiles the same functions
with. Counted by masked shape, accepted level bodies rise from 946,520 bytes in
7,231 shape units to 951,724 bytes in 7,250. Fifteen ported placements stay held
for prototype disagreements and six whose extent is not an inventory interval
(or only matches with a hand-set extent) are retained under `nonmatching/levels/`.

USA level bodies of 401 to 800 bytes, offered to new C across every candidate kind
on 22 November 2026, together with byte-exact forms held earlier for callee
prototype disagreements and four near misses that are exact under another
qualified route, add **408 placements** (178,192 bytes by placement) from 384
sources. Counted by masked shape, accepted level bodies rise from 951,724 bytes in
7,250 shape units to 1,002,236 bytes in 7,356. 251 placements use the pinned chain,
105 `gnu-ee-trial`, 47 `gnu-ee-trial-divpad` and 5
`gnu-ee-trial-divpad-blockmove`; 23 need `-fno-gcse` and one
`-mno-check-zero-division`. 49 placements are exact only with the qualified
`ps2eeas` assembler, whose object hashes were recorded from a minimal environment,
and one only with `r5900-mfc1`. 33 accepted sources change only a callee
declaration or return type and stay exact at all of their placements; no reviewed
family control source was edited. 150 placements in 34 forms stay held for
prototype disagreements. All 21 complete USA modules remain exact, and the
prototype review finds the same 1,916 disagreeing pairs as before, none introduced.

USA level bodies of 801 to 1,500 bytes, offered to new C across every candidate kind
on 22 November 2026, together with second attempts on near misses of up to 800
bytes, add **633 placements** (391,292 bytes by placement) from 556 sources.
Counted by masked shape, accepted level bodies rise from 1,002,236 bytes in 7,356
shape units to 1,038,488 bytes in 7,426. 336 placements use the pinned chain, 153
`gnu-ee-trial-divpad`, 120 `gnu-ee-trial`, 21 `sdk991111` and 3
`gnu-ee-trial-divpad-blockmove`; 54 need `-mno-check-zero-division` and 24
`-fno-gcse`. 13 placements are exact only with `ps2eeas` and 12 only with
`r5900-mfc1`. 20 sources are boot twins and carry the boot symbol. 145 accepted
sources change only a callee declaration or return type and stay exact at all of
their placements; no reviewed family control source was edited. 116 placements in
11 forms stay held for prototype disagreements. All 21 complete USA modules remain
exact, and the prototype review finds 1,906 disagreeing pairs against 1,916
before, none introduced.

A further pass on near misses of up to 1,500 bytes, on 22 November 2026, adds
**438 placements** (174,948 bytes by placement) from 438 sources: earlier retries
that had stayed nonmatching, and 401-800 byte misses within 30 aligned words.
Counted by masked shape, accepted level bodies rise from 1,038,488 bytes in 7,426
shape units to 1,066,172 bytes in 7,495. 240 placements use the pinned chain, 155
`gnu-ee-trial`, 22 `gnu-ee-trial-divpad` and 21 `gnu-ee-trial-divpad-blockmove`;
12 need `-fno-gcse`. 28 accepted sources change only a callee declaration or return
type and stay exact at all of their placements. 45 placements in 4 forms stay held
for prototype disagreements. All 21 complete USA modules remain exact, and the
prototype review finds 1,904 disagreeing pairs against 1,906 before, none
introduced.
All 21 complete USA modules remain exact; the prototype review is unchanged.

Byte-exact forms held earlier for callee prototype disagreements, revisited on
25 November 2026, add **1,138 placements** (204,384 bytes by placement) from
1,135 sources. Counted by masked shape, accepted level bodies rise from 1,066,172
bytes in 7,495 shape units to 1,089,816 bytes in 7,590. 982 placements use the
pinned chain, 108 `gnu-ee-trial`, 42 `sdk991111` and 6 `gnu-ee-trial-divpad`; 64
need `-fno-gcse`. 15 placements are exact only with `ps2eeas`, whose object hashes
were recorded from a minimal environment, and 21 only with `r5900-mfc1`. 428
accepted sources change a callee declaration, return type or parameter list so
that each caller agrees with its callee's definition, and stay exact at all of
their placements; no reviewed family control source was edited. 771 placements in
18 forms stay held for prototype disagreements. All 21 complete USA modules remain
exact, and the prototype review finds 1,846 disagreeing pairs against 1,904 before,
none introduced.

The rest of those held forms, on the same day, add **1,073 placements** (214,972
bytes by placement) from 1,071 sources. Counted by masked shape, accepted level
bodies rise from 1,089,816 bytes in 7,590 shape units to 1,117,864 bytes in 7,701.
887 placements use the pinned chain, 105 `gnu-ee-trial`, 79 `gnu-ee-trial-divpad`
and 2 `gnu-ee-trial-divpad-blockmove`; 24 need `-fno-gcse`. 21 placements are exact
only with `ps2eeas` and 2 only with `r5900-mfc1`. 21 sources are boot twins and
carry the boot symbol. 616 accepted sources change a callee declaration, return
type or parameter list and stay exact at all of their placements; fifteen of them
only declare the parameter they already passed through a cast. No reviewed family
control source was edited. 304 placements in 20 forms stay held for prototype
disagreements. All 21 complete USA modules remain exact, and the prototype review
finds 1,779 disagreeing pairs against 1,846 before, none introduced.

The byte-exact forms still held after those two passes, aligned with the accepted
prototypes on the same day, add **1,002 placements** (124,064 bytes by placement)
from 1,002 sources, most of them one-call forwarding functions. Counted by masked
shape, accepted level bodies rise from 1,117,864 bytes in 7,701 shape units to
1,125,904 bytes in 7,758. 982 placements use the pinned chain and 20
`gnu-ee-trial`. Each new source declares its callees as their accepted
definitions: a forwarding function that passes its own arguments on now also takes
and passes the extra arguments its callee reads, a call through a cast that already
had the definition's type is written as a plain call, and the remaining calls keep
their compiled type through a cast. 93 accepted sources change a callee declaration
the same way (62 only the declaration, 31 with a cast at the call) and stay exact
at all of their placements; no reviewed family control source was edited.
73 placements in 7 forms stay held, among them callers whose floating-point or
64-bit view of a callee disagrees with its definition. All 21 complete USA modules
remain exact, and the prototype review finds the same 1,779 disagreeing pairs as
before, none introduced.

USA level bodies of 401 to 800 bytes that the 22 November attempts had missed,
offered again to new C on 25 and 26 November 2026, add **146 placements** (85,768
bytes by placement) from 126 sources in 33 forms. Counted by masked shape, accepted
level bodies rise from 1,125,904 bytes in 7,758 shape units to 1,145,728 bytes in
7,791. 95 placements use `gnu-ee-trial-divpad`, 32 the pinned chain, 17
`gnu-ee-trial` and 2 `gnu-ee-trial-divpad-blockmove`; one needs `-fno-gcse`. 14
placements are exact only with `r5900-mfc1` and one only with `ps2eeas`, whose
object hashes were recorded from a minimal environment. No accepted source was
edited. 52 placements in 7 forms stay held for prototype disagreements. All 21
complete USA modules remain exact, and the prototype review finds the same 1,779
disagreeing pairs as before, none introduced.

Every open USA level body of at most 100 bytes, offered to new C on 26 November 2026,
adds **338 placements** (22,676 bytes by placement) from 209 sources. Counted by
masked shape, accepted level bodies rise from 1,145,728 bytes in 7,791 shape units to
1,147,820 bytes in 7,819. 298 placements use the pinned chain and 40 `sdk991111`; 41
are exact only with `ps2eeas`, whose object hashes were recorded from a minimal
environment. Per-source options were measured for 9 sources: `-malign-functions=2`
(62 placements), `-fno-delayed-branch` (16), `-fno-sched-interblock` (12),
`-fno-schedule-insns` (3) and `-fno-expensive-optimizations` (1). 20 accepted sources
change one declaration: `SND_FlushAndSync__FUi`, accepted in the boot the same day,
returns 1 when the sound command queue drains and 0 on timeout, so its callers declare
it `int`; they stay exact at all of their placements. 369 placements in 21 forms stay
held for prototype disagreements. All 21 complete USA modules remain exact, and the
prototype review finds the same 1,779 disagreeing pairs as before, none introduced.

The same day, a second attempt on the misses that are whole functions, and a prototype
alignment of the forms the previous paragraph left held, add **242 placements** (15,316
bytes by placement) from 137 sources. Counted by masked shape, accepted level bodies
rise from 1,147,820 bytes in 7,819 shape units to 1,149,704 bytes in 7,846. 241
placements use the pinned chain and one `sdk991111`. `-fexceptions` is measured for
20 placements: with it the pinned `cc1` skips the `-O2` block merge in `flow.c`
(`cygnus_merge_blocks`), which keeps the retail block order of a switch default or
an early return. The game's code is C++ (mangled boot symbols, the frontend's `__throw`),
and GCC 2.95 compiles C++ with exceptions on.
`-fno-sched-interblock` is measured for 12. Each new source declares its callees as
their accepted definitions (76 by a cast at the call that keeps the compiled type),
and 126 accepted callers change 131 declarations the same way (34 only the declaration,
97 with a cast at the call); all of them stay exact at all of their placements, and
no reviewed family control source was edited. 469 placements in 27 forms stay held,
most of them definitions that return a 64-bit value to callers that declare `int`.
All 21 complete USA modules remain exact, and the prototype review finds the same
1,779 disagreeing pairs as before, none introduced.

Most of those held definitions return a 64-bit value: a comparison result kept in a
`long long`, as the accepted `LEVEL_16_078A30` already does (80 accepted level functions
return `long long` on master). OpenRAC/rac1-decomp, rac2-decomp and rac3-decomp type such functions 64-bit and
have their callers declare the same type (rac3 has 221 functions returning `long`,
and 1,150 of their caller declarations say `long`). Done the same way here, 378
accepted callers change 393 declarations from `int` (or a pointer) to `long long`:
364 only the declaration, 29 with a cast at the call because the declaration alone
changed their code. All of them stay exact at all of their placements, and no
reviewed family control source was edited. That adds **146 placements** (9,332 bytes
by placement) from 111 sources; counted by masked shape, accepted level bodies rise
from 1,149,704 bytes in 7,846 shape units to 1,150,276 bytes in 7,855. 323 placements
in 18 forms stay held: their callers are reviewed family controls, or they disagree
on parameters as well. All 21 complete USA modules remain exact, and the prototype
review finds the same 1,779 disagreeing pairs as before, none introduced.

USA level bodies of 401 to 800 bytes that earlier attempts had missed, offered again
to new C on 26 November 2026, add **413 placements** (220,836 bytes by placement) from
389 sources. Counted by masked shape, accepted level bodies rise from 1,150,276 bytes
in 7,855 shape units to 1,182,656 bytes in 7,916. 188 placements use
`gnu-ee-trial-divpad`, 125 `gnu-ee-trial`, 80 the pinned chain and 20 `sdk991111`; 30
are exact only with `ps2eeas` and 12 only with `r5900-mfc1`. Per-source options were
measured for `-mno-check-zero-division` (34 placements), `-fno-gcse` (32),
`-malign-functions=2` (25), `-fexceptions` (20), `-fno-force-mem` (2) and
`-malign-loops=2` (2). 74 new sources were aligned with the accepted definitions of
their callees (37 only the declaration, 52 with a cast at the call that keeps the
compiled type, one cast dropped), and one accepted caller changes a declaration the
same way and stays exact at all of its placements; no reviewed family control source was edited. 21 placements in 5 forms
stay held for floating-point or structure parameter disagreements. All 21 complete USA
modules remain exact, and the prototype review finds the same 1,779 disagreeing pairs
as before, none introduced.

USA level source and call-contract corrections completed on 27 November 2026 add
**1,796 placements** (340,996 bytes by placement) from
1,574 new C sources, on bodies of 104–284 bytes. The pinned native Linux
gate recompiles all accepted sources, verifies named imports at every placement,
and reproduces all 21 complete USA modules and both measured relocated images.
The final module check resumed after a WSL/Windows linker transport timeout, using
only the same build's freshly compiled objects after source, object, profile and
flag checks. Every placement was relinked and every complete module was compared.
Changed accepted callers reproduce their complete retail bodies. The independent
prototype audit introduces no new disagreement. All compiler and assembler binary
pins are unchanged.

A further prototype reconciliation releases 86 of these placements; 133 candidate
placements were initially held for return-bank, argument-width or arity conflicts
and are resolved by the reconciliation below.
107 useful unaccepted C attempts were retained with independently measured differences
and reopening conditions. Uncertain body extents, artificial unused frame arrays
and unresolved section padding receive no C credit; the details are recorded in
[the matching blockers](../contributing/matching-blockers.md).

The remaining signature corrections on 27 November 2026 add **133 placements**
(27,832 bytes by placement) from 112 new C sources. 217 existing accepted sources
change a declaration, return type or explicit argument forwarding; all remain
exact at every placement. The runtime double typedefs, float packer, loader word
arguments, node contexts, vector outputs and live float inputs are reconciled
together with their callers. Reviewed source-role controls keep one normalized C
form throughout each family and are requalified from the pinned disc. The pinned
native Linux gate recompiles all accepted sources, checks named imports at every
placement, and reproduces all 21 complete USA modules and both measured relocated
images. Nineteen retained representatives now accepted are removed from `nonmatching`.
None of these 133 placements remains held. Compiler and assembler binary
pins are unchanged.
