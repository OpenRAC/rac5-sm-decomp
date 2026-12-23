# Compiler evidence and a limited boot-only profile

The boot executable is an ELF32 MIPS R5900 image with one loadable segment,
`.text` at `0x01E62500`, entry `0x01E62508` and `$gp = 0x01F300F0` in its
`.reginfo` section. It contains `.sndata` and `.gcc_except_table` sections.
The SNR2 level modules expose the mangled symbol
`lib_main__FiPPc`; several imports have C++-style mangled names. Together with
the SNR2 packaging, this is evidence of C++ and SN ProDG tooling in the
programs. It does **not** identify the exact compiler executable, version,
flags or assembler for each source unit.
The boot also retains 1,803 names in its embedded SNR2 table
([`boot-symbols.md`](../build/boot-symbols.md)); names and address ranges are useful
for selecting witnesses but do not prove a compiler profile.

The current catalogue records **475,304 boot `.text` bytes in 1,687 C bodies**
across several code areas, built by the locally reconstructed GNU EE chain and,
for 867 of them, by another pinned per-source compiler profile
([witness evidence](compiler-witnesses.md)).
All of them link together into the complete boot text while preserving the
retail raw `PT_LOAD` bytes and program header
([combined witness](../gates/boot-c-witness.md#combined-provisional-c-witness)); the
generated `config/boot/witness_boundaries.tsv` catalogue lists each linked body
with its compiled extent, its following zero alignment and the kind of control
transfer it ends in. 1,687 reviewed placements (475,304 bytes,
starting with
`MEMCARD_Busy__Fv`) are in `src/boot/`; the other bodies remain in
`nonmatching/` pending their own acceptance reviews.
The [boot gate](../gates/boot-trial-gate.md) pins the isolated compiler identities,
rebuilds all 1,687 objects from authored C and checks that full link in one run;
its machine-readable report accepts 1,687 boot-only placements (475,304 bytes) after
passing, each from its own owned compiled range.
The original trial compiler missed the `FOG_PreUpdate__Fv` loop by one extra
`nop`. An [isolated RAC5 short-loop threshold trial](compiler-loop-trial.md)
now reproduces that function while leaving all earlier object hashes unchanged.
An independent string-length loop matches at two boot addresses, and a
third short loop with an unfilled branch delay now matches in
`GLOBALWAD_ReleaseTransitionBank__Fv` under the same threshold
([loop evidence](compiler-loop-trial.md)). Further loop lengths and source
families still need controls before qualifying a general compiler profile.

In particular, RAC2's reconstructed GNU EE-GCC game profile and its Sony SDK
profile have **not** been qualified for Size Matters. The repository now has
a [boot-only compiler profile](../../config/boot/compiler_trial.json) accepted
for its 1,687 reviewed placements and one
[RAC5-only patch](../../tools/compiler/patches/0001-rac5-short-loop-six.patch).
Its per-source compiler and options live in
[`config/cflags.txt`](../../config/cflags.txt); it is not a game-wide C/C++
qualification and publishes no game-wide percentage.

## Three compilers in the boot

The boot is not one build. Classifying the prologue of every named `.text`
symbol separates three register-save conventions, and each one has been tied to
a compiler by byte-exact C bodies at their own retail addresses:

| Convention | Prologue signature | Compiler measured |
|---|---|---|
| 8-byte saves, ascending | `sd` at `0x0`, `0x8`, `0x10`… | the pinned chain: GNU EE-GCC 2.9-ee-991111b plus RAC2's stack |
| 16-byte `sd`, `$ra` at the top | `sd $s0,0x0` … `sd $ra,0x10/0x20` | unmodified Sony 2.9-ee-991111 (the SDK compiler) |
| 16-byte `sq`, `$ra` at `0x0` | `sd $ra,0x0` then `sq $s0,0x10`… | SN ProDG 3.01 `ee-gcc2953`, GCC 2.95.3 |

Classifying the 1,316 named `.text` symbols by the save instruction gives 436
that save nothing, 274 whose one save does not discriminate, **292 that save in
8-byte slots, 196 whose save is a 16-byte `sd` and 111 whose save is an `sq`**,
plus 7 that use `sw`. Reading the whole frame rather than the one instruction
gives the two families the routes act on: **107 bodies in the P layout (16-byte
`sq` saves with `$ra` at `0x0`) and 195 in the Q layout (16-byte `sd` saves with
`$ra` on top)**, the remainder having neither. The layouts also occupy different
address ranges: Q covers libgcc/libstdc++/exception handling, libcd,
fileio/intr/DMA/sceSif and the timers, P covers ps2fio, ps2dlib, cdvdfs and
newlib libc.

Two mechanical details matter, because they are not the same cause:

- The **stride** comes from `compute_frame_size`, which adds
  `GET_MODE_SIZE (mips_reg_mode[0])` per saved register. The pinned chain
  neutralises the R5900 rule (`if (0 && TARGET_MIPS5900) mips_reg_mode[0] =
  TImode;`), so it allocates 8-byte slots. Re-enabling the anchor widens the
  stride but does **not** reproduce P: `save_restore_insns` then emits the store
  with `mips_reg_mode[regno]`, and the pinned chain also keeps RAC2's ascending
  emission order while the retail P bodies **descend**. The anchor alone scores
  98/108 on `sceCdSyncS`; the retail layouts need a different compiler, not a
  flag.
- The detector for the 16-byte families is "two or more `$sp` saves at offsets
  that are multiples of `0x10`". Looking only for `sq`/`lq` misses about half of
  them, because Q saves with `sd` at the same widened stride.

The layouts coexist in one binary, so no global switch can serve both: a single
compiler choice would break the bodies that already match. The selector belongs
per file.

## A second pinned compiler (route P)

`config/cflags.txt` now names a compiler per line. A bare token in front of the
flags selects one of the compilers the boot profile pins besides its own chain;
without a token the line still extends the pinned chain's global `-quiet -O2
-G0`, exactly as before, so no pre-existing object moved. With a token the flags
are that compiler's complete flag set for that file.

Its first selector is `prodg2953`: SN Systems' *ProDG for PlayStation 2*
3.01 `ee-gcc2953.exe`, which reports GCC 2.95.3. It is an external binary that
the profile pins by SHA-256 together with the `cpp.exe` and `cc1.exe` it
consults (`config/boot/compiler_trial.json`, `extra_compilers`); it is never
rebuilt here and never committed. The gate runs it through WSL's Windows
interop from an ignored staging directory, then assembles its output with the
same pinned GNU `as` as every other object, so the campaign still has one
assembler and one object format.

Five P bodies are routed and each fills its owned interval exactly:

| Source | Placement | Body | Pinned chain (negative control) |
|---|---|---|---|
| `ps2fioClose.c` | `0x01EBBCB0` | 124/124 | 114/124 |
| `ps2fioDopen.c` | `0x01EBBD30` | 160/160 | 140/160 |
| `ps2fioGetStat.c` | `0x01EBBEB0` | 92/92 | 78/92 |
| `ps2fioFormatDevice.c` | `0x01EBC180` | 76/76 | 66/76 |
| `cdvdfsFreeFS.c` | `0x01EC2218` | 76/76 | 68/76 |

Controls for this route:

1. **Non-regression.** Recompiling the campaign with the route enabled leaves
   all **406** pre-existing objects byte-identical to their pins; only the five
   new objects are added (411 total). Neither the profile's global flags nor any
   existing `config/cflags.txt` line changed.
2. **Negative control.** The same five sources without their selector score
   66-140 of their bytes and `tools/compile_boot_trial.py` refuses the resulting
   object against its pin — measured, not assumed.
3. **The 8-byte family stays where it is.** `MC_SetError__Fi` (92 bytes) and
   `MCPTRANS_FALL_Shutdown__Fv` (72 bytes) are byte-exact under the pinned chain
   and **not** under `ee-gcc2953` (80/92 and 62/72). Routing a body to the wrong
   compiler is therefore visible, and the selector is not a free upgrade.
4. **Requalification.** The complete gate still passes at the final commit:
   498,900/498,900 boot `.text` bytes, 809,872/809,872 raw `PT_LOAD` bytes,
   856,120/856,120 ELF bytes, and
   `tools/boot_promotion_audit.py --write --check --require-gate` is
   `current_exact`. The 31 accepted placements and 1,064 counted bytes are
   unchanged; the five new owners are provisional witnesses pending their own
   semantic review.

The related body `sceCdSyncS` is **not** route P: it is byte-exact under the
unmodified Sony 2.9-ee SDK compiler (108/108) and reaches 100/108 under
`ee-gcc2953`. That is the Q family, pinned separately below.

The same compiler also builds level sources. See
[the level measurements](#the-prodg-compiler-on-level-sources-22-december-2026).

## The Sony SDK compiler (route Q)

The Q layout — 16-byte save slots with `$ra` on top — is the second 16-byte
family, and its compiler is the one the SDK shipped: Sony's EE-GCC
`2.9-ee-991111-01`. `config/cflags.txt` selects it per line with the
`sdk991111` token, and `config/boot/compiler_trial.json` pins it in
`extra_compilers` beside `prodg2953`.

This pin differs from route P in one mechanical way that the profile states
explicitly, because it decides where the source can live: `"host": "linux"`.
The driver is an ELF executable, and its 2.9 front end cannot stat a DrvFs path
at all — run from a Windows-visible directory it fails with `cpp: x.c: Value
too large for defined data type` — so the routed sources are staged under
`--output-dir`, which the [gate contract](../gates/boot-trial-gate.md) already requires
to be a native Linux directory. `prodg2953` states `"host": "windows"` and
keeps its Windows-visible staging directory. Everything else is shared: the
same `driver -B<dir>/ -E` and `driver -S <flags>` shape, the same
`config/cflags.txt` selector, the same `c_source_policy.py` check on the
preprocessed input, and the same pinned GNU `as` for the emitted assembly, so
the campaign still has one assembler and one object format. A pin that names
neither host, or a host the tool does not implement, is rejected instead of
guessed.

The binary is never committed. It is RAC2's
`tools/compiler/sdk/build.py` output: the public snapshot
`github.com/SSXModding/ps2-ee-toolchain` at `b595ded`, built for a 32-bit
Linux host, with a `bison-grammar` patch that only lets the old grammar parse
under a modern bison and changes no generated code. The driver reports
`2.9-ee-991111`, and the profile pins `xgcc`, `cpp` and `cc1` by SHA-256.
`tools/compiler/build_gnu_ee.sh sdk991111` rebuilds it the same way
([getting the tools](../contributing/toolchain.md)).

Five Q bodies are routed and each fills its owned interval exactly:

| Source | Placement | Body | Pinned chain (negative control) |
|---|---|---|---|
| `sceCdSyncS.c` | `0x01EC2B18` | 108/108 | 96/108 |
| `read.c` | `0x01ED12A8` | 116/116 | 94/116 |
| `write.c` | `0x01ED1228` | 124/124 | 102/124 |
| `sceSifSetDma.c` | `0x01ED3580` | 136/136 | 118/136 |
| `dpadd.c` | `0x01E96400` | 88/88 | 73/88 |

They fall in the ranges the layout table predicts rather than in one library:
libcd (`sceCdSyncS`), the SN libc tty layer (`read`, `write`), libsif
(`sceSifSetDma`) and libgcc's soft-float entry `dpadd` — the last one is the
body earlier batches had parked as unreachable from C because the pinned chain
allocates 8-byte slots.

**A second batch adds 17 more** (3,088 bytes), measured by sweeping every
authored body through the pinned Sony compiler and the pinned GNU `as` rather
than by assuming which families the layout predicts: libgcc's soft-float
conversions and comparisons (`dpdiv`, `dpmul`, `dpcmp`, `dpsub`, `fptodp`,
`fptoui`, `litodp`, `dptoli`, `dptoul`, `dptofp`), its 64-bit helpers
(`__floatdidf`, `__fixunsdfdi`), the runtime entry points `__main` and `exit`,
`ps2fioLseekPartition`, `sceSifSendCmd` and `sceDmaPutEnv`. Each is byte-exact
under `sdk991111 -O2 -G0`, and each scores a fraction of itself under the
pinned chain. Two more measured exact, `isceSifSendCmd` and
`sceSifRemoveCmdHandler`, are **not** integrated: a following function entry
sits inside their interval's alignment padding, and the campaign only claims
bytes a compiled body owns.

**A third batch adds the 15 C++ RTTI accessors** (1,184 bytes). They looked
unintegrable at first: `ld.exe` reports their missing externals as
`bad_exception type_info node` and `type_info type_info function`, names that
appear in no symbol table. Those names are **only a diagnostic** — the SN linker
embeds a GCC 2.9 C++ demangler and prints `__ti13bad_exception` demangled. The
objects reference ordinary `__ti*`/`__tf*`/`STR_name` names, and the fix is the
one the model already gives: define those data symbols absolutely. Two rules
follow from it. Never define absolutely a name a compiled body owns: the symbol
becomes `OBJECT ABS`, the catalogue no longer sees a linked function at that
span, and the body silently leaves the count. And `ld.exe` **exits zero without
writing an ELF** when references are unresolved, so a caller must check the
output file rather than the return code. `__tf9type_info` also needed one C
correction: a `(const char *)` literal for its name argument produced `ori`
where retail has `addiu`, and declaring that name as `extern const char
STR_name[]` — a real object — fixes it.

Controls for this route:

1. **Non-regression.** The complete gate was run twice from unambiguous trees:
   once on the branch's base commit (`research/boot-promotion-30-20261016`, the
   campaign before route Q) and once with the route enabled. All **411**
   pre-existing objects come back byte-identical; exactly five objects are
   added (416 total). Neither the profile's global flags nor any pre-existing
   `config/cflags.txt` line changed.
2. **Negative control.** The same five sources without their selector score
   73-118 of their bytes under the pinned chain (table above), and
   `tools/compile_boot_trial.py` refuses the resulting object against its pin —
   measured by removing the five lines, not assumed.
3. **The 8-byte family stays where it is.** `MC_SetError__Fi` (92 bytes) and
   `MCPTRANS_FALL_Shutdown__Fv` (72 bytes) are byte-exact under the pinned chain
   and **not** under the Sony compiler (72/92 and 59/72). The two 8-byte bodies
   that pass under both (`MCPI_PowerLock__Fv`, `MEMCARD_Test__Fi`) are 8-byte
   leaves that save no register, so they do not discriminate and prove nothing
   either way.
4. **Requalification.** The complete gate passes at the final commit:
   498,900/498,900 boot `.text` bytes, 809,872/809,872 raw `PT_LOAD` bytes,
   856,120/856,120 ELF bytes, and
   `tools/boot_promotion_audit.py --write --check --require-gate` is
   `current_exact` (361 bodies / 416 owners). The 31 accepted placements and
   1,064 counted bytes are unchanged; the five new owners are provisional
   witnesses pending their own semantic review.

Two campaign entries had to give way to the routed objects rather than
duplicate them: the `sceSifSetDma` constant in the linker-symbol table, and
`sceSifCheckStatRpc` — which already had its own C body — would have shadowed
the definitions this route introduces, and neither may stay.

## What route Q does not establish

- **Scope, not identity.** The five bodies prove that *these* sources reproduce
  under the Sony SDK compiler. They do not prove that all 195 prologue-Q
  symbols came from it, nor which flags, headers or library versions the
  original build used.
- **How much of Q is reachable is only sampled.** Of the 195 prologue-Q
  symbols, 46 already had an authored body in private working sources; compiling those
  46 under this pin with `-O2 -G0` makes **25 byte-exact** and leaves 21 short
  (41/88 for `__do_global_dtors`, 26/120 for `__floatdidf`, 123/148 for
  `__cp_push_exception`). None of the 46 is exact under the pinned chain, so
  the family split holds, but the other 149 symbols are simply unwritten: the
  reachable share is unknown, and the family is not uniform. Written as GCC's
  own `libgcc2.c` text instead, `__do_global_dtors` and `__floatdidf` are
  exact under this pin (13 November 2026).
- **The anchor is not the same compiler.** Re-enabling the RAC2 16-byte-save
  anchor scores 98/108 on `sceCdSyncS` and reaches 16 of those 46 bodies, but
  never the routed five. A widened stride is not the SDK compiler, and the
  routed bodies are the reason to prefer the real one.
- **The 292 8-byte bodies are still the pinned chain's**, and route P's five
  owners are unaffected.
- **No game-wide figure follows.** These five bodies are provisional witnesses;
  acceptance remains a separate per-body review, and the boot-only scope
  ([boot-match-scope.md](../gates/boot-match-scope.md)) is unchanged.

## What route P does not establish

- **Scope, not identity.** The five bodies prove that *these* sources reproduce
  under SN ProDG 3.01. They do not prove that every one of the 107 prologue-P
  symbols came from that compiler, nor which flags, headers or library versions
  the original build used. The count of P bodies that are actually reachable is
  unknown: 107 is the number of symbols with that prologue, and reachability
  additionally depends on the source being recoverable.
- **Route Q is a separate pin, not a consequence.** The 195 prologue-Q symbols
  need the Sony SDK compiler, which is pinned [below](#the-sony-sdk-compiler-route-q)
  with its own five bodies; nothing measured for P carries over to Q. Both
  routes are provisional, and neither widens the other's scope.
- **The 292 8-byte bodies are still the pinned chain's**, and nothing here
  changes their standing.
- **No game-wide figure follows.** These five bodies are provisional witnesses;
  acceptance remains a separate per-body review, and the boot-only scope
  ([boot-match-scope.md](../gates/boot-match-scope.md)) is unchanged.

To expand this beyond the accepted boot placements, establish complete
assembly and loaded-program baselines for the applicable level modules, then
compare candidate C++/C toolchains and flags with independent functions and
controls across code families. A local slice alone does not qualify a match.
The [boot-only scope](../gates/boot-match-scope.md) records the accepted criterion,
exact packaged ELF and remaining source/runtime limitations.
For level modules, a separate
[narrow shared-function trial](../gates/level-c-witness.md) now verifies two functions
(8 and 72 bytes) at all twenty numbered placements, with a 24-byte level 01 and
12-byte frontend control. It does not qualify a general level compiler.

## The assembler is a per-source choice too (route R)

The boot is not one assembler build any more than it is one compiler build. Two
measured bodies show it, and the two fixes are mutually exclusive: the assembler
that repairs one is hundreds of objects worse than the pinned `as` on the other.

1. **64-bit `dli` expansion.** `__pack_d` (304 bytes, 0x01E95FF0) reaches
   **249/304** under the pinned `as`, and the cc1 output is byte-right either
   way. At byte 243 one `fraction |= QUIET_NAN` becomes a single
   `dli 0x800FFFFFFFFFFFFF`, which the pinned `as` expands with `ori` first
   (`ori; dsll; ori; dsll; ori; dsll; ori`, seven instructions) where retail
   starts with `lui` and uses six. Under the Sony EE SDK assembler the same
   source is **300/300** and fills its interval exactly.
2. **`li.d` of a `double`.** `sceKernelGetSystemTimeLow__Fv` (160 bytes,
   0x01E86280) reaches **155/156** under the pinned `as`: the two double
   constants of the C are `li.d` pseudo-ops, which the pinned `as` loads from
   the `.rdata` pool in two instructions where retail inlines four. Under SN
   Ps2EeAs 2.0 — the pinned SN ProDG 2.0 assembler the boot assembly base
   already uses — the same source is **160/160**.

[`config/cflags.txt`](../../config/cflags.txt) therefore carries `as=NAME` beside
the compiler selector, and the profile pins the two extras in
`extra_assemblers`. An entry may be nothing but an assembler selector:
`nonmatching/boot/__pack_d.c  as=ee-sdk` says the pinned chain keeps its global
flags and another `as` runs. Naming a compiler without a flag is still refused,
because an empty complete flag set is not a measurement.

**Why the selector is per source and not global.** A sweep of all 682 authored
boot bodies through five assemblers found exactly these two whose equality with
retail improves anywhere, and each needs the other binary. Comparing `.text`
sections object by object, the SDK assembler moves 19 of 679 away from the
pinned chain's bytes and Ps2EeAs 2.0 moves 313 of 675 — neither can replace the
pinned `as` for the campaign. The pinned chain itself is untouched: a source
with no entry is assembled exactly as before, all 416 pre-existing objects
compile to their pinned SHA-256, and at that bench the requalified gate linked
484 of them into the same complete 856,120-byte boot.

**A second bench on the same selector.** Three libm bodies (`__kernel_cosf`
344/344, `__kernel_sinf` 260/260, `scalbnf` 352/352) are exact only when the
Sony compiler's output is assembled by the **SDK** `as` run with `-G0`. Without
that flag the assembler lowers a `li.s` float to a GP-relative `lit4` entry and
the link stops on `R_MIPS_LITERAL lit4`; with it the pseudo-op is inlined as the
pinned `as` does. The flag belongs to the assembler pin
(`extra_assemblers.ee-sdk.flags["as"]`), because it says how that binary was
measured rather than what one file needs, so `config/cflags.txt` still carries
one selector per line and no per-file assembler flags. The same three objects
also emit an unreferenced `.rodata` — the fdlibm constants, which `-G0`
materialises inside the body instead — and the campaign's linker script now
discards the compiled objects' `.rodata` so the retail data keeps its
addresses. The pinned chain reproduces 281/344, 187/260 and 346/352 of those
three bodies, which is this bench's negative control.

**A fourth batch needs a patched compiler, and the patch is measured.** The
retail R5900 code pads every single-precision division with two nops and never
schedules one into a delay slot: over 208 COP1 sites (158 `div.s`, 50 `sqrt.s`)
136 carry exactly two nops, all 22 sites in the SDK libm window do, and **none**
is scheduled into a delay slot. The assembler is not the cause — the
`ee-as-sdk` family produces none of the 208 — so the padding comes from the
compiler. `tools/compiler/patches/0002-rac5-div-pad.patch` carries four
anchored edits to the Sony source (the `dslot` attribute makes DIV/SQRT/RSQRT
ineligible, and a `mips.c` hook inserts the two nops before `shorten_branches`),
and the profile pins that build as `sdk-divpad`: the same driver and
preprocessor as `sdk991111`, a different `cc1` (SHA-256 `b4694f02…`) and the
patch's own digest beside it, so a pin whose patch moved no longer describes the
binary it names. That `cc1` is the output of `build_gnu_ee.sh sdk-divpad`. The
first pin (`11b995bd…`) came from the same sources, configured without the
assembler probes: it wrote `.align` where every other SDK build writes `.p2align`,
and the assembler then put two more empty instructions into `__ieee754_powf`. The
eleven other sources of the profile keep their objects (23 December 2026). With that profile `__ieee754_expf` is **692 of its 696 bytes
exact** and `__ieee754_fmodf` **592/592**; without it the same sources score
560/676 and 175/576. Non-regression: the 406 units of that build compile
byte-identically with and without the patch (no unit contains a division), and
the complete gate is unchanged. The `sqrt.s` half of the rule is a family
extrapolation — no `sqrt.s` exists inside the SDK libm window — and three
near-misses stay out of reach: `logf` 801/804 (what remains is the `.rodata`
pool), `tanf` (missing frame) and `atan2f` (body eight bytes short).

**Controls.** Removing the two selectors makes `tools/cflags.py` refuse both
lines ("no cc1 flags"), and the per-body harness prints 249/304 and 155/156 for
the same sources under the pinned chain, which is what the trial compiler
refuses against their pinned object hashes. `__pack_d` needed one more change:
its name was also an absolute `LINKER_SYMBOLS` entry, added while `__make_dp`
called it, and an absolute definition leaves the linked image without a function
symbol at that address — the state the 55 uncatalogued spans are in. The line is
gone, since the compiled body now defines the symbol; the catalogue gained both
bodies (361 → 363 witness bodies) and the uncatalogued count stayed at 55.

## The backlog, and the end of the uncatalogued spans

Twenty bodies that earlier passes had verified were never integrated — the private
working sources carried them, the campaign did not. They are now: `MCP_Update`,
`MCP_UpdateCameraCB`, `APP_Init`, three `SYSTEM_*` matrix queries, three
`scee::Psp2Gu` setters, four `VEC_*` helpers, `__pack_f`, `__fpcmp_parts_d`,
`copysign`, `_lo0bits`, `dlib_displist_base_offset_mscal`, `fiprintf` and
`sprintf`. With them the catalogue grew from 400 to **475 bodies** and from
23,004 to **29,044 compiled bytes** — the difference is larger than the twenty
bodies because the same pass made 55 previously invisible spans visible.

That is the same cause the earlier profile recorded as open work: an absolute
`LINKER_SYMBOLS` entry for a name a compiled body already defines turns that
symbol into `OBJECT ABS`, and the catalogue no longer sees a linked function at
the span. The fifty-nine such entries are gone, the objects' own definitions
take over at the same addresses, **no span is uncatalogued**, and the complete
ELF is unchanged byte for byte.

The rule is now mechanical in the private integration tooling: a resolver reads the exported
objects' undefined symbols directly — never `ld.exe`'s demangled diagnostics,
which are what made the RTTI batch look impossible — refuses to define a name a
compiled body owns, and removes an absolute line a body has taken over.

## Changing a compiler profile

A compiler-source patch is not an instruction patch or an artificial C shape
(which would need a `FAKEMATCH` mark, [working rule 6](../../AGENTS.md#seven-working-rules)).
Before changing tools or flags, identify the first mismatch and explain why it
comes from code generation rather than the recovered ABI, types or source. Record
the public source, patch provenance and intended affected family in the PR.

Keep the previous qualified tool/profile and its known-good C/object controls
privately. Compare old and proposed outputs across the affected families, then
recompile every affected accepted body and rerun its complete-program gates at
all placements. Confirm that altered tools, flags, source pins and missing C
substitutions are rejected. Only then update the reviewed profile and generated
status. Do not pick a compiler or a one-function option merely because it raises
a similarity score, and never change emitted instructions to pass a gate.

An option measured for one source file belongs in
[`config/cflags.txt`](../../config/cflags.txt), not in the campaign profile: the
profile keeps its global flags, so the objects of every other file stay pinned
and need no requalification. The same file carries the per-line compiler
selector, for the same reason — a family that needs another compiler must not
force one on the files that already match. `tools/cflags.py` owns the file and
rejects an entry that is duplicated, names a missing or non-campaign path,
names a selector the profile does not pin, or carries neither a flag nor an
assembler selector; `compile_boot_trial.py` and `level_c_gate.py` apply the
entries they compile, and the complete-gate receipt is bound to the file's
bytes. A preview compiler is added by pinning its binaries in the profile's
`extra_compilers`, with the host its driver runs on — never by rebuilding or
patching an existing one, and never by widening the pinned chain's global flags
to cover a family. An assembler is a pin of the same kind, in
`extra_assemblers`, selected per source by `as=NAME`; the pin names one binary
and its SHA-256, and the gate takes its directory with `--as-bin`.

Qualification is scoped evidence, not a claim that this is the original compiler
or that all future functions are supported. A failed control invalidates the
proposed expansion; retain the previous accepted profile until repaired.

## Measured limits of the pinned trial profile (2026-10-16)

A second authoring pass over boot bodies of **65-160 bytes** (282 targets, after
setting aside 22 handwritten-assembly ranges that no C source can supply) added
110 more byte-exact intermediate bodies, and measured the following limits. Each
one is a first-mismatch classification with a source-level cause, so a future
profile change can be justified and controlled under the rules above. None of
them is a claim that the pinned profile is wrong for the bodies it already
reproduces.

1. **R5900 register-save stride.** The pinned `cc1` carries the RAC2
   neutralisation `if (0 && TARGET_MIPS5900) mips_reg_mode[0] = TImode;`
   (`config/mips/mips.c`). `GET_MODE_SIZE(mips_reg_mode[0])` is the save-slot
   stride used by `compute_frame_size` and `save_restore_insns`, so the pinned
   chain allocates 8-byte callee-saved slots where retail uses 16-byte ones
   (`sq $s0,0x10($sp)` or `sd $s1,0x10($sp)` beside `sd $ra,0x0($sp)`). The
   detector is "two or more `$sp` saves at offsets that are multiples of 0x10";
   looking only for `sq`/`lq` misses about half of them. **155 of the 304
   candidates in the 65-160 byte range** are affected. Both conventions coexist
   in the retail binary: `0x01E94128-0x01E95CB0` (dlib, sound) uses 8-byte
   slots and matches the pinned chain, while `0x01ECF000-0x01EDA400` (Sony
   prebuilt, libgcc, C++ runtime) and the EH tables use 16-byte slots. A body
   like `sceCdSyncS` reproduces **96 of 108 bytes with an instruction-identical
   body**, differing only in the prologue and epilogue. Any change here needs a
   per-file opt-in, because a global switch would break the bodies that already
   match with 8-byte slots.
2. **Zero-division guard — measured lever, option retained per source.** The
   pinned chain always emits `beql $rt,$zero ; break 0,7` before `div`
   (`mips.md`, `divmodsi4`, under `!TARGET_NO_CHECK_ZERO_DIV`); a sweep of the
   retail `.text` finds **104 of its 111** `div`/`divu` sites unguarded, so the
   retail build used `-mno-check-zero-division`. The option is carried by one
   `config/cflags.txt` entry for
   `nonmatching/boot/dlib_displist_direct_end__FP13DLIB_DISPLIST.c`, the first
   dividing retail body recovered under it. Controls: compiling every campaign
   object with and without the flag gives identical SHA-256 (no pre-existing
   object contains a division, so no pinned object moves), and that body is
   128 bytes and byte-exact only **with** the flag — without it the chain emits
   the 2-instruction guard, the object is 136 bytes, and the trial compiler
   refuses it against its pinned object hash. The requalified gate links every
   campaign object and body into the same complete 856,120-byte boot.
3. **Sibling calls.** Retail emits a direct `j` for some tail calls; the pinned
   chain never does (the reconstructed sources comment the option out as
   "retail behaviour" for RAC2). A measured set of bodies ends in an
   unguarded `j`.

Non-profile limits, recorded for triage rather than for a profile change: bodies
whose jump table lives in `.rodata` cannot be checked by the per-body harness
(which places `.text` only); `va_start` from a wrapper needs the two lines of
`gcc/ginclude/stdarg.h` copied in, and the pinned `cpp` has no include path; the
retail lays forwarded stack arguments at 8-byte intervals where the pinned chain
uses 4; and one unlabelled fragment of neighbouring code may follow a compiled
body inside its next-label interval, which the catalogue records as an
uncatalogued span rather than as part of the body.

A span whose compiled object exposes no function symbol in the linked image is
reported by the catalogue tool and left uncatalogued rather than counted. No span
is in that state today, and the complete-program gate still
checks their bytes. They are the owners whose name is also listed in
`LINKER_SYMBOLS` (`tools/boot_c_campaign.py`): the linker script definition is
absolute, so the linked image keeps the address but exposes no function symbol
for the catalogue. `dlib_displist_direct_end__FP13DLIB_DISPLIST` reproduced that
state and lost it again when its `LINKER_SYMBOLS` line was dropped, which is
what placed it in the catalogue. Relabelling the remaining 55, and confirming
that none of them is referenced only through that absolute definition, is open
work.

## A third GNU chain: the pre-patch trial cc1

The three Gu rotation helpers (`RotateX`/`RotateY`/`RotateZ`, 260 bytes each)
reproduce the retail **descending** callee-saved save order (`sd $s1,0x0` then
`sd $ra,0x8` for the smallest frame) only with a second locally built GNU 2.9
`cc1` (sha256 `37704f48…`) — the same reconstructed EE source tree as the
pinned chain, built **without** the RAC2 "increasing callee-saved saves" patch
that the pinned `cc1` (sha256 `9614ecee…`) carries. The measured cause is that
patch: with it, `save_restore_insns` walks the save registers upward, and the
prologues of these three functions come out in the opposite order (252/260,
252/260 and 252/260 bytes equal). `RotateY` additionally needs its three
product terms written `m0*s + m8*c`, which fixes the temporary order.

The profile is a per-source selector (`gnu-ee-trial`, pinned in
`config/boot/compiler_trial.json` with the driver, `cpp` and `cc1` SHA-256
values) and only the three files carry a `config/cflags.txt` line. The stage
directory holds the pinned chain's `cpp`, the trial `cc1` and the Sony SDK
`xgcc` driver whose `-B` path selects them; it is not committed. The trial
`cc1` is the one of OpenRAC/rac2-decomp's compiler recipe at commit `7fccf735`,
and `tools/compiler/build_gnu_ee.sh gnu-ee-trial` rebuilds it from the same
sources ([getting the tools](../contributing/toolchain.md)). Controls: the three sources fail
under the pinned chain, the gate recompiles every other object with its
declared chain and reproduces all other object pins unchanged, and the
complete ELF is byte-exact.

## A fourth chain: upstream save order with the division padding

The level bodies above 412 bytes were blocked by a single measured cause: the
instruction sequence of the reconstruction was right and only the **register
numbers** differed, the prologue included. The retail saves the general
purpose registers before the floating point ones; the pinned chain carries the
RAC2 "increasing callee-saved saves" patch, which walks the save registers
upward, and the `gnu-ee-trial` chain of the previous section is the same tree
without it.

The `Quat_Slerp__FP4QUATPC4QUATT1f` body of the levels (416 bytes, twenty
placements) is the measurement: under the pinned chain the first difference
is at byte 8, under `gnu-ee-trial` it jumps to byte 204, where the first
fifty-one instructions match word for word.

Two anchored edits on top of the project's own
`tools/compiler/patches/0002-rac5-div-pad.patch` produce the chain that
matches, collected in
`tools/compiler/patches/0003-rac5-upstream-saves-divpad.patch`:

1. the division padding hook no longer overwrites the tree's own loop
   padding hook (the two hooks are separated: `AFTER_DBR` keeps the loops,
   `AFTER_DBR_3` does the divisions);
2. the "increasing callee-saved saves" option is reverted, so the prologue
   saves the general purpose registers first.

The profile is pinned per source as `gnu-ee-trial-divpad` in
`config/boot/compiler_trial.json` (built into a private local stage), and the level
bodies name it in the `profile` column of `config/levels/body_sources.tsv`.

Controls: the change is **additive**. The 177 level bodies accepted before
it are recompiled with the new `cc1` and produce **byte-identical objects**,
so no accepted body is disturbed. The boot campaign keeps its own profiles;
the new chain is selected per source, like the others.

## An opt-in correction for block-move loop counts

The `gnu-ee-trial-divpad` compiler inserts one extra `nop` before each of
two aggregate-copy loop branches in the 536- and 540-byte level record
initializers. The words are already present in `cc1` assembly under
`.set noreorder`; the assembler does not add them. A delayed-branch RTL dump
places the branches directly after the pointer increments. The post-DBR
`mips_r5900_pad_loops` pass counts a 32-byte `movstrsi_internal2` copy as
one RTL instruction although it emits at least seven aligned or fifteen
unaligned load/store words. The pass therefore mistakes these already-long
loops for short ones.

The [targeted source patch](../../tools/compiler/patches/0004-rac5-blockmove-loopcount.patch)
counts those emitted words only for this 32-byte block-move form. It is
composed on a separate copy of the qualified `gnu-ee-trial-divpad` source;
the existing compiler and every existing source routing stay unchanged.
The opt-in selector `gnu-ee-trial-divpad-blockmove` pins the private `cc1`
binary by SHA-256 in `config/boot/compiler_trial.json`.

Isolated linked comparisons reproduce all 38 USA placements of the 536- and
540-byte forms and four additional 528/532-byte record bodies. All 140
previously accepted sources using `gnu-ee-trial-divpad` retain their pinned
object SHA-256 and exact linked body at one representative placement each
when compiled with the new `cc1`. These are profile controls. The accepted
new sources also pass the complete USA module gate twice (hash refresh and
normal hash-verifying run), **21/21 modules exact** on both passes. The
compiler change is selected only on its measured source rows; the original
`gnu-ee-trial-divpad` binary and source routing remain pinned.

The patch is applied with `git apply` to the qualified source tree before
building `cc1`; a separate rebuild reproduced its patched source hash and
the pinned binary hash. The full ELF hash includes debug information and is
sensitive to the absolute build directory. A reproducible build maps the
working directory to the qualified build path with
`-fdebug-prefix-map`; the emitted code and read-only data sections were
identical even without that mapping. No compiler binary is committed.

## Level-only R5900 `mfc1` assembler route (2026-11-06)

The default GNU EE assembler adds one load-delay `nop` after `mfc1` in the
148-byte `LEVEL_01:0x0639E8` body; the retail body has no such instruction.
Its floating-condition delay `nop` must still be preserved. The separately
built assembler uses OpenRAC RAC2's public
[targeted source transformation](https://github.com/OpenRAC/rac2-decomp/blob/e07c4844d64b007377031e49c683d57fba8db07c/tools/compiler/transformers/r5900_mfc1_interlock.py),
which exempts only R5900 `mfc1` from the obsolete coprocessor-load delay.
The external binary is pinned by SHA-256 `b0bb487958caa611e8cc88a5675135035ea21e79fc5659323bff5bfd81b890f3`
in [`config/levels/compiler_trial.json`](../../config/levels/compiler_trial.json);
the binary is not distributed here.

This is a per-source level-body route: `body_sources.tsv` selects
`r5900-mfc1` only for `src/levels/shared/LEVEL_01_0639E8.c`, and the gate
requires an explicit `--extra-as r5900-mfc1=PATH` with the pinned hash.
The default assembler remains selected for every other accepted source.
Isolated linked comparisons reproduce the complete 148-byte body at all
20 numbered USA level placements from one C object. Complete-module
qualification passes **21/21 USA modules exact**, with 2,371 SN batch links.
The 22,829 previously accepted source rows and their object SHA-256 pins
remain byte-for-byte unchanged. The gate receipt records both assembler
hashes and rejects a missing or changed alternate binary.

## Level-only EE floating-delay assembler route (2026-11-06)

The 100-byte `LEVEL_01:0x001940` float-step body has a retail `mtc1`
latency delay and a floating-branch delay slot that the default GNU EE
assembler does not preserve together: it emits 96 bytes from the same C.
A separately recovered private EE assembler emits the complete 100-byte
retail body at all twenty numbered USA levels. Its binary SHA-256 is
`d2f76ccfa6a7efcbe8605a6f52fe602354370b4d8dce55650c281dc95ebab9de`.
This is a toolchain measurement, not evidence that the private binary may
be redistributed or that it is the original game assembler.

The level profile names this opt-in route `ee-frozen` and allows only
`src/levels/shared/LEVEL_01_001940.c` to select it. The gate requires
an explicit hash-checked `--extra-as ee-frozen=PATH`; every other accepted
source retains its existing assembler route. Complete-module qualification
passes **21/21 USA modules exact**, with 2,374 SN batch links. The
22,831 previously accepted source rows and their object SHA-256 pins are
unchanged. The gate receipt records the hashes of the default,
`r5900-mfc1` and `ee-frozen` assemblers.

## The ProDG compiler on level sources (22 December 2026)

The unmodified ProDG 3.01 compiler, already pinned as `prodg2953`, was compared
with the accepted routes of the level sources. The base options were `-O2 -G0`
and the other options of each source, but `-fno-gcse` only where stated. The
output was assembled with the pinned GNU assembler.

The first sample was 1,200 random accepted level sources from the four GNU
profiles `pinned`, `gnu-ee-trial`, `gnu-ee-trial-divpad` and
`gnu-ee-trial-divpad-blockmove`:

| Added options | Same code as the accepted route |
| --- | ---: |
| none | 662 |
| `-fopt-stack` | 1,100 |
| `-fopt-stack`, and `-fno-gcse` for the seven sources that have it | 1,103 |
| `-fopt-stack -g` | 1,113 |
| any of these | 1,117 |

Of the other 83 sources, 31 use `long long`, which this compiler does not
compile. The rest differ in some words. They were written for the GNU
compilers, so part of that difference may come from the source.

The second sample was 1,213 level bodies that were still open. For 448 of them
a retained or new source had no differing word with this compiler: at least 399
with the pinned GNU assembler, and the others with the assembler that ProDG 3.01
ships, which is not pinned here. This compares body words, before the link
and the review that acceptance requires. For 441 of the 448 an exact form was
already recorded, on various routes.

**Memory and common subexpressions.** In global common subexpression
elimination, this compiler treats every store and every call in a block as
killing every load in it, without an alias check. The GNU compilers used here
check whether the store can alias the load, so they carry some loads across
a store where retail reloads. This explains several bodies that needed
`-fno-gcse` or stayed open. The two rules give different results in 85
compared sources, and the pass dumps of the ProDG compiler follow the first
rule in all 85.

**Limits.** This is measured evidence that the ProDG compiler is close to the
one that built the levels. It is not proof of identity: 52 sources of the
sample that it compiles still differ, and the original options are unknown.
Accepted sources keep their routes, and each new source needs its own
measured route and the complete gate.

In use on 22 December 2026: 146 level sources at 150 placements select
`prodg2953`, of which 83 use `-fopt-stack`, 42 use `-fopt-stack -g` and 21 use
neither. In the boot, 118 sources select it, one of them with `-fopt-stack`.

## One command line for the level code, C++ and short loops (22 December 2026)

One command line of the ProDG 3.01 compilers reproduces most level code without
any option that belongs to one file:

```
cc1plus -quiet -O2 -G0 -fopt-stack -fbyte-bool -fno-exceptions -mno-check-zero-division -g
```

`cc1` with the same options, except `-fbyte-bool` and `-fno-exceptions`, does it
for C sources. The comparison used 1,500 random accepted level bodies of
different shapes, each at one placement, with their accepted C (`long` in place
of `long long`). It compares the code words with retail and masks the relocation
fields, so it is a compiler measurement and not a link:

| Assembler after `cc1` | Bodies without a differing word |
| --- | ---: |
| Ps2EeAs 1.8.19.316 (`ps2eeas`) | 1,301 |
| Ps2EeAs 1.9.25.758, unmodified | 1,352 |
| the pinned GNU `as` | 1,354 |
| `r5900-mfc1` | 1,359 |
| the GNU `as` with the loop rule below (`r5900-loop6`) | **1,418** |

Without `-fopt-stack` the last row falls to 620, and without `-g` to 1,343. The
other 82 bodies include library code that another compiler built, and sources
shaped for the GNU compilers. This is strong evidence for the compiler family.
It does not prove the exact release or the original source.

**C++ sources.** The level modules still name 52 `.cpp` files
([source_files.tsv](../../config/levels/source_files.tsv)). A one-byte `bool`,
reference temporaries and small inline methods give code that C reproduces only
with awkward types. The profile `prodg2953cxx` pins `cc1plus.exe` of the package
that is already pinned as `prodg2953` (SHA-256 `78a0df90…`). A `.cc` source selects
it, and only a `.cc` source can. Such a file defines one external function, in
`extern "C"`, so the retail linker symbol stays the name in the source.
`tools/c_source_policy.py` checks this in the source and in the preprocessed text.
The gate then requires that the object holds that function at offset 0, no other
function, and no initialized or zeroed data, static constructor, exception table or
out-of-line copy of an inline function.

**The C++ runtime.** `operator new`, `operator new[]`, `operator delete`, the check of
exception specifications and the two functions that throw `bad_cast` and `bad_typeid`
have exception regions, so no C form of them exists. They belong to Sony's library and
not to the game code. The profile `sdk991111cxx` is the `cc1plus` of the SDK sources
that `sdk991111` is already built from, unmodified. With `-O2 -G0 -fexceptions`, one source
of each function is exact at every USA level placement (124 in the 21 modules).

Such an object also holds an exception table and a frame record. The gates accept them
only from this compiler and only when they equal the ones that the retail program
registers for the function: the protected ranges with their landing pads, their order,
the extent of the function and the register save rules. This tells compilers apart that
give the same code. The `cc1plus.exe` 2.9-ee-991111 of an SN package compiles all six
sources to the same instructions, but ends a protected range at another instruction in
four of them, and is refused. The compiler also writes the names of runtime functions and
virtual tables itself. [`cxx_runtime.tsv`](../../config/levels/cxx_runtime.tsv) gives
their module addresses, and `tools/level_cxx_runtime.py` lists how each is checked.

**Short loops.** The assembler adds nops to a loop that is too short for the
R5900. Counted from the branch target through the delay slot, Ps2EeAs 1.8.19.316
adds nothing, and 1.9.6.516 and 1.9.25.758 pad to seven instructions. In the 21
USA level modules 5,503 backward branches close a loop of exactly six
instructions. The only shorter loops, two of five instructions in each module, are
in `__do_global_ctors` and `__cp_pop_exception`, runtime library code that
`sdk991111` reproduces. The retail assembler therefore padded to six.

No release of Ps2EeAs with that rule is available to this project, so the rule is a
source patch of the rebuilt GNU `as`: the route `r5900-loop6`
([`0059-rac5-gas-r5900-loop6.patch`](../../tools/compiler/patches/0059-rac5-gas-r5900-loop6.patch)).
The patch pads loops to six instructions and follows the SN assembler in five other
places: a label behind a `noreorder` block still counts for the padding before `div.s`
and `sqrt.s`, a label stays in front of added nops, the last label in front of an
alignment moves behind it, 64-bit constants and doubles in general registers have its
expansion, and `la` adds a 16-bit offset with one instruction. An independent private
comparison with the SN assembler, its loops padded to six, gave the same instructions
and relocation sites on 20,000 random accepted level sources and 1,240 boot sources.

**The operand of `sqrt.s`.** On 23 December 2026 the assembler got a second patch
([`0062-rac5-gas-r5900-sqrt-operand.patch`](../../tools/compiler/patches/0062-rac5-gas-r5900-sqrt-operand.patch)).
The opcode table of the archive marks the wrong source register for `sqrt.s` and
`rsqrt.s`, so the assembler left out the nop between the `mtc1` of a constant and the
`sqrt.s` that reads it. Three releases of Ps2EeAs keep that nop. Among the 20,188 `sqrt.s` of
the 21 USA level modules, one follows such an `mtc1` (`LEVEL_02:0x1C052C`), and retail has
the nop there; none reads the register of an `mtc1` directly before it. All 3,474 level and
75 boot sources of the route compile to the same complete objects with both assemblers. Of
these, 1,443 contain `sqrt.s` or `div.s`.

**Save slots of functions with stack parameters.** Under `-fopt-stack` the ProDG
compiler saves the `$s` registers in eight-byte slots with `sd`. In the 104,846
candidate bodies of the 21 USA level modules, all 632 that read a stack parameter and
save such registers keep 16-byte slots instead: `sq`, ascending, with `$ra` by `sd` on
top. None of the 43,566 bodies with eight-byte slots reads one. The only other shape
with the wide frame (`LEVEL_01:0x0355E8` and its copies) never reads its ninth
parameter, but its accepted caller passes nine arguments. No option and no form of the
source brings this frame out of the pinned ProDG compiler (GCC 2.95.3 SN BUILD 1.36),
so the difference is one between compiler builds.

The profile `gnu-ee-trial-stack-slots` is the rebuilt GNU compiler with this rule and
with the code generation of the SN compiler
([`0061-rac5-sn-code-generation.patch`](../../tools/compiler/patches/0061-rac5-sn-code-generation.patch)):
wide slots for every function that receives a parameter on the stack, whether it reads
it or not. A source selects it explicitly. Its first version, of 22 December 2026, had
the frame rule only. It missed bodies whose other instructions depend on passes that
the GNU compiler has and the SN compiler has not.

Most of the patch is the work of llesieur99 in OpenRAC/rac-sac-decomp: the `linelabels`
toolchain (commit `9cb630478e34947a475239822a23909736d398c2`), which accepts such
functions in Secret Agent Clank. The rest comes from the dumps that both compilers write
after each pass (`-da`). They show the first pass in which two compilations of one source
differ. Measured on 23 December 2026 with `r5900-loop6`:

| Sources, exact in the retail module | first version | `linelabels` | this patch |
| --- | ---: | ---: | ---: |
| all 352 sources of the profile | 352 | 329 | **352** |
| the 1,062 distinct sources of the common command line | 722 | 897 | **1,051** |
| random sample of 1,500 sources of that line, copies included | not run | not run | **1,489** |

In the first row every source has its own flags, except that `linelabels` ran without
flags and with `-g`; the profile gives the same 352 with
`-g -mno-check-zero-division`. In the other rows the flags are
`-g -mno-check-zero-division`, and `-fno-sqrt-line -mno-check-zero-division` for
`linelabels`, which writes line labels by default. The pinned ProDG compiler stays the
route of these sources: the rebuilt compiler is a second, independent build that agrees
with it. Of the eleven differences, one is a C extension that the GNU front end lacks. The
other ten bodies differ in registers, in the order of instructions or in the form of a loop.

The five open bodies with this frame that were exact only under a private model of the
rule are now exact with the profile: `LEVEL_01:0x0ACA68`, `0x120818` and `0x1E86C8`,
`FRONTEND:0x009340`, and `LIGHT_SetupLightsNearPoint` in the boot (6,212 bytes).
`FRONTEND:0x009340` needs the option `-fclear-constructors` of the patch: the C++ front
end clears every structure before its initializer fills it, and the C front end does not
when every member has a value. `LEVEL_01:0x021B10` stays open: its frame holds an unused
slot that no accepted form explains.

The compiler has a limit that it shares with the other GNU builds. When a function without
a stack parameter keeps a 128-bit value in a saved register, the SN compiler sorts the
slots by width and this one does not. Such sources stay with `prodg2953`.
