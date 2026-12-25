# Matching blocker findings

These records preserve the evidence behind the [matching blocker register](matching-blockers.md).
Use the register for current diagnoses and retry conditions, and the [progress
snapshot](../../progress/status.json) for accepted counts.

File reusable positive and negative results under the relevant mechanism.
Extend an existing family record when the same scope was retried. Use a dated
heading for distinct evidence spanning several mechanisms and link it from
the relevant entries. Include the release, route, placement coverage, outcome,
first difference or control checks, and remaining question. Link the retained
source and PR or commit where available.

Older measurements below preserve the routes, checks and candidate status at
the time. Later evidence may supersede them. Keep game data, private logs,
trial objects and instruction listings outside the public notes.

## Mechanism index

| Entry | Topic |
| --- | --- |
| [01](#blocker-01) | Register allocation on long bodies |
| [02](#blocker-02) | The delay slot's filler and argument order |
| [03](#blocker-03) | Prologue and entry-block ordering |
| [04](#blocker-04) | Store order is a permutation, not one rotation |
| [05](#blocker-05) | Strict aliasing and the reload the retail keeps |
| [06](#blocker-06) | Sixteen-byte copies: a scalar `TImode` value |
| [07](#blocker-07) | The `ldl`/`ldr` aggregate copy |
| [08](#blocker-08) | The float copy, field by field |
| [09](#blocker-09) | Division padding and the prologue save order |
| [10](#blocker-10) | `movn` |
| [11](#blocker-11) | Non-canonical pages and symbol naming |
| [12](#blocker-12) | Two functions in one body |
| [13](#blocker-13) | Erased calls, loader-patched calls and the harness/gate gap |
| [14](#blocker-14) | A body that carries an absolute address |
| [15](#blocker-15) | The assembler is chosen per object |
| [16](#blocker-16) | What this toolchain has no spelling for |
| [17](#blocker-17) | Compiler profiles and their measured effects |
| [18](#blocker-18) | Body boundaries, `next_label` and alignment |

## USA boot functions accepted with the rule of the FAKEMATCH mark (23 December 2026)

The last 15 open functions of the boot (14,728 bytes) are accepted. RAC3 keeps
functions of this kind in C with a small assembly block; the project owner took
that rule on 23 December 2026 ([working rule
6](../../AGENTS.md#seven-working-rules)). 14 functions have marks, which
[`config/fakematch.tsv`](../../config/fakematch.tsv) lists with their reasons;
`RADTimerRead` is plain C. Every place now belongs to accepted C, to the [table
of original assembly](../../config/handwritten_asm.tsv), to the alignment or to
[words of removed
functions](../research/level-function-inventory.md#words-left-of-removed-functions).

| Function | Bytes | Marks | What it is |
| --- | ---: | --- | --- |
| [`SKIN_DrawMesh`](../../src/boot/SKIN_DrawMesh__FP14GDE_Header_PS2PUiUiibUiffT4fT4.c) | 1,572 | 1 ordinary | The test of the end flag in front of the last flush, as in its copy [`LEVEL_01:0x088350`](#usa-level-functions-accepted-with-the-rule-of-the-fakematch-mark-23-december-2026). |
| [`snNotifyDebugger`](../../src/boot/snNotifyDebugger.c) | 12 | 1 assembly block | One `nop` in front of the return. No compiler of the project gives it from C; two directives keep the assembler from moving it. |
| [`snAllBreaksOut`](../../src/boot/snAllBreaksOut.c) | 12 | 1 assembly block | The same. |
| [`snAllBreaksIn`](../../src/boot/snAllBreaksIn.c) | 12 | 1 assembly block | The same. |
| [`func_01EA9860`](../../src/boot/func_01EA9860.c) | 6,116 | 3 assembly blocks, 1 empty barrier | `plzcw` on a masked word and the two halves of an unaligned load, which retail schedules apart; the barrier gives two pointers their registers. |
| [`RADTimerRead`](../../src/boot/RADTimerRead.c) | 124 | none | Plain C with the helper `CpuGetCount()` of RAC3. |
| [`radmemcpy`](../../src/boot/radmemcpy.c) | 2,120 | 11 assembly blocks, 2 ordinary | 64-bit and unaligned loads, `pcpyld`, `pref` and a store that the compiler would mix with its own, two pairs of `nop` in front of a loop, and two groups that keep the steps in place. |
| [`radmemset`](../../src/boot/radmemset.c) | 560 | 3 assembly blocks | `pcpyld`, a quadword store that stays out of the delay slots, and an unaligned store of the low word of a 64-bit register. |
| [`radmemset16`](../../src/boot/radmemset16.c) | 564 | 3 assembly blocks | The same three operations. |
| [`func_01EB2F30`](../../src/boot/func_01EB2F30.c) | 1,264 | 2 assembly blocks | `pextlw` and `ppach` on words that the builtin functions would copy first. The other six multimedia operations are builtin functions. |
| [`func_01EC1AA0`](../../src/boot/func_01EC1AA0.c) | 800 | 1 assembly block, 1 empty barrier | One load of -1 that the compiler would share with the -1 of the sector rounding, and a barrier that counts as two more uses of the sector. |
| [`sceCdInit`](../../src/boot/sceCdInit.c) | 744 | 1 register variable, 2 empty barriers | A variable that names `$sp` and two barriers with it as their operand. They keep the pairs of the scheduler even and take `$t0` away at one place. |
| [`StartThread`](../../src/boot/StartThread.c) | 376 | 1 assembly block | The block that fills the start frame of the thread. RAC3 has the same one in `func_0011FD40`. |
| [`func_01ED3B90`](../../src/boot/func_01ED3B90.c) | 328 | 1 ordinary | A `volatile` local without a second writer: retail reads the command from the stack at every use. |
| [`GetTimerSystemTime`](../../src/boot/GetTimerSystemTime.c) | 124 | 1 assembly block | The block that reads timer 2 and its overflows. RAC3 has it in `func_0012DCB0`; `iGetTimerSystemTime`, which is nothing but this block, stays original assembly. |

**Left the table of original assembly.** `RADTimerRead` stood there because it
reads the cycle counter with `mfc0`. The helper `CpuGetCount()` of
OpenRAC/rac3-decomp covers that instruction, and its two last differences went
when the stored counter and the milliseconds became `volatile`:
`func_01EB0DB0`, the completion callback of a background read, calls the
function too and is the second writer. `func_01ED3B90` stood there because of
`ei`. The helpers cover every instruction of it; with the global pointer saved
in each branch and the `volatile` packet the registers are those of retail.

## USA level functions accepted with the rule of the FAKEMATCH mark (23 December 2026)

20 functions of the level modules are accepted at 192 places (297,504 bytes by
placement). They were held because their sources were exact only with a
statement of which retail holds no instruction, because one decision of the
compiler was not explained, or because no C form gives a block. Since 23
December 2026 such code is accepted with a mark ([working rule
6](../../AGENTS.md#seven-working-rules), [blocker
19](matching-blockers.md#blocker-19)). Three of the functions (29 places) are
plain C after all. Every mark names what retail shows and what is a guess, and
[`config/fakematch.tsv`](../../config/fakematch.tsv) lists it.

| Function | Bytes | Placements | Marks | What it is |
| --- | ---: | ---: | --- | --- |
| [`LEVEL_01:0x05D5C0`](../../src/levels/01_pokitaru/LEVEL_01_05D5C0.c) | 960 | 15 | none | The second write of the loop index is an argument: retail passes this zero to the last call (`+0x374`). |
| [`LEVEL_01:0x164C30`](../../src/levels/01_pokitaru/LEVEL_01_164C30.c) | 1,224 | 13 | none | Two inline helpers write `position.w`. `LEVEL_01:0x179D40` calls them in the same order, and retail keeps one of the two stores there too. |
| [`LEVEL_05:0x17EF38`](../../src/levels/05_medical_outpost/LEVEL_05_17EF38.c) | 1,260 | 1 | none | The first row of the matrix is scaled by 1.0 with the helper that scales the other two rows. The compiler drops its stores only after the registers are assigned. |
| [`FRONTEND:0x011AD8`](../../src/levels/frontend/FRONTEND_011AD8.c) | 744 | 21 | 1 ordinary | An empty group behind the second draw call. Retail aligns the code behind that branch as for a loop; what stood there is a guess. |
| [`LEVEL_01:0x088350`](../../src/levels/01_pokitaru/LEVEL_01_088350.c) | 1,596 | 20 | 1 ordinary | A test of the end flag in front of the last flush, always true. Retail builds half of an address again behind the loop, which shows a path around the flush; the condition is a guess. |
| [`LEVEL_01:0x08A0A0`](../../src/levels/01_pokitaru/LEVEL_01_08A0A0.c) | 4,376 | 20 | 1 assembly block, 1 empty barrier | The path for a single cached key copies 48 bytes in `$t0` to `$t2` with a `nop` between the accesses, which no C form gives. The barrier names `$s1`, so that the compiler saves it as a quadword, as retail does. |
| [`LEVEL_01:0x08ECC0`](../../src/levels/01_pokitaru/LEVEL_01_08ECC0.c) | 668 | 20 | 1 ordinary | The stored position is scaled by 1. Two registers show one more use of its y or z; what the use was is a guess. |
| [`LEVEL_01:0x0B8020`](../../src/levels/01_pokitaru/LEVEL_01_0B8020.c) | 1,396 | 15 | 1 ordinary | A limit of the second ratio that nobody reads. Registers and order show a branch that compares it with 0.0; the upper limit is a guess after `LEVEL_16:0x11C880`. |
| [`LEVEL_16:0x0A7060`](../../src/levels/16_multiplayer_01/LEVEL_16_0A7060.c) | 1,396 | 5 | 1 ordinary | The same statement as in `LEVEL_01:0x0B8020`; this is the function in the multiplayer modules. |
| [`LEVEL_01:0x0C2398`](../../src/levels/01_pokitaru/LEVEL_01_0C2398.c) | 1,904 | 17 | 1 ordinary | A label that repeats the name of a variable. It gives no instruction and decides which of two saved addresses comes first. At seven places it stands at the other one of the two variables; the copies in levels 5, 15 and 21 were exact without it. |
| [`LEVEL_01:0x1301F8`](../../src/levels/01_pokitaru/LEVEL_01_1301F8.c) | 1,452 | 17 | 1 ordinary | A limit that nobody reads, behind the step of the angle. Retail ends a block there with 1.0 already loaded; which value the test reads is a guess. |
| [`LEVEL_01:0x1774B8`](../../src/levels/01_pokitaru/LEVEL_01_1774B8.c) | 356 | 6 | 1 ordinary | An empty test of the angle against the sweep at the end of the first loop. Retail loads the sweep ahead of the loop; the comparison is a guess. |
| [`LEVEL_16:0x1130A8`](../../src/levels/16_multiplayer_01/LEVEL_16_1130A8.c) | 984 | 5 | 1 ordinary | An unread load of `D_001B4C28` in front of two loops, whose registers show one more use of it. Its place is a guess. |
| [`LEVEL_16:0x11C3E0`](../../src/levels/16_multiplayer_01/LEVEL_16_11C3E0.c) | 780 | 5 | 1 ordinary | A limit of the ratio that nobody reads, as in the next gauge function `LEVEL_16:0x11C880`, where a part of it is in retail. |
| [`LEVEL_16:0x168D58`](../../src/levels/16_multiplayer_01/LEVEL_16_168D58.c) | 1,092 | 1 | 1 ordinary | An unread load of the mask of the active views. The register of its address shows one more use; its place is a guess. |
| [`LEVEL_19:0x15C910`](../../src/levels/19_multiplayer_04/LEVEL_19_15C910.c) | 1,840 | 1 | 1 ordinary | The angle is brought into the range of a turn and nobody reads it. Nine registers show a branch on the angle; limits and wording are a guess after `LEVEL_01:0x199710`. |
| [`LEVEL_22:0x115E60`](../../src/levels/22_skyboard_kalidon/LEVEL_22_115E60.c) | 572 | 2 | 1 ordinary | A size that is replaced before its first use. A block ends behind the two stores of the settings; the comparison is that of the drawing function `LEVEL_22:0x116590`. |
| [`LEVEL_03:0x1A76D0`](../../src/levels/03_kalidon/LEVEL_03_1A76D0.c) | 2,940 | 5 | 3 ordinary | The position is written back unchanged in front of the transform, where the sibling functions store the moved one. The two groups are those of the siblings. |
| [`LEVEL_15:0x131740`](../../src/levels/15_giant_clank_metalis/MOBYS/GCS/GCS_World/LEVEL_15_131740.c) | 1,280 | 2 | 1 register variable, 1 empty barrier, 1 ordinary | The remains of a loop over one element that the compiler took away: an unread zero in `$a0` and two values kept in registers of their own. No form of the loop itself gives them. |
| [`LEVEL_08:0x018A98`](../../src/levels/08_dayni_moon/LEVEL_08_018A98.c) | 244 | 1 | 1 empty barrier | The barrier names a variable as written. The compiler keeps the addresses of two neighbours in the order of a hash of their names; the same source without the barrier is exact at eleven other levels. The function was accepted before at its other 19 places. |

**A store that writes back what is there.** The compiler removes a store of a
value that the same address already holds, but only after the registers are
assigned (`reload_cse_regs`). Such a store changes registers and order and
leaves no instruction. That settled `LEVEL_03:0x1A76D0`, `LEVEL_01:0x08ECC0`
and `LEVEL_05:0x17EF38`.

**Accepted callers corrected.** 19 functions that take an icon from a table and
draw it with a copy of `FRONTEND:0x011AD8` now pass the two scale factors and
the angle, which retail hands on in the float registers. 19 functions that
choose one of three panel drawings now pass the address of the panel record as
the second argument; retail has it in `$a1`. Both groups keep their bytes.

## USA level functions settled by a helper, an array index and an absolute symbol (23 December 2026)

Four functions of the level modules are accepted at 62 places (28,812 bytes by
placement). All use the command line of the game: `prodg2953`, `-fopt-stack -g
-mno-check-zero-division`, assembler `r5900-loop6`.

| Function | Bytes | Placements |
| --- | ---: | ---: |
| [`FRONTEND:0x007ED8`](../../src/levels/frontend/FRONTEND_007ED8.c) | 896 | 21 |
| [`LEVEL_01:0x099540`](../../src/levels/01_pokitaru/LEVEL_01_099540.c) | 228 | 20 |
| [`LEVEL_01:0x09FDA8`](../../src/levels/01_pokitaru/LEVEL_01_09FDA8.c) | 228 | 20 |
| [`FRONTEND:0x011768`](../../src/levels/frontend/HUD/hud/FRONTEND_011768.c) | 876 | 1 |

- [`FRONTEND:0x007ED8`](../../src/levels/frontend/FRONTEND_007ED8.c) is the
  level copy of the boot function
  [`TEXMGR_SetCurrent`](../../src/boot/TEXMGR_SetCurrent__FUi.c). The inline
  helper that fills the five texture registers for a given number of mipmap
  levels settles it here too: the calls pass 0, so the loop over the smaller
  levels disappears.
- [`LEVEL_01:0x099540`](../../src/levels/01_pokitaru/LEVEL_01_099540.c) runs
  the queued calls of one draw context. Retail tests the layer of each call
  (`sltiu`, `bnel`, then a zero from `$zero`), although every call gets the
  first view. The source makes a view index from the layer and limits it to the
  last view of the queue. The boot copy is
  [`func_01E790B0`](../../src/boot/func_01E790B0.c).
- [`LEVEL_01:0x09FDA8`](../../src/levels/01_pokitaru/LEVEL_01_09FDA8.c) indexes
  the array of the pad records in every statement. The earlier source set a
  pointer to the array once more inside the loop, which [blocker
  19](matching-blockers.md#blocker-19) refuses.
- [`FRONTEND:0x011768`](../../src/levels/frontend/HUD/hud/FRONTEND_011768.c)
  passes the sizes of two embedded images. Retail builds both numbers with
  `lui` and `addiu` and has no relocation there, as for a symbol with a value
  and no section. The names `D_00032880_size` and `D_00076980_size` are entries
  of the [absolute symbol table](../../config/levels/absolute_symbols.tsv); the
  [level gate](../gates/level-c-witness.md#absolute-linker-symbols) takes their
  values from the images.

## USA boot functions that call the helpers of RAC1, RAC2 and RAC3 (23 December 2026)

15 boot functions (3,268 bytes) are accepted with the helpers of
[`ee_boot_helpers.h`](../../src/boot/ee_boot_helpers.h), which come from
OpenRAC/rac1-decomp, OpenRAC/rac2-decomp and OpenRAC/rac3-decomp under the names they
have there. The [scope](../gates/boot-match-scope.md) states the rule. The library
functions use `sdk991111` with `-O2 -G0`, like their neighbours. `func_01EBDAE8`,
`VsyncIntHand__Fi` and `mult64anddiv` use the command line of the game (`prodg2953`,
`-fopt-stack -g -mno-check-zero-division`, assembler `r5900-loop6`).

| Function | Bytes | Helpers |
| --- | ---: | --- |
| [`func_01ED1CB0`](../../src/boot/func_01ED1CB0.c), the alarm function of `DelayThread` | 40 | `CpuSync()`, `CpuEnableInt()` |
| [`func_01EBDAE8`](../../src/boot/func_01EBDAE8.c), the power-off function of the hard disk | 36 | `CpuSync()`, `CpuEnableInt()` |
| [`VsyncIntHand__Fi`](../../src/boot/VsyncIntHand__Fi.c) | 40 | `CpuSync()`, `CpuSyncP()`, `CpuEnableInt()` |
| [`func_01EA3860`](../../src/boot/func_01EA3860.c) | 72 | `CpuLoadGp()`, `CpuSetGp()`, `CpuSync()`, `CpuEnableInt()` |
| [`func_01ED5430`](../../src/boot/func_01ED5430.c) | 68 | `CpuLoadGp()`, `CpuSetGp()`, `CpuSync()`, `CpuEnableInt()` |
| [`func_01EC27A8`](../../src/boot/func_01EC27A8.c) | 84 | `CpuLoadGp()`, `CpuSetGp()` |
| [`func_01ED4088`](../../src/boot/func_01ED4088.c) | 204 | `CpuSwapGp()` |
| [`scePowerOffHandler`](../../src/boot/scePowerOffHandler.c) | 160 | `CpuGp()` |
| [`scePadSetDmaCallback`](../../src/boot/scePadSetDmaCallback.c) | 292 | `CpuGp()` |
| [`iSetTimerHandler`](../../src/boot/iSetTimerHandler.c) | 268 | `CpuStoreGp()` |
| [`sceSifAddCmdHandler`](../../src/boot/sceSifAddCmdHandler.c) | 120 | `CpuGetGp()` |
| [`sceSifExecNotifyHandler`](../../src/boot/sceSifExecNotifyHandler.c) | 168 | `CpuGetGp()`, `CpuSwapGp()` |
| [`sceSifCallRpc`](../../src/boot/sceSifCallRpc.c) | 512 | `CpuGetGp()` |
| [`sceSdRemote`](../../src/boot/sceSdRemote.c) | 904 | `CpuGetGp()`, `CpuSwapGp()` |
| [`mult64anddiv`](../../src/boot/mult64anddiv.c) | 300 | `plzcw_asm()` |

**Which form of `$gp`.** The library keeps the global pointer of a program that
registers a function and runs that function with it. Three details show which helper
retail has. In `scePowerOffHandler` the store of `$gp` fills the delay slot of a
branch, which the compiler never does with a statement of assembly, so the plain
register of `CpuGp()` is right. `iSetTimerHandler` loads the flags of the timer again
behind the store, although it has just written them, so the store may write any
memory (`CpuStoreGp()`). A callback whose `$gp` lies in memory gets it with one `lw`
(`CpuLoadGp()`); one whose `$gp` was loaded first gets two moves (`CpuSwapGp()`).

**Counting in one register.** `mult64anddiv` puts the shifted divisor into the
variable of the shift and counts there, once for a divisor that is a power of two and
once for the division on two 16-bit digits. With a variable for each count four words
differ.

**Left the table of original assembly.** `VsyncIntHand__Fi`, `func_01EA3860`,
`scePadSetDmaCallback` and `iSetTimerHandler` stood in
[`config/handwritten_asm.tsv`](../../config/handwritten_asm.tsv) because of `ei` or a
store of `$gp`. A reviewed helper covers both now, and their C is exact. OpenRAC/rac3-decomp
has the counterparts of three of them in C as well (`func_0012EDD0`, `func_0012FD50`,
`func_00125A70`).

**Still listed there at first.**

- `func_01ED3B90` (328 bytes): the helpers cover every instruction. With them
  21 words differed in register numbers only. It is
  [accepted](#usa-boot-functions-accepted-with-the-rule-of-the-fakematch-mark-23-december-2026)
  since the same day. RAC3 keeps the counterpart `func_00121DF0` as `ASM_FUNC`.
- `func_01ED9728` (692 bytes) loads `$gp` from the timer record and never saves the
  value before. No helper of the three projects does that; RAC3 keeps `func_00125578`
  as `ASM_FUNC`.
- `RADTimerRead` (124 bytes) reads the cycle counter. With `CpuGetCount()` of
  RAC3 the C had two differences. It is
  [accepted](#usa-boot-functions-accepted-with-the-rule-of-the-fakematch-mark-23-december-2026)
  with this helper since the same day.
- `DIntr`, `EIntr`, `sbrk`, `DelayThread` and the interrupt and DMA controls read the
  status register with `mfc0`, for which none of the three projects has a helper. They stay listed.

## USA functions that call the reviewed EE helpers (23 December 2026)

Twelve level functions at 182 places (183,576 bytes by placement) and twelve
boot functions (6,832 bytes) are accepted with a helper of
[`ee_helpers.h`](../../src/levels/shared/ee_helpers.h). The
[scope](../gates/boot-match-scope.md) states the rule and [blocker
16](#blocker-16) the measurements. All of them use the command line of the game
with the assembler `r5900-loop6`: 22 are C (`prodg2953`, `-fopt-stack -g
-mno-check-zero-division`), and `LEVEL_01:0x0999B0` and its boot copy
`func_01E79510` are C++ (`prodg2953cxx`, also `-fbyte-bool -fno-exceptions`).
Three of them, the two level functions and the boot function that end a frame
of the main loop, call `CpuSync()` alone.

| Function | Bytes | Placements | Helpers |
| --- | ---: | ---: | --- |
| [`FRONTEND:0x006850`](../../src/levels/frontend/FRONTEND_006850.c) | 788 | 1 | `CpuSync()` |
| [`FRONTEND:0x006B68`](../../src/levels/frontend/FRONTEND_006B68.c) | 768 | 1 | `CpuSync()` and `qpack()` |
| [`LEVEL_01:0x0346E8`](../../src/levels/shared/CORE/Lightweight/LW_Model/LEVEL_01_0346E8.c) | 404 | 20 | `qpack()` |
| [`LEVEL_01:0x08F498`](../../src/levels/01_pokitaru/LEVEL_01_08F498.c) | 2,340 | 20 | `qpack()` |
| [`LEVEL_01:0x0986D8`](../../src/levels/01_pokitaru/ENGINE/draw/LEVEL_01_0986D8.c) | 660 | 15 | `qpack()` |
| [`LEVEL_01:0x098970`](../../src/levels/01_pokitaru/LEVEL_01_098970.c) | 796 | 20 | `qpack()` |
| [`LEVEL_01:0x0999B0`](../../src/levels/01_pokitaru/LEVEL_01_0999B0.cc) | 2,932 | 20 | `qpack()` |
| [`LEVEL_01:0x0A1130`](../../src/levels/01_pokitaru/LEVEL_01_0A1130.c) | 788 | 20 | `CpuSync()` |
| [`LEVEL_01:0x0A1448`](../../src/levels/01_pokitaru/LEVEL_01_0A1448.c) | 768 | 20 | `CpuSync()` and `qpack()` |
| [`LEVEL_01:0x0A1880`](../../src/levels/01_pokitaru/LEVEL_01_0A1880.c) | 228 | 20 | `qpack()` |
| [`LEVEL_01:0x0A1968`](../../src/levels/shared/LEVEL_01_0A1968.c) | 184 | 20 | `qpack()` |
| [`LEVEL_16:0x089258`](../../src/levels/16_multiplayer_01/ENGINE/draw/LEVEL_16_089258.c) | 664 | 5 | `qpack()` |
| [`func_01E782A8`](../../src/boot/func_01E782A8.c) | 660 | boot | `qpack()` |
| [`DRAW_AllocNextMesh`](../../src/boot/DRAW_AllocNextMesh__FPviUiiiPC16DRAW_ExtMaterialUi.c) | 796 | boot | `qpack()` |
| [`func_01E79510`](../../src/boot/func_01E79510.cc) | 2,900 | boot | `qpack()` |
| [`DrawReferencedStripData`](../../src/boot/DrawReferencedStripData__FUiP13WAVY_VERT_PS2.c) | 752 | boot | `qpack()` |
| [`SYSTEM_EndFrame`](../../src/boot/SYSTEM_EndFrame__FbUi.c) | 788 | boot | `CpuSync()` |
| [`SYSTEM_BuildUploadVecs`](../../src/boot/SYSTEM_BuildUploadVecs__FP6QWdataUiP4VEC4Ui.c) | 184 | boot | `qpack()` |
| [`dlib_displist_init`](../../src/boot/dlib_displist_init__FP13DLIB_DISPLISTP6QWdataUi.c) | 108 | boot | `qpack()` |
| [`dlib_init`](../../src/boot/dlib_init__Fv.c) | 52 | boot | `qpack()` |
| [`dlib_displist_send_dma`](../../src/boot/dlib_displist_send_dma__FP13DLIB_DISPLISTi.c) | 380 | boot | `CpuSync()` and `qpack()` |
| [`dlib_displist_clear`](../../src/boot/dlib_displist_clear__FP13DLIB_DISPLIST.c) | 88 | boot | `qpack()` |
| [`dlib_displist_add_call`](../../src/boot/dlib_displist_add_call__FP13DLIB_DISPLISTP6QWdata.c) | 60 | boot | `qpack()` |
| [`dlib_displist_add_ref`](../../src/boot/dlib_displist_add_ref__FP13DLIB_DISPLISTP6QWdatai.c) | 64 | boot | `qpack()` |

**Batches of the draw list.** Six differences settled
[`LEVEL_01:0x0999B0`](../../src/levels/01_pokitaru/LEVEL_01_0999B0.cc) and
[`func_01E79510`](../../src/boot/func_01E79510.cc): the three tables of blend
settings and primitives are `const`, the texture bit is the plain condition
`textured && mapped`, the word with the register names is unsigned, the loop
runs on a copy of the first parameter, a batch whose 2D or 3D pass is switched
off leaves with `continue`, and the display list state is reached through one
pointer. The value 2 is asked twice in one chain of tests; the instructions of
the second question are in the program.

**End of a run.**
[`LEVEL_01:0x0346E8`](../../src/levels/shared/CORE/Lightweight/LW_Model/LEVEL_01_0346E8.c)
writes the end tag in the branch that leaves the inner loop, and stores the
count and advances the index behind the loop. The compiler itself moves the
doubled and the next index in front of the loop. The form with a jump into the
loop had 12 differing words.

**Held at first.** [`LEVEL_01:0x088350`](../../src/levels/01_pokitaru/LEVEL_01_088350.c) (accepted 23 December 2026),
1,596 bytes at 20 places, and its boot copy
[`SKIN_DrawMesh`](../../src/boot/SKIN_DrawMesh__FP14GDE_Header_PS2PUiUiibUiffT4fT4.c) (accepted 23 December 2026),
1,572 bytes, are exact only with a second test of the end flag, `if (done)`,
between the command loop and the last flush. The loop ends only when that flag
is set, and retail holds no instruction of the test, so [blocker
19](matching-blockers.md#blocker-19) refused it. Without the test six words
differ in each: three values of the last flush get other registers. Later the
same day the rule changed, and both are [accepted with a
mark](#usa-level-functions-accepted-with-the-rule-of-the-fakematch-mark-23-december-2026)
at the test.

The measured rule: when every exit of the loop reaches the last flush, the pass
that removes partial redundancies computes the address of `g_cntTag` in front
of the loop. No register is left for it there, so it is loaded again at the
flush, in another register. Retail computes it as a value of the last block, so
its source had a path from the loop around that flush. Of 40 measured forms of
the loop in C and C++, every one without a second test leaves six words or
more.

**A pointer that is set twice.**
[`func_01EC0758`](../../src/boot/func_01EC0758.c), 520 bytes, fills the status
report of a memory card device and calls no helper. Two words differed before.
The accepted source reaches the state word of the port and slot through one
pointer variable, which it sets for the test and sets again for the store. A
variable that dies in two places is left to the global register allocation, so
its register does not block the load of the slot digit in the local one.

**Declaration corrected in an accepted source.**
[`VRAM_SwapFrameBuffers`](../../src/levels/frontend/VRAM_SwapFrameBuffers__Fb.c)
of FRONTEND now has the one parameter that its boot symbol names. Both callers
pass 0; the function does not read it, and its code stays the same.

## USA functions settled by reads and statement macros (23 December 2026)

**Order of three reads.**
[`LEVEL_06:0x1827D0`](../../src/levels/06_challax/LEVEL_06_1827D0.c), 2,224
bytes, writes a flat square for each particle. Four words differed before: two
exchanged pairs, in the cross product with the up vector D_00206D08. The
accepted source reads y, x and z of that vector into variables in front of the
product. As statements of their own the reads can be placed one by one: x is
loaded one instruction earlier, the y and z values of the product then live
equally long, and the y value gets its register first.

**Statement macros.** [`fftoa`](../../src/boot/fftoa.c), 1,468 bytes, writes
each digit of the whole part through two macros of the form `do { ... } while
(0)`, one inside the other and both around real statements. The test for 163
digits leaves them with a `goto`. The end of each group limits what the
scheduler may move, which gives the digit store the order of the game. Both
groups begin in front of the label that the loop jumps back to, so no other
label is aligned. The body ends in front of `0x01ECAC8C`; one zero word
follows, and [`func_01ECAC90`](../../src/boot/func_01ECAC90.c), which
`_vfprintf_r` calls, begins at `0x01ECAC90`.

**One word left at first.** [`func_01EC1AA0`](../../src/boot/func_01EC1AA0.c),
800 bytes, enters the contents of a disc directory in the table of
`cdvdfsBuildFS`. With `unsigned short` link fields it differed from the game in
one word: the constant -1 of these fields is loaded with `ori` then, and with
`addiu` in the game. With signed fields the loop pass joins this constant with
the -1 that the division of the offset by 2048 tests, and 148 words differ. No
plain form keeps the two apart; the function is [accepted with two
marks](#usa-boot-functions-accepted-with-the-rule-of-the-fakematch-mark-23-december-2026).

## USA level functions that nothing calls directly (23 December 2026)

59 functions of the level modules, 502 placements, stood between accepted
bodies without a direct call. They have accepted sources now.

**Entry evidence.** The code of the module forms the address of nearly every
one of them, or a class record holds it: update and draw callbacks that a
particle group registers, comparison functions for `qsort`, frame callbacks of
objects, and entries of class tables. `__register_frame_info_table` is reached
by a jump. Every start is a multiple of 8, follows the return of the function
before it, and no branch or call enters a body. In front of some of them stand
short words that belong to no function: one instruction and its aligning zero
word each. The address that the module uses is the start behind those words.

**Parameters.** A callback gets the parameters that its caller passes, also
when it does not read them: four for a draw callback of a particle group, the
argument that was queued with it for a queued callback, and two float pointers,
a camera number and a data pointer for a camera callback, as the mangled name
of `CAMERA_SetSystemUpdate` says.

**Measurements that apply elsewhere.** (1) `LEVEL_03:0x1A5BF0` needs C++:
variables of two separate blocks share their stack slots there and do not in C.
(2) In `LEVEL_01:0x1B6FB8` a table that nothing writes is declared `const`; the
load of its first key then no longer waits for the store before it, which
settles the registers. (3) In `LEVEL_15:0x123550` the start color of each
channel is read into its own variable before the rate, so that a load ends the
life of its address there. (4) `LEVEL_16:0x1669E0` initializes a matrix, a
union of rows and floats, with braces from the parameter of an inline helper.
(5) In `LEVEL_01:0x05EA38` every path reads the present animation itself, one
of them directly and the others through a getter for an int; the expressions
then differ and the compiler keeps every read. (6) `LEVEL_16:0x17DD68` and its
draw callback at `0x17DDB0` stand in one interval of the candidate inventory;
one source holds both functions, like the one of `LEVEL_16:0x000E20`.

## USA level functions without an accepted source (23 December 2026)

None is left. Every function of the level modules has an accepted source at
every place, apart from the two that are listed as assembly. The functions that
stood here are [accepted
now](#usa-level-functions-accepted-with-the-rule-of-the-fakematch-mark-23-december-2026).

## USA BOOT functions settled by types, unions and traces (23 December 2026)

Ten more boot functions are accepted, 13,456 bytes. Six of them use the command
line of the game, three as C++ and the RAD function with `-fstrict-aliasing`.
`_vfprintf_r` has the route of `_vfiprintf_r`. The two pad functions and the
memory card function use `sdk991111` with the assembler `ee-sdk`, as the
library code around them.

**Source shapes that settled a difference.**

- [`MCPTRANS_UpdateStarStreaks`](../../src/boot/MCPTRANS_UpdateStarStreaks__Fv.cc),
  [`MCPTRANS_Animate`](../../src/boot/MCPTRANS_Animate__Ff.cc) and
  [`RENDEREFFECT_SwirlyEdgeBlur`](../../src/boot/RENDEREFFECT_SwirlyEdgeBlur__Ff.cc)
  are C++. Their vector or matrix is a union of the named members and one
  array, and it is initialized with braces at its declaration. The compiler
  clears a temporary, ends its life with a mark that is no instruction, and
  copies it. The mark takes one place in the first scheduling pass, which
  decides between two registers. The C compiler fills the variable directly;
  every C source stayed at four words.
- [`func_01EA38A8`](../../src/boot/func_01EA38A8.c) and
  [`scePadPortOpen`](../../src/boot/scePadPortOpen.c): one word of the request
  block and one word of the pad slot hold a pointer, not an integer.
  `sdk991111` applies strict aliasing, so the store of a pointer may pass the
  stores of integers.
- [`RAD_IOPRegisterSoundCallback`](../../src/boot/RAD_IOPRegisterSoundCallback.c)
  needs `-fstrict-aliasing`, like the other RAD code that is recorded with it.
  The channel number is unsigned and may be loaded behind the pointer stores.

**Traces of statements that nobody reads.** Four sources use the rule of
[blocker 19](matching-blockers.md#blocker-19). Each comment names the frame
space or the instructions.

- [`BLOOM_BlurHV`](../../src/boot/BLOOM_BlurHV__FP12RenderTargetUi.c) keeps 32
  bytes behind its offset table, from `0x40` to `0x5F` of the frame, that no
  instruction touches. An unused array of eight floats stands for them; its
  name and type are inferred.
- [`_vfprintf_r`](../../src/boot/_vfprintf_r.c) keeps the first 16 bytes of its
  frame free in the same way. It also calls `localeconv` and reads nothing of
  the result.
- [`MCP_FontPrintWindowArea`](../../src/boot/MCP_FontPrintWindowArea__FP20tFontPrintWindowData.c)
  computes the center of the window, narrows it to 16 bits and stores it at the
  start of its frame, and no instruction loads it. The source limits this value
  behind the loop and does not read the result either. The store proves a later
  use, but not its form.
- [`sceMcConvertError`](../../src/boot/sceMcConvertError.c) has five
  instructions at `0x01EC5704` that test for the result -42 and return the
  default code, in front of an equal default. The compiler joins the two unless
  one more test stands between them. The source tests for -43, the next value
  of the series; this value is inferred.

**Declaration corrected in accepted sources.** `sceSifAddCmdHandler` returns
nothing: `func_01EA38A8` is exact only with such a declaration.
`func_01EC2800`, `RAD_IOPStartUp`, `sceFsInit` and `sceSifInitRpc` now declare
it so, and their code stays the same.

## USA BOOT functions without a symbol (23 December 2026)

The boot program holds functions without a symbol behind its named functions.
Those with a clear start were tried with the command lines of their named
neighbours. After boundary, caller, prototype and source review, 238 of them
are accepted, together with 17 named functions whose exact source had no route
before: 255 bodies, 121,880 bytes. The unnamed functions keep the name `func_`
with their address; the role comment of each source describes the behavior.

| Compiler | Assembler | Options besides `-O2 -G0` | Bodies |
| --- | --- | --- | ---: |
| `prodg2953` | `r5900-loop6` | none | 78 |
| `prodg2953` | `r5900-loop6` | `-fopt-stack -g -mno-check-zero-division -fstrict-aliasing` | 53 |
| `sdk991111` | `ee-sdk` | none | 51 |
| `prodg2953` | `r5900-loop6` | `-fopt-stack -g -mno-check-zero-division` | 34 |
| `prodg2953` | `ee-sdk` | `-fopt-stack -g -mno-check-zero-division -fstrict-aliasing` | 8 |
| `sdk991111` | GNU | none | 6 |
| `sdk991111cxx` | GNU | `-fexceptions` | 6 |
| `prodg2953` | GNU | none | 4 |
| `prodg2953` | `ps2eeas` | none | 3 |
| `sdk991111` | `ee-delay-swap` | none | 3 |
| `prodg2953` | `ps2eeas301` | `-fopt-stack -g -mno-check-zero-division -fstrict-aliasing` | 2 |
| `gnu-ee-trial-stack-slots` | `r5900-loop6` | `-g -mno-check-zero-division` | 1 |
| `prodg2953` | `ps2eeas` | `-fopt-stack -g -mno-check-zero-division -fstrict-aliasing` | 1 |
| `prodg2953` | `ps2eeas301` | `-fopt-stack -g -mno-check-zero-division` | 1 |
| `prodg2953` | `r5900-loop6` | `-g -mno-check-zero-division` | 1 |
| `prodg2953cxx` | `r5900-loop6` | `-fopt-stack -fbyte-bool -fno-exceptions -g -mno-check-zero-division` | 1 |
| `sdk-divpad` | `ee-sdk` | `-fno-builtin` | 1 |
| `sdk991111` | `ee-sdk` | `-fexceptions -fsjlj-exceptions` | 1 |

**Entry evidence.** Other functions call 93 of the unnamed bodies directly. The
program itself keeps the address of 140 more: in a table of device operations,
sound callbacks or commands, in a pointer, or as the address that code passes
to a registration function. The [promotion rules](../gates/boot-promotion.md)
describe this evidence. `func_01EC5FD0` is entered by the last jump of
`sceScfGetLocalTimefromRTC` and leaves through a jump to `func_01EC5DB0`, and
`func_01EC5E18` and `func_01EC5ED0` by a jump of a small function without a
frame. A table at `0x01EFF008` and `func_01ED8C30` hold the address of
`func_01ED8BA0`; no path of the function in front of it reaches the words
before that entry.

**Libraries.** The device operations for the hard disk, disc, memory card and
host drivers come from the SN package and use `prodg2953` without
`-fopt-stack`. The Bink and RAD code uses the line of the game with
`-fstrict-aliasing`; 64 bodies are recorded with it, and many are the same
without it. Kernel, SIF, timer and disc library code uses `sdk991111` with the
assembler `ee-sdk`.

**Bodies without a plain return.** 17 bodies end in a jump, a call or an
endless loop, and 8 have a jump out of the function in front of their return.
Each owner names these transfers, and the gate checks that the frame is given
back, that the target is the entry of a function and that nothing else leaves
the body ([promotion rules](../gates/boot-promotion.md)).

**Tools for single bodies.** The six C++ runtime functions share their source
with the level modules and use `sdk991111cxx`; their exception tables and frame
records are compared with the game. `BinkOpen`, `RAD_IOPStartUp` and
`func_01EAE198` need the assembler of ProDG 3.01, and `sceCdRead`,
`func_01ED2220` and `func_01ED2340` the corrected delay slot of
`ee-delay-swap`. [Getting the tools](toolchain.md) describes each.

**Source shapes that settled a difference.**

- [`func_01EC5D28`](../../src/boot/func_01EC5D28.c): `sdk991111` moves the
  product through the low register, which the GNU EE compilers do not. This
  settles the question of 13 December about the low product transfer.
- [`func_01EA8448`](../../src/boot/func_01EA8448.c) tests a flag that holds the
  comparison of the fill value, not the value itself. With a direct test the
  compiler removes the second byte loop, which the game keeps although it never
  runs.
- [`func_01E92FC0`](../../src/boot/func_01E92FC0.c): the angle is one variable
  that is assigned twice. That gives the order of the two constants for the
  radian conversion and the registers.
- [`func_01EA7490`](../../src/boot/func_01EA7490.c): the bit that a macro takes
  and the bits that it looks ahead share one variable, and every merge first
  copies its three list positions.
- [`func_01E790B0`](../../src/boot/func_01E790B0.c): an inline helper returns
  the value of its layer test on the second path. The program has the test
  although both results select view 0.
- [`func_01EB77B8`](../../src/boot/func_01EB77B8.c) and
  [`func_01EC5028`](../../src/boot/func_01EC5028.c): the order of the local
  declarations decides the stack slots and two registers.
- [`func_01EC2708`](../../src/boot/func_01EC2708.c): one store stands in a
  group of statements, `do { ... } while (0)`, which keeps the load of the
  semaphore behind it.
- [`func_01ED4198`](../../src/boot/func_01ED4198.c),
  [`func_01ED4300`](../../src/boot/func_01ED4300.c) and
  [`func_01ED4520`](../../src/boot/func_01ED4520.c): the words behind the head
  of a request packet are a union.

**Names that decide a register.** The compiler orders two equal address
registers by a hash of the symbol names. The original names of these words are
not known, so descriptive names with the address stand in their place:
`yuv_one_row_01FD3AD0` and six more words of the color conversion, and
`rad_packet_01FD3F80` for the packet of the RAD link. With `D_01FD3F80`, four
words of `func_01EAE080` have two registers exchanged.

**Memory that another context writes.** The handler `func_01EB0DB0` completes a
Bink read at interrupt time, so the fields of the reader that it writes are
`volatile` in every reader function. `func_01EBB4D8` and `func_01EBB290` run in
the worker thread of the file layer. They only clear the two request flags of
`sOpControls` and publish the thread ID before they sleep, so another thread
sets them; the structure is `volatile`. The timer number of an alarm and the
lengths of the debug terminal are shared with their interrupt handlers.

**Declarations corrected in accepted sources.** The code of these sources stays the same.

- The accepted callers use the `func_` name of each new body in place of an
  earlier descriptive name, for example `func_01E8CC10` for the inner WAD
  loader and `func_01ED1D80` for the handler of the debug terminal.
- `func_01EAB7E0` and `func_01EABD20` return nothing. The eight `YUV_blit`
  functions and `BinkCopyToBufferRect` now declare them and themselves so.
- `RADCB_allocate_handler`, `RADCB_resume_handler` and
  `RADCB_register_callback` take the arguments that `BinkOpen` passes.
- The memory card functions declare the completion functions `func_01EC3DC0`,
  `func_01EC4198` and `func_01EC45A0` with their real parameters.
- `MCPI_SendProgress__Fii` returns the result of its last call, as
  `func_01E8CC10` and 20 accepted callers expect.
- `RatchetShipExhaust_EmitParticles__FiUiUifff`: `func_01E6F050` shows that the
  argument called scale is the height of the ground, and the field at `0x40`
  the factor for a bounce.

## USA BOOT bodies accepted with the original compiler line (23 December 2026)

Every boot function that has no accepted source and is not listed as assembly
was tried again, first with the command line that reproduces the level code
([measurement](../compiler/compiler-status.md#one-command-line-for-the-level-code-c-and-short-loops-22-december-2026)):
`prodg2953` with `-fopt-stack -g -mno-check-zero-division` and the assembler
`r5900-loop6`. After boundary, caller, prototype and source review, 118 bodies
(110,916 bytes) are accepted. 65 of them use that line, some with one more
option. Sony library code keeps `sdk991111`, and the file, disc and C library
code of the SN package uses `prodg2953` without `-fopt-stack`.

| Compiler | Assembler | Options besides `-O2 -G0` | Bodies |
| --- | --- | --- | ---: |
| `prodg2953` | `r5900-loop6` | `-fopt-stack -g -mno-check-zero-division` | 59 |
| `sdk991111` | `ee-sdk` | none | 11 |
| `prodg2953` | GNU | none | 8 |
| `prodg2953` | `r5900-loop6` | none | 8 |
| `sdk991111` | GNU | none | 6 |
| `prodg2953` | `r5900-loop6` | `-fopt-stack -g -mno-check-zero-division -fstrict-aliasing` | 5 |
| `prodg2953` | `ee-sdk` | `-fopt-stack -g -mno-check-zero-division` | 4 |
| `gnu-ee-trial-divpad` | GNU | none | 3 |
| pinned GNU EE | GNU | `-fstrict-aliasing` | 3 |
| `gnu-ee-trial` | GNU | none | 2 |
| `gnu-ee-trial-stack-slots` | `r5900-loop6` | none | 2 |
| `sdk991111` | GNU | `-fexceptions -fsjlj-exceptions` | 2 |
| `gnu-ee-trial` | GNU | `-fstrict-aliasing` | 1 |
| pinned GNU EE | GNU | none | 1 |
| `prodg2953` | `ee-sdk` | none | 1 |
| `prodg2953cxx` | `r5900-loop6` | `-fopt-stack -fbyte-bool -fno-exceptions -g -mno-check-zero-division` | 1 |
| `sdk991111sync` | GNU | none | 1 |

**One label, several functions.** For 47 bodies the interval up to the next
named label goes on with other code: unnamed functions, or a few words that
nothing reaches. The owner of such a body ends at its return, plus one zero
word when the next entry is aligned. The code after it stays in the assembly
baseline.

**Source shapes that settled a difference.**

- [`BLOOM_Downsample`](../../src/boot/BLOOM_Downsample__FP12RenderTargetT0.c):
  the loop that clears the target is a statement macro, `do { ... } while (0)`
  around the real loop. The loop note that it leaves gives the three constant
  arguments of `SYSTEM_SetAlphaTestMode` the order of the game. The tie breaker
  of 13 December is not needed.
- [`BLOOM_Upsample`](../../src/boot/BLOOM_Upsample__FP12RenderTargetT0Ui.c):
  the step to the next column is a statement macro as well, which keeps the
  decrement behind the calls.
- [`TEXMGR_SetCurrent`](../../src/boot/TEXMGR_SetCurrent__FUi.c) and
  [`TEXMGR_SetActiveTextureFromRenderTarget`](../../src/boot/TEXMGR_SetActiveTextureFromRenderTarget__FP12RenderTargetb.c)
  share one inline helper that fills the five texture registers for a given
  number of mipmap levels. Both pass 0, so its loop disappears, and the cleared
  local for the smaller levels remains in both bodies.
- [`MEMCARD_Init`](../../src/boot/MEMCARD_Init__FP12tMEMCARD_CMD.c): the four
  icon tables are initializers in their declarations. Separate assignments
  change 15 words.
- [`MCPTRANS_Render`](../../src/boot/MCPTRANS_Render__Fv.cc) is C++: the locals
  of separate blocks share stack slots, which the C compiler of the same
  package does not do. It is the first C++ source of the boot.
- [`RENDEREFFECT_DoFilmNoise`](../../src/boot/RENDEREFFECT_DoFilmNoise__Fv.c)
  contains a loop that only counts to 4. The loop is part of the game program,
  and its end value selects the next strand.
- [`MCPFONT_DrawTextureSimpleArea`](../../src/boot/MCPFONT_DrawTextureSimpleArea__FUissssUsUsUsUsUi.c)
  and
  [`UTIL_Draw3DTexturedQuad`](../../src/boot/UTIL_Draw3DTexturedQuad__FP4VEC3P4VEC2T0T1T0T1T0T1Ui.c)
  take arguments on the stack and save quadwords: `gnu-ee-trial-stack-slots`
  reproduces both.
- [`snd_SendIOPCommandNoWait`](../../src/boot/snd_SendIOPCommandNoWait.c),
  [`atexit`](../../src/boot/atexit.c) and
  [`cdvdfsBuildFS`](../../src/boot/cdvdfsBuildFS.c) read a global as a
  structure with one member, so each store to memory is followed by a new load.
- [`sceLseek`](../../src/boot/sceLseek.c),
  [`sceRead`](../../src/boot/sceRead.c),
  [`sceWrite`](../../src/boot/sceWrite.c) and
  [`sceLseek64`](../../src/boot/sceLseek64.c) test the no-wait bit of the file
  mode again at each use.

**Strict aliasing in the RAD library.** 9 bodies of the Bink and RAD code need
`-fstrict-aliasing`. With it, the load of a pointer may pass the store of an
integer. 59 of the 60 bodies of that library accepted before give the same code
with it. The exception is `YUV_init` in the color conversion file, which reads
its table pointers again after each store. The option is recorded for the
bodies that need it.

**Memory that another context writes.** `volatile` is used only with a named
writer. The reply handler of the RAD link at `0x01EAE848` runs at interrupt
time: it sets the ready words, raises `D_01EFC168` while it runs and changes
the requests of its queues. The completion handler of a Bink read at
`0x01EB0DB0` runs there too and updates the counters of the I/O record. The
file server handler `func_01ED4F40` frees the entries of `_sceFs_q`. The I/O
processor writes the status block `gStats` of the sound driver.
`ps2fioCopyFile` and `ps2fioCopyDir` run only in the worker thread that
`asyncInit` creates, and write `sCopyStatus` there.

**Declarations corrected in accepted sources.** The objects of these sources stay unchanged.

- `PAR_Emit__FPiii` returns the address of the first new particle, which the
  exhaust and streak emitters use.
- The empty `RADCB_suspend_callback`, `RADCB_suspend_2_callbacks`,
  `RADCB_unregister_2_callbacks` and `RADCB_register_callback` take the
  arguments that the Bink functions pass.
- `InitTimer`, `MEMCARD_Init`, `LOAD_CHARACTER_SkinGdeFile`,
  `RAD_IOPHardwareVolumes`, `VEC_InverseMat4`, `snDllUnload` and
  `snAllBreaksIn` return a value. Their accepted callers now declare it.
- The last argument of `snd_SendIOPCommandNoWait` is the 64-bit value that the
  driver hands to the callback, as `func_1E92DE8` receives it. Sixteen callers
  and three of their callers declare it so.
- `FastIDCT8x8` and `FastIDCT8x8d` return nothing, like the two transforms that
  they call. `__malloc_unlock` takes the reentrancy record that every caller
  passes.

**Exact C that stays out.**

| Body | Reason |
| --- | --- |
| `sceMcConvertError` | One more test is visible before an equal default, but its value (-43) is a guess. |
| `sceScfGetLocalTimefromRTC` | Ends in a jump to `0x01EC5FD0`, which has no reviewed entry. |
| `sceSifInitCmd` | Leaves through jumps to two different functions. |
| `_hdddrvPowerOffThread`, `sceSifRpcLoop` | Endless loops without a return. |
| `__sjthrow`, `__sjpopnthrow` | Leave through a register jump; the second ends in a call to the first. |
| `BinkOpen`, `RAD_IOPStartUp` | Exact with the assembler of SN ProDG 3.01, which is not pinned here. |
| `__builtin_new`, `__builtin_delete` | Exact with the C++ compiler of the Sony package and `-fexceptions`; neither that compiler nor its exception table has a place in the boot link. |
| `sceCdRead` | Exact once the Sony GNU assembler swaps a branch with the instruction before it. Our build of `append_insn` in `tc-mips.c` tests the hazard flag of that instruction with a logical AND where a bit test is meant. |
| `_vfprintf_r` | Exact only with an unused seven-byte array in its frame. |
| `fftoa` | Exact instructions except one alignment word, and only with `do { ... } while (0)` groups that stand for barriers. |

Later on 23 December all of these were accepted: `fftoa` [with two statement
macros](#usa-functions-settled-by-reads-and-statement-macros-23-december-2026), `sceMcConvertError`
and `_vfprintf_r` [with a comment that names their traces](#usa-boot-functions-settled-by-types-unions-and-traces-23-december-2026),
the others with the [functions without a symbol](#usa-boot-functions-without-a-symbol-23-december-2026).

## USA BOOT bodies accepted from the retained sources (21 December 2026)

A comparison of every retained boot source over the pinned boot compilers and
assembler choices, limited to the length of each compiled body, found bodies
that earlier comparisons had reported as inexact. Those had also compared the
code that follows the body in its search interval. After boundary, caller,
prototype and source review, 98 bodies (28,688 bytes) are accepted. Their
sources are in `src/boot/`, except the palette lookup `0x01E81690`, which uses
the accepted shared level source. Fourteen of the 98 were already linked as
provisional witnesses. The complete
boot gate with the pinned tools links them all and reproduces the
856,120-byte ELF.

Compiler and assembler choices used by these 98 bodies:

| Compiler | Assembler | Options besides `-O2 -G0` | Bodies |
| --- | --- | --- | ---: |
| pinned GNU EE | GNU | none | 43 |
| `sdk991111` | GNU | none | 22 |
| `gnu-ee-trial` | GNU | none | 6 |
| `gnu-ee-trial-divpad` | GNU | none | 4 |
| pinned GNU EE | GNU | `-mno-check-zero-division` | 4 |
| pinned GNU EE | Ps2EeAs | none | 3 |
| `prodg2953` | GNU | none | 3 |
| `gnu-ee-trial-divpad` | Ps2EeAs | none | 2 |
| `sdk991111` | GNU | `-fexceptions -fsjlj-exceptions` | 2 |
| `sdk991111sq` | GNU | `-fno-gcse` | 2 |
| `gnu-ee-trial` | Ps2EeAs | `-mno-check-zero-division` | 1 |
| pinned GNU EE | GNU | `-fexceptions -fsjlj-exceptions` | 1 |
| pinned GNU EE | GNU | `-fno-builtin` | 1 |
| `prodg2953` | `span5` | none | 1 |
| `sdk991111` | `ee-sdk` | none | 1 |
| `sdk991111sq` | GNU | none | 1 |
| `sdk991111sq` | GNU | `-fexceptions -fsjlj-exceptions` | 1 |

**Source shapes that settled a difference.**

- [`init_mix_info`](../../src/boot/init_mix_info.c): the choice between one and
  two samples goes through a small inline predicate that returns 1 or 0. This
  gives the comparison and the registers of the retail code with the pinned
  compiler. The comparison and allocation experiments of 12 December are not
  needed for this body.
- [`func_1E8FD40`](../../src/boot/func_1E8FD40.c): the loop that chains the heap
  nodes counts from 1 and fills the link of the previous node. The same loop
  counted from 0 sets its two cursors in the opposite order. The body writes the
  last link one node past its 0x400-byte allocation, as retail does.
- [`func_01EBEC30`](../../src/boot/func_01EBEC30.c): a plain `while` loop reads
  the character from the path each time. A local copy of the character changes
  two registers and the kind of the closing branch.
- [`func_01E62780`](../../src/boot/func_01E62780.c): the parameter itself is
  limited, after the state pointer has been read.
- [`func_01E66D50`](../../src/boot/func_01E66D50.c): the display list is
  addressed through byte offsets, as in the accepted
  [`SYSTEM_SetBloomWrite`](../../src/boot/SYSTEM_SetBloomWrite__Fb.c). Structure
  members let the compiler move a list load above the store to the fade level.
  With this form the fade level is the scalar `int` that the accepted
  [`func_01E66B28`](../../src/boot/func_01E66B28.c) stores, which removes the
  reason given on 12 December for holding the body.
- [`sceKernelGetSystemTimeWide`](../../src/boot/sceKernelGetSystemTimeWide__Fv.c):
  plain `double` arithmetic is exact with Ps2EeAs, so the constants no longer
  need to be written as bit patterns.
- [`snd_StreamSafeCdSync`](../../src/boot/snd_StreamSafeCdSync.c) does not need
  the `volatile` of its retained form.
- [`RAD_IOPQueueAsyncReadAtTop`](../../src/boot/RAD_IOPQueueAsyncReadAtTop.c)
  does need it: without `volatile` on the request fields 19 words differ. The
  reply handler, which runs at interrupt time, writes these fields.

**Exception option without a frame table.** `-fexceptions` keeps the block
layout of `__cp_pop_exception`, `func_1E97760`, `func_01EB9E70` and
`asyncCmdSync`, but the compiler then also writes a frame table into `.data`.
The boot link takes all data from the retail file, so such an object cannot
join it. `-fsjlj-exceptions` selects the setjmp model of the same compiler. The
four bodies keep the same code and the objects hold no data.

**Division padding with Ps2EeAs.** `MCPTRANS_UpdateCamera` and
`SpiralSphere_Start` need `gnu-ee-trial-divpad` for the padding before a
division, and Ps2EeAs because it leaves out the hazard padding that the GNU
assembler adds before a label. Both tools were already pinned for the boot.
Neither reproduces these bodies alone.

**Declarations corrected in accepted sources.** The objects stay unchanged.

- `DRAW_EndUpdate__Fv` declares the current material `unsigned int`, like
  `DRAW_BeginUpdate__Fv`, which resets it to all ones.
- `sceDread` has two parameters. Its body never read the third, and its caller
  `func_01EC1188` does not pass one.
- `sceSifExitCmd` returns nothing. An `int` result changes the registers of
  `sceSifExitRpc`.

**Bodies that stay retained.**

| Body | Result | Reason or next test |
| --- | --- | --- |
| [`HIT_fread`](../../src/boot/HIT_fread__FPvUiUiPi.c) (accepted 23 December 2026) | exact, linked | Settled two days later: see [the review of 23 December](#usa-boot-bodies-accepted-with-the-original-compiler-line-23-december-2026). |
| [`__sjpopnthrow`](../../src/boot/__sjpopnthrow.c) (accepted 23 December 2026) | exact, linked | Ends in a call to `__sjthrow`, which has no verified path to the exit service. |
| [`__sjthrow`](../../src/boot/__sjthrow.c) (accepted 23 December 2026) | exact | Leaves through a register jump. |
| [`sceScfGetLocalTimefromRTC`](../../src/boot/sceScfGetLocalTimefromRTC.c) (accepted 23 December 2026) | exact | Ends in a jump to `0x01EC5FD0`, which has no reviewed entry. |
| [`sceSifInitCmd`](../../src/boot/sceSifInitCmd.c) (accepted 23 December 2026) | exact | Leaves through jumps to two different functions. |
| [`_hdddrvPowerOffThread`](../../src/boot/_hdddrvPowerOffThread.c) (accepted 23 December 2026) | exact on `sdk991111sq` with `span5b` | Endless loop without a return. |
| [`func_01EA38A8`](../../src/boot/func_01EA38A8.c) (accepted 23 December 2026) | 3 of 61 words on `sdk991111` | A handler registration without a result settles two words. About 700 orders, views and helper forms leave the store of word 4 too late. Settled by a pointer member ([types, unions and traces](#usa-boot-functions-settled-by-types-unions-and-traces-23-december-2026)). |
| [`BLOOM_Downsample`](../../src/boot/BLOOM_Downsample__FP12RenderTargetT0.c) (accepted 23 December 2026) | 3 of 161 words | 88 more forms of the constant arguments change nothing. Settled by a statement macro ([23 December](#usa-boot-bodies-accepted-with-the-original-compiler-line-23-december-2026)). |
| [`MCPTRANS_UpdateStarStreaks`](../../src/boot/MCPTRANS_UpdateStarStreaks__Fv.cc) (accepted 23 December 2026) | 4 of 67 words | 560 combinations of copy helpers, copies and conditions change nothing. Settled by a C++ union with braces ([types, unions and traces](#usa-boot-functions-settled-by-types-unions-and-traces-23-december-2026)). |
| [`RAD_IOPQueueAsyncOpenFile`](../../src/boot/RAD_IOPQueueAsyncOpenFile.c) (accepted 23 December 2026) | 5 of 35 words | About 1,500 orders and qualifiers. Four words are possible, but only with another store order than retail. Settled by `-fstrict-aliasing` ([23 December](#usa-boot-bodies-accepted-with-the-original-compiler-line-23-december-2026)). |
| [`func_01EC5D28`](../../src/boot/func_01EC5D28.c) (accepted 23 December 2026) | 28 of 32 bytes | 220 forms never move the product through the low register. Settled by `sdk991111` ([functions without a symbol](#usa-boot-functions-without-a-symbol-23-december-2026)). |
| [`func_01ED2220`](../../src/boot/func_01ED2220.c) (accepted 23 December 2026) | 3 of 14 words | Retail puts the transmit store in the return delay slot. A `volatile` store stays out of it and a plain store loses the address register. |

The leading empty instruction of `snNotifyDebugger`, `snAllBreaksOut` and
`snAllBreaksIn` has no C form. They look like assembly hooks for the
debugger. The [assembly table](../../config/handwritten_asm.tsv) does not take
them: they hold no instruction of its classes ([review of 23 December](#original-assembly-behind-accepted-bodies-23-december-2026)).
Since 23 December 2026 all three are C [with a mark](#usa-boot-functions-accepted-with-the-rule-of-the-fakematch-mark-23-december-2026) at that instruction.

## USA shared 184-byte candidates (13 December 2026)

The [shape catalogue](../../config/levels/shape_units.tsv) counts 20 modules
for `FRONTEND_01D348` and 19 for `LEVEL_01_0A1968`. Checking the identical
module copy omitted from that denominator gives 21 and 20 sites respectively.
The two candidates have different ownership evidence.

At `FRONTEND.REL + 0x01D348`, the configuration block is case 7 of a
ten-entry switch. The dispatch at `0x01D154` uses the table at `0x109590`.
All 21 sites have the same table index, two branches leaving the block
at relative destinations +0x1F4 and +0x1F8, and no return inside it.
Review the enclosing routine from the stack allocation at `0x01CFB8`
through the return and delay slot ending at `0x01D5A0` before attempting
the switch. The 184-byte block cannot stand alone.

All 20 numbered level copies of `SYSTEM_BuildUploadVecs` have identical
bytes and closed control flow. At `LEVEL_01.REL + 0x0A1968`, the rebuilt
pinned, `gnu-ee-trial` and `sdk991111` front ends reject direct conversion
of the computed DMA tag to an unsigned TImode value at `-O2 -G0`.
With GNU `as` and the SN linker, the [two-half union](../../nonmatching/levels/alternatives/LEVEL_01_0A1968_tag_union.c)
produces 176, 176 and 180 bytes respectively. Zeroing the quadword and
setting its low word through a union gives 168, 168 and 172 bytes. Both
forms stage the tag in memory and differ from byte zero. Keep the
[four-argument attempt](../../nonmatching/levels/alternatives/LEVEL_01_0A1968_call_roles.c)
as the better word comparison (43 of 46 positions differ). Reopen with
independent evidence for register construction of a computed quadword.

## USA BOOT low product transfer (13 December 2026)

The retained [`func_01EC5D28`](../../src/boot/func_01EC5D28.c) (accepted 23 December 2026)
subtracts six times the upper nibble from a packed byte. On `f807e8781`,
the rebuilt `gnu-ee-trial` compiler with `-O2 -G0`, GNU `as` and the SN
linker gives 28 of the required 32 bytes in length. Five word positions
differ starting at +0x0C. The multiplication writes a general register
directly, while the reference transfers the low product separately.

In a private diagnostic build of the same GNU EE sources, the R5900
32-bit multiply expander selected the existing `mulsi3_internal` pattern
in place of `mulsi3_mult3_r5900`. The unchanged C then linked exactly over
all 32 bytes. A four-object replay with the three SQRT witnesses below
reproduced the 809,872-byte load image and the complete 856,120-byte ELF.

The ordinary rebuild reproduced all 23 accepted BOOT object hashes tested
on this route. The experiment changed three of them, the Clank and
Skyboard exhaust emitters and `SND_PlayATRAC`. Separate SN links also
moved [`CAMERA_Update`](../../src/boot/CAMERA_Update__Fv.c) (accepted 21 December 2026) from zero
to 62 differing words and [`HIT_fread`](../../src/boot/HIT_fread__FPvUiUiPi.c) (accepted 23 December 2026)
from zero to 33 with its additional `-mno-check-zero-division` flag.
Keep the ordinary profile. Seek independent evidence for when the compiler
selects the low product transfer before proposing a new route.
On 23 December 2026 `sdk991111` with the assembler `ee-sdk`, the route of the
Sony library code around this function, gave the exact body without any change
([functions without a symbol](#usa-boot-functions-without-a-symbol-23-december-2026)).

## USA BOOT SQRT integration checks (13 December 2026)

On `6e3843017`, the retained [camera](../../src/boot/CAMERA_SetFovX__Ff.c) (accepted 23 December 2026)
and [vector](../../src/boot/VEC_AngleBetweenVectors__FPC4VEC3T0b.c) (accepted 23 December 2026)
sources reproduced their diagnostic object hashes with the SQRT-only driver
at `-O2 -G0`. Substituting ordinary divpad failed the compiler identity check.
Using `-O1 -G0` failed both object comparisons. Two direct BOOT calls target
the camera entry and one targets the vector entry. No external direct branch
enters either body after its start. None of the 21 USA modules imports either
name. Indirect calls and the original C++ types remain open.

A separate rebuild of the existing 1,178 BOOT objects matched 1,160 recorded
object hashes. All 18 exceptions used Ps2EeAs. For each, the primary digest
was reproduced by varying only one or two bytes in the second external symbol
record of non-loadable `.mdebug` during hashing. The objects were unchanged.
Review these host variants independently and rerun with pinned tools before
considering either SQRT witness for promotion.

## USA BOOT repeated arguments (13 December 2026)

At `0x01E7D6D8`, the retained [`BLOOM_Downsample`](../../src/boot/BLOOM_Downsample__FP12RenderTargetT0.c) (accepted 23 December 2026)
differs in three words on `gnu-ee-trial` with `-O2 -G0`, GNU `as` and the SN
linker. The three constant arguments of `SYSTEM_SetAlphaTestMode` tie in
the post-reload scheduler. The first argument is set to the same constant
again for `SYSTEM_SetBlendEnabled`.

The explicit [diagnostic build](../../tools/compiler/build_gnu_ee.sh)
`gnu-ee-trial-repeated-argument` adds [one tie breaker](../../tools/compiler/patches/0058-rac5-repeated-argument.patch)
before original instruction order. It defers a nonzero constant argument when
an explicit output dependency repeats that assignment after a dependent call.
The unchanged C links exactly over 644 bytes, excluding four alignment bytes.

Ranking by dependent call count alone also matched the target but changed
the accepted objects for `main` and `VEC_MakeMatFromYawPitchRoll`. Deferring
all repeated constants preserved those objects but broke the exact
`MCPTRANS_DREAM_Render` and `MCPTRANS_SHRINK_Render` witnesses. Both first
differed at +0x12C with two words swapped around `StencilOp`. Excluding
copies of the zero register preserves both witnesses and the palette
update. All 23 accepted BOOT objects tested on `gnu-ee-trial` retain their
recorded hashes. The target, both transition controls and the three
square-root witnesses below reproduced the complete 856,120-byte USA
BOOT ELF with 4,344 bytes from six C functions.

A separate `-O2 -G0` screen changed seven of 284 retained objects. In
isolated SN links, differing word counts fell from 3 to 0 for the target
and 276 to 275 for `MCPTRANS_Init`. They rose from 30 to 33 for `DRAW_PostInit`,
246 to 249 for `RENDEREFFECT_Vignette` and 39 to 41 for `func_01E79380`.
`TEXMGR_LoadTextureFromMemory` stayed at 332. `SYSTEM_EndFrame` requires
a sync intrinsic unavailable on this route. Keep the existing profiles
and seek a second independent exact case before considering qualification.
The diagnostic remains outside default builds and gate profiles
([PR #492](https://github.com/OpenRAC/rac5-sm-decomp/pull/492)).

## USA BOOT unsigned selection ([01](#blocker-01), 12 December 2026)

The retained [`init_mix_info`](../../src/boot/init_mix_info.c) (accepted 21 December 2026) at
`0x01EBACE0` selects the sample size from the channel count. On the rebuilt
`gnu-ee-trial` compiler with `-O2 -G0 -mno-check-zero-division`, GNU
`as` and an isolated SN link, two of 66 words differ from +0x18.
The compiler expands the first selection as an unsigned greater-than
comparison against one. Changing the less-than-or-equal expansion leaves
both differences in place.

An experimental GCC build expresses unsigned greater-than as the inverse
of a less-than comparison with the successor when the bound is between
0 and 32766 inclusive. This recovers the comparison but swaps the two
temporaries, giving three differing words from +0x06. The comparison
result and a constant loaded immediately before the conditional move
each have two references and die together. Giving the comparison result
priority over that constant in local allocation reproduces all 264 bytes
with the C source unchanged.

The combined experiment preserves all 23 accepted USA BOOT object hashes
on the ordinary trial route. The linked symbol has the expected address
and size alongside the three square-root witnesses in a complete replay.
The load image and all 856,120 ELF bytes match. This remains a private
compiler experiment. Check other unsigned bounds and competing live
ranges independently before proposing a profile.

## USA BOOT scheduling around calls ([02](#blocker-02), 12 December 2026)

The retained [`BLOOM_Upsample`](../../src/boot/BLOOM_Upsample__FP12RenderTargetT0Ui.c) (accepted 23 December 2026)
at `0x01E7D960` has the same 111 words with the same multiplicities after
the SN link on `gnu-ee-trial`, GNU `as` and `-O2 -G0 -mno-check-zero-division`.
Two moves account for 41 unequal positions. The initial argument clear
appears at +0x2C instead of +0x30 and the column decrement at +0x54
instead of +0xEC. Two independent GCC scheduler experiments leave the C
source unchanged.

| Scheduling change | Differing words | First differing byte |
|---|---:|---:|
| Neither | 41 | +0x2C |
| Keep in-place decrements after the preceding call before reload | 2 | +0x2C |
| Raise the minimum scheduling cost of clearing a saved argument to two after reload | 39 | +0x54 |
| Both | 0 | Exact |

The first experiment extends the last-call dependency in `sched_analyze_1`
to a pseudo-register updated by adding a negative constant to itself.
The second changes the ready time in `schedule_insn` for an anti-dependency
from saving an argument in a callee-saved register to clearing that argument.
This models scheduling order only. The retail hardware latency is unknown.

With both changes the linked symbol covers 444 bytes. Four zero alignment
bytes follow. A complete USA BOOT replay with the three square-root
witnesses below reproduces the load image and all 856,120 ELF bytes.
All 23 accepted BOOT sources using `gnu-ee-trial` at `78d5e694b` retain
their object hashes in a paired local rebuild. Seek independent positive
examples of each dependency before qualifying a compiler profile.

**Counterexample on the retained BOOT sources.** A paired comparison on
the 284 top-level C files in `nonmatching/boot` at
[4f3fb0bde](https://github.com/Linkinito/rac5-sm-decomp/commit/4f3fb0bde)
used `-O2 -G0` throughout and repeated 69 sources with a previously
measured option set. Of 353 comparisons, 344 produced identical assembly
and nine changed, across six sources including `BLOOM_Upsample`.
The 336-byte [palette update](../../src/boot/TEXMGR_SetColorIndexWithColorTo__FP13SceGimPictureUiUiP29tTEXMGR_ALPHA_COLOR_TOLERANCE.c) (accepted 21 December 2026)
at `0x01E7C6D0` links exactly on the ordinary trial compiler. The argument
reuse change alone or together with the counter change introduces two
differing words starting at +0x24 in an isolated SN link.

The other four changed sources are `RENDEREFFECT_Bloom`,
`RENDEREFFECT_HDR`, `func_01ED8F68` and `scePadPortOpen`. None improves
its count of equal word positions at the default flags. In particular,
the two render passes already have differences before their decrement.
Revisit their loop setup and call dependencies separately. Preserve the
ordinary compiler for the palette update.

## USA BOOT square-root padding ([09](#blocker-09), 12 December 2026)

To reproduce the diagnostic compiler from the public GNU EE sources, run
`bash tools/compiler/build_gnu_ee.sh build/toolchain gnu-ee-trial-divpad-sqrt-only`.
The [patch](../../tools/compiler/patches/0057-rac5-divpad-sqrt-only.patch)
keeps the divpad delay-slot constraints and restricts the two-word padding
pass to single-precision square roots. The build requires an explicit
selector and reports its compiler hash. Gate profiles remain unchanged.

On the USA sources at `78d5e694b`, the retained
[`CAMERA_SetFovX`](../../src/boot/CAMERA_SetFovX__Ff.c) (accepted 23 December 2026) (280 bytes)
and [`VEC_AngleBetweenVectors`](../../src/boot/VEC_AngleBetweenVectors__FPC4VEC3T0b.c) (accepted 23 December 2026)
(316 bytes) link exactly with `-O2 -G0`, GNU `as` and the SN linker.
With the accepted `MCPTRANS_Fade_Init` control (436 bytes), all three
compiled symbols have the expected addresses and sizes in the linked BOOT.
The load image and all 856,120 bytes of the repacked ELF match.

The same compiler emits 132 bytes for `DISPLAY_CalcFovX` against a 140-byte
body. Recompiling the nine accepted BOOT sources on `gnu-ee-trial-divpad`
with their recorded flags changes seven objects. Only `func_01EBA0E0` and
`radfsqrt` keep identical objects. Preserve the existing compiler for those
accepted sources and qualify the two retained witnesses separately.

## USA BOOT and REL blocker audit (10 December 2026)

The measurements use USA v1.00 (`SCUS_976.15`), with the retail input
hashes checked against upstream revision `0ac95596a`. They use local GNU EE
builds and the SN linker. Full byte comparisons below establish local
evidence. Qualification and promotion require the configured gate.

- **Nested short loops ([02](#blocker-02), [17](#blocker-17)).** The retained
  cursor-copy source from
  [PR #471](https://github.com/OpenRAC/rac5-sm-decomp/pull/471) reproduces
  all 216 bytes of `SIG_CalcCaseInsensitiveSignature` when the rebuilt
  default compiler counts each padding word at insertion in
  `mips_r5900_pad_loops`. The control build emits 224 bytes and differs
  from `+0x14`. Both short-loop branch paths now advance the running
  instruction count, with the six-word floor unchanged. The two builds
  emit identical assembly for all 764 accepted default-route BOOT sources.
  The same result holds for all 1,576 accepted default-route REL sources
  selected by two or more `for` or `while` constructs in the C text.
  The three accepted FOG and font controls and the 96-byte transition-bank
  control also link exactly in both builds. SIG has a closed 216-byte
  return extent and supplies its function symbol in the combined complete
  BOOT replay below. Review a per-source selector before qualification.
- **Scheduling around calls ([02](#blocker-02)).** The 444-byte
  `BLOOM_Upsample` witness from the PR #471 investigation links on
  `gnu-ee-trial`, Ps2EeAs and `-mno-check-zero-division` with two word
  moves relative to retail. Disabling interblock scheduling leaves both
  moves unchanged. Disabling the first scheduler or both schedulers emits
  a 432-byte body with many other differences. Disabling only the second
  scheduler keeps the extent and introduces further differences.
  Investigate local scheduling dependencies around the crossed calls and
  the initial argument clear with independent controls.
- **Callee-save width ([03](#blocker-03)).** The retained
  `MCPFONT_DrawTextureSimpleArea` source has a closed 244-byte body and one
  following alignment word. In the archived GNU EE trial, enabling the
  TImode stack anchor and TImode saves for `s0` through `s7` and `fp`
  changes the isolated link from 24 differing words at entry to an exact
  body with GNU `as` and Ps2EeAs. It also reproduces the body in the
  complete BOOT. Every one of the 23 accepted `gnu-ee-trial` BOOT sources
  emits different assembly when the same switch is enabled. Qualify an
  explicit per-source selector for the font witness.
- **Store order and reloads ([04](#blocker-04), [05](#blocker-05)).**
  The `YUV_init` witness from
  [PR #471](https://github.com/OpenRAC/rac5-sm-decomp/pull/471) reproduces
  the 1,544-byte body. Splitting the assembler-name declarations and naming
  their structure types passes the C source policy before and after
  preprocessing. Representing the six eight-byte channel slots as an actual
  array and using a single typed declaration for each table pointer preserves
  the same object. The three changes were measured separately with
  `gnu-ee-trial`, `-O2 -G0` and GNU `as`. The table pointer holders still
  induce the measured reloads across stores.
- **Floating-point padding ([09](#blocker-09)).** A combined replay links
  the revised `YUV_init`, the corrected SIG witness, the quadword-save font
  routine, `CAMERA_SetFovX` (280 bytes),
  `VEC_AngleBetweenVectors` (316 bytes) and the accepted
  `MCPTRANS_Fade_Init` control (436 bytes). The three floating-point bodies
  use the experimental SQRT-only compiler and GNU `as`. The linked symbols
  have the reviewed addresses and extents, and the complete 856,120-byte
  BOOT ELF matches. `DISPLAY_CalcFovX` remains a negative control for the
  SQRT-only route. Three measured REL near misses have one zero word
  between `add.s` and its dependent `sqrt.s`. The BOOT text scan finds
  nine dependent `add.s` sites with no intervening word and seven with
  two. The producer alone leaves multiple observed spacings. A one-word
  REL trial should keep the existing BOOT routes and compare the RTL
  scheduling context at each placement.
- **Local bindings ([11](#blocker-11), [13](#blocker-13), [15](#blocker-15)).**
  Recompiling the accepted 732-byte `FRONTEND_00FC88` loader with its
  configured `pinned` compiler route and Ps2EeAs reproduces its control
  placement. Its object carries one full data-address constraint and two
  low-half constraints for the same flag. The addends are zero for that
  flag. GNU `as` instead emits a longer control object and shifts the two
  low-half relocation sites into different retail instructions. Using the
  configured assembler yields one base per symbol. With these bindings and the
  named `memset` import check, an independent SN link matches all twenty
  732-byte level copies. Substituting the linked intervals preserves each
  complete module. Every local checksum call resolves to the corresponding
  catalogued `SIG_CalcSignature` placement. The existing resolver agrees
  with all 20 proposed call bindings and 40 proposed data bindings.
  The 21 independent accepted data controls were recompiled and linked
  exactly under their recorded routes. On 11 December 2026 the source moved
  to `src/levels/shared/` with these bindings. A targeted run of the
  unchanged level gate on master `c0d67ebf7` links the 21 placements and the
  42 control placements exactly and keeps all 21 complete modules identical
  to retail. It used unpinned local tools; the pinned gate still qualifies
  the copies.
- **Quadword zero materialization ([16](#blocker-16)).** Two builds of
  `gnu-ee-trial` differ only in the call to the TI-zero folding pass after
  reload. With `-O2 -G0`, removing that fold restores the register zero and
  increases `SYSTEM_UploadMatrix` from 304 to 308 bytes, reducing the SN-linked
  difference from 60 words to 37 (first at `+0x24`). Representing the display
  list addresses as integer fields gives the same object on both builds.
  `FlushTexTransform` reaches its 184-byte extent, improving from 35 to
  13 differing words (first at `+0x1C`) on the experimental GNU route. Its
  accepted ProDG route remains the reference. The 52-byte display-list copy
  and 436-byte Fade control keep their GNU-assembled object hashes and exact
  links. In a later trial on the same no-fold build, giving the second
  packet its own display-list pointer, instead of reusing the first
  packet's, reduces the difference to two words: the pointer used for the
  zero store is in `a0` where retail uses `v1`. A local pointer, a zero
  local, inline packet helpers, statement and declaration reorders, and
  reusing other locals leave that word or add differences.
- **Computed DMA tags ([16](#blocker-16)).** The 60-byte
  `dlib_displist_add_call` builds the low 64 bits in scalar operations and
  stores the full quadword at `+0x24`. The destination register's incoming
  upper half survives the sequence. Four direct BOOT calls and 165 named
  calls in twenty REL modules reach this export. The retained C writes zero
  to the upper half, so a compiler change that only packs the two halves
  cannot resolve the incoming-state dependency. Check the incoming upper
  half on representative BOOT and REL callers as well as downstream tag
  reads. The earlier `send_dma` analysis establishes a distinct upper-half
  dependency and an additional channel-control input.
- **Sound debug breaks ([16](#blocker-16)).** All five BOOT sites encode
  break code 1, followed by a zero word and a fall-through into an
  existing call. GNU `as` and Ps2EeAs produce that code from either
  accepted assembler spelling in a synthetic encoding test. GCC 2.9
  inserts an RTL barrier after `__builtin_trap`, which would discard
  normal fall-through along that path. The next compiler trial needs a
  side-effecting debug-break primitive that permits resumption. A GNU
  EE prototype emits one code-1 break in a synthetic conditional guard
  and retains its following call. The division control has identical
  assembly between the control and prototype compilers. A follow-up trial
  on the five retail bodies found that each `break` is followed by its own
  `nop` and never sits in a branch delay slot. With the prototype pattern
  emitting `break 1` and `nop` as one two-word instruction, plain C
  (`if (g_SoundCtrl.state != 2) __builtin_rac5_debug_break();` followed by
  the ordinary call) reproduces all five bodies: `SND_LevelInit` (56 bytes),
  `SND_MCPShutdown` and `SND_LevelShutdown` (72 each), `SND_MCPUpdate` and
  `SND_LevelUpdate` (56 each), with Ps2EeAs supplying the trailing alignment
  word. With GNU `as` the bodies match and only that word is missing. The
  sources pass the C source policy, and 297 accepted BOOT sources emit
  identical assembly with the pinned and prototype compilers. The
  maintainer accepted the builtin route on 11 December 2026
  ([#479](https://github.com/OpenRAC/rac5-sm-decomp/pull/479)): the five
  sources moved to `src/boot/` under `gnu-ee-trial-debug-break` with
  Ps2EeAs, and the complete boot gate links them exactly.

## USA level near-miss source shapes (9–10 December 2026)

An exhaustive option sweep over the retained USA level attempts (962
placements) left 55 bodies within eight words of retail. C-shape passes on
those bodies matched 23 of them exactly, with no inline assembly or register
binding ([#475](https://github.com/OpenRAC/rac5-sm-decomp/pull/475),
[#476](https://github.com/OpenRAC/rac5-sm-decomp/pull/476),
[#477](https://github.com/OpenRAC/rac5-sm-decomp/pull/477)). Twenty of them
also cover 187 copies in other modules
([#478](https://github.com/OpenRAC/rac5-sm-decomp/pull/478)). The checks used
the unchanged level gate on unpinned local tools.

- **Callee return type ([01](#blocker-01)).** A `v0`/`v1` swap right after a
  call came from a callee declared `void`. Declaring it `int` keeps the
  ignored result live and gives retail's register. Four bodies:
  `FRONTEND_021730`, `LEVEL_01_0AFC70`, `LEVEL_01_0B23A0`, and
  `LEVEL_04_1711F8` through a function pointer. In `LEVEL_01_0AFC70` the
  callee's accepted C is `void`, but its body ends with another call, so
  `v0` is live on return.
- **Constant globals ([05](#blocker-05)).** Two adjacent global loads or
  address constants in the wrong order were fixed by declaring one global
  `extern const`: `LEVEL_16_12FEB0`, `LEVEL_01_0534C8`, `LEVEL_16_04BF10`,
  `LEVEL_10_1AA218`, `LEVEL_16_12B570`, `LEVEL_16_143020`.
- **Array globals ([05](#blocker-05)).** GCC 2.95 assumes that a plain global
  variable never aliases a field reached through a structure pointer, so it
  moves the global access across the structure store or load. Declaring the
  global as an array and reading `[0]` keeps the dependence and the retail
  order: `LEVEL_01_0891D8`, `LEVEL_05_1997E0`, `LEVEL_16_143020`.
- **Parameter order ([03](#blocker-03)).** With mixed `float` and `int`
  parameters, the position of the `float` parameters in the list leaves every
  register unchanged and only reorders the prologue copies:
  `LEVEL_01_0DBFF0`.
- **Calls in nested conditions ([02](#blocker-02)).** A `jal` delay slot
  left empty, with a branch offset two words off, came from a final call
  inside an inner `if`. Moving the call out of the inner `if` fixed
  `LEVEL_01_19CC90` and `LEVEL_16_16CCD8`. A pointer argument that landed in
  a branch delay slot was fixed by assigning it to its own local before the
  guarding `if` (`LEVEL_01_18BBD8`).
- **Allocation priority ([01](#blocker-01)).** A small `static` inline
  helper changed which value stays in a saved register (`LEVEL_01_01C230`,
  `LEVEL_01_01C818`) or which constant gets which FP register
  (`LEVEL_15_1370A0`). A `float one = 1.0f` local, with the reciprocal stored
  back into the length variable, fixed two normalizations
  (`LEVEL_01_02A8E8`, `LEVEL_08_18D600`). An offset computed into a local
  between two loads fixed an entry scheduling tie (`LEVEL_01_08C320`).
- **Assembler ([15](#blocker-15)).** `LEVEL_01_0534C8` and `LEVEL_16_04BF10`
  were one branch offset away on GNU `as`. Ps2EeAs gives the retail offset
  and the trailing alignment word that the gate accepts as body padding.
- **Kept branches ([10](#blocker-10)).** `LEVEL_02_1B4A28`, `LEVEL_02_1B6E58`
  and `LEVEL_02_1B7200` keep a real branch in retail where every tested form
  (`if`/`else`, ternary, `switch`, early return, `goto`, a constant local,
  narrower or unsigned types, the conditional in the call argument) converts
  to `movn`/`movz` on the swept routes, including SDK 1999, pinned and
  block-move. Retail uses `movn` and `movz` later in `LEVEL_02_1B4A28`, so the
  original compiler had the conversion. In GCC 2.95 the conversion is made in
  `jump.c` before reload, only when the insn after the branch is the whole
  `if` body and sets a register. A dead statement inside the body, such as
  clearing the tested value (`if (r == 10) { mode = 10; r = 0; }`), keeps two
  insns through those passes; flow deletes it and all three bodies link
  exactly in local pinned replay. Where the tested value is used later,
  clearing another dead local has the same effect. The proposal,
  [#481](https://github.com/OpenRAC/rac5-sm-decomp/pull/481), was closed
  without merge on 11 December 2026 by maintainer decision: the dead
  statement changes nothing at run time and only steers GCC's jump passes,
  which working rule 6 excludes. The three bodies stay retained near misses
  without credit under blocker 10. Reopen with a source form that keeps the
  real branch without a dead statement. Settled on 22 December 2026: a small
  inline helper chooses the state and passes or returns it as
  `unsigned char`. That keeps the branch where an `int` local becomes a
  conditional move, and no dead statement is needed. The three bodies are
  accepted in [`LEVEL_02_1B4A28`](../../src/levels/02_ryllus/LEVEL_02_1B4A28.c),
  [`LEVEL_02_1B6E58`](../../src/levels/02_ryllus/LEVEL_02_1B6E58.c) and
  [`LEVEL_02_1B7200`](../../src/levels/02_ryllus/LEVEL_02_1B7200.c). A
  one-pass `for` loop also keeps the branch but adds an eight-byte loop
  alignment. Two separate calls are merged by cross-jumping but leave the
  argument moves in the wrong order. In `LEVEL_02_1CE3C0` the dead statement
  restores the branch, but a register and the block layout still differ.
  [`LEVEL_02_1CE3C0`](../../src/levels/02_ryllus/LEVEL_02_1CE3C0.c) is accepted
  since 22 December 2026 without that statement: the result of the third lookup
  is only tested, not stored.
- **Counter-cases.** `LEVEL_01_0548B8` and `LEVEL_01_13F898` need exactly one
  word between `add.s` and `sqrt.s` ([09](#blocker-09)). On 22 December 2026
  [`LEVEL_01_13F898`](../../src/levels/shared/LEVEL_01_13F898.c)
  is accepted with `gnu-ee-trial` and `-g`
  ([debug line labels](#debug-line-labels-and-floating-point-padding-22-december-2026));
  [`LEVEL_01_0548B8`](../../src/levels/shared/LEVEL_01_0548B8.c) followed on
  the same day, with the length helper on one source line. A `do { } while (0)`
  barrier restored a store/load order in `LEVEL_15_10D358` and
  `LEVEL_15_110B20` but adds a loop-alignment word and shifts FP allocation,
  so it is not a remedy on its own. Both are accepted since 22 December 2026
  ([`LEVEL_15_10D358`](../../src/levels/15_giant_clank_metalis/LEVEL_15_10D358.c),
  [`LEVEL_15_110B20`](../../src/levels/15_giant_clank_metalis/LEVEL_15_110B20.c)):
  an inline normalization that receives pointers to the source and the
  destination keeps the stack load after the stores.
- **Relocation mapping for reused sources ([13](#blocker-13)).** A private mapping tool that reads another placement's local names from the
  retail relocation sites must assemble the control with its configured
  assembler and subtract the implicit REL addends stored in the control object
  (HI16/LO16 and `jal` fields). Before this fix, the tool assembled every
  control with GNU `as` and read raw addresses. Controls on Ps2EeAs got shifted
  relocation sites and failed to map, and any reference with a nonzero addend
  mapped to a shifted name. Accesses with a single name were still verified by
  an exact link, so no accepted placement was affected. With both corrections,
  the 20 USA level copies of `FRONTEND_00FC88` map to one base per symbol and
  compile to 183 of 183 equal words plus the Ps2EeAs alignment word,
  independently of the audit's resolver replay. A chained rename (one
  source callee renamed to a name that another rename then rewrites) hid the
  LEVEL_24 copy of `LEVEL_16_002A20`; renaming all symbols in one pass gives
  an exact copy. The LEVEL_21 copy of `MATERIAL_RegisterForUpdate` is
  accepted since 23 December 2026: LEVEL_21.REL has the same code as
  LEVEL_15.REL and is left out of the generated
  [function-name catalogue](../../config/levels/function_names.tsv), so the gate
  now takes the named controls of `dpcmp`, `dpsub` and `fptodp` from LEVEL_15.
  It still checks the bytes of the helpers and the calls in LEVEL_21 itself.
- **Placement constants ([14](#blocker-14)).** The LEVEL_01 to LEVEL_10
  copies of `LEVEL_16_12B570` differ only by two float literals, each exactly
  twice the LEVEL_16 value. Placement-specific sources with those literals
  link exactly at all ten placements
  ([#478](https://github.com/OpenRAC/rac5-sm-decomp/pull/478)).

## USA register-only near misses (10 December 2026)

All 2,040 retained USA level attempts were compiled with the pinned and GNU
trial routes and compared word by word with retail. A body qualifies when it
has the retail size and each differing word differs only in its register
fields. Thirty-one bodies qualified; twenty-two were already matched in open
PRs. The nine others, plus one with a single non-register word, were retried
with the known source shapes, first by Sonnet and then by Opus, at about
twelve compiles per body.

- **Matched ([01](#blocker-01)).** `LEVEL_08_19AD90` declares its slot-`0x20`
  callback as returning `int`, and uses Ps2EeAs for its trailing word.
  `LEVEL_01_18D538` writes the two tie cases of its selection as one
  condition with one assignment block: retail's apparent second block is the
  branch delay-slot copy. That source also links exactly at fifteen copies in
  other modules ([#482](https://github.com/OpenRAC/rac5-sm-decomp/pull/482)).
- **First scheduling pass.** In `LEVEL_08_1992C8` the argument moves before a
  call come out in retail's order only when two arguments stay live after the
  call. In `LEVEL_15_0F7BD0`, a diagnostic build without the first scheduling
  pass gives retail's registers for two stack stores. Neither diagnostic is a
  usable source. Both were settled in the source on 22 December 2026.
  [`LEVEL_08_1992C8`](../../src/levels/08_dayni_moon/LEVEL_08_1992C8.c)
  writes the early exit in both arms instead of reaching it with a `goto`;
  the compiler merges the two copies.
  [`LEVEL_15_0F7BD0`](../../src/levels/15_giant_clank_metalis/LEVEL_15_0F7BD0.c)
  calls `func_02B288` as returning `int`.
- **Coupled store order and registers.** In `LEVEL_01_0BE570`,
  `LEVEL_01_0181A8` and `LEVEL_01_0D0EC0`, every reordering of two global
  stores that fixes their order also swaps their base registers. Array and
  `const` declarations, chained assignments, locals and declaration order
  were tried.
  For `LEVEL_01_0181A8`, pinned `-O2 -G0` and SN linking leave three
  differing words in 244 bytes (`+0xB8`, `+0xC4`, `+0xC8`). Clearing
  `D_001EF3C4` before `D_001EF3C8` leaves six, starting at `+0x44`.
  The packed HI/LO pairs connect `+0x18` to `+0xA4` and `+0x30` to
  `+0x44`. Equal high halves alone cannot identify the intended global.
  On this input the pinned compiler accepts `-dG -dg -dL` on a short
  filename (`swap.i`). The GCSE dump already has separate high parts,
  and global allocation reports equal reference counts and live lengths
  for pseudos 114 and 115. Compare their creation order before changing
  the allocator. The three bodies were settled on 22 December 2026 without a
  compiler change.
  [`LEVEL_01_0BE570`](../../src/levels/01_pokitaru/LEVEL_01_0BE570.c)
  is exact at twenty USA placements once `func_0AE708` returns `int`, as in
  its accepted definition. In the two others the order of the high halves
  follows the bucket order of the GCSE hash table. The bucket count depends
  on the number of instructions in the function, and the bucket on the
  symbol name. Small inline predicates that return `unsigned char` add
  instructions and give retail's order in
  [`LEVEL_01_0181A8`](../../src/levels/01_pokitaru/LEVEL_01_0181A8.c)
  and [`LEVEL_01_0D0EC0`](../../src/levels/01_pokitaru/LEVEL_01_0D0EC0.c).
  Because the local names differ per module, the first form is exact at eight
  of its twenty USA placements and the second at eighteen (not at
  `LEVEL_03.REL:0x0D0CA8` and `LEVEL_04.REL:0x0D6758`). Those two are accepted
  since 22 December 2026: the same source is exact there with the SN compiler,
  whose choice does not depend on the names. Other copies that differ in this
  way can be tried with the same route.
- **Count initialization.** For `LEVEL_01_0982A0`, pinned `-O2 -G0
  -mno-check-zero-division` and SN linking leave four differing words in
  220 bytes (`+0x4C`, `+0x50`, `+0x54`, `+0x5C`). Retail prepares the
  constant one after the address increment. Moving the count assignment
  earlier or disabling either scheduling pass did not improve the match.
  Settled on 22 December 2026 at twenty USA placements:
  [`LEVEL_01_0982A0`](../../src/levels/01_pokitaru/LEVEL_01_0982A0.c)
  uses the page-pool code of the accepted
  [`LEVEL_01_098108`](../../src/levels/01_pokitaru/LEVEL_01_098108.c),
  with two pages per block. Its loop over the middle pages then runs zero
  times and leaves no code, but it gives the retail order.
- **Other ties.** The prologue copies of two arguments in `LEVEL_02_0364B8`
  were in the opposite order with the same registers. The cause was a missing
  callee argument: passing the vector to `func_160D58` as its second argument
  reproduces three USA placements (21 December 2026). `LEVEL_01_04E6D8` swaps the index and pointer
  registers of a clear loop over ten loop shapes. `LEVEL_02_1D20B8` gives a
  switch hash `v1` where retail gives it `a1`. Both were call contracts,
  settled on 22 December 2026.
  [`LEVEL_01_04E6D8`](../../src/levels/01_pokitaru/LEVEL_01_04E6D8.c)
  declares `func_04DA70` with the return type and parameter order of its
  accepted definition and is exact at twenty USA placements.
  [`LEVEL_02_1D20B8`](../../src/levels/02_ryllus/LEVEL_02_1D20B8.c)
  passes the hash to `func_13C1C0` as a second argument, which keeps it in
  `a1`, and is exact at four.
- **Tooling.** The RTL dump options of the GNU EE `cc1` (`-dR`, `-dS` and
  others) crash with a buffer overflow, so pass dumps were not available.

## Measurements by blocker

### Blocker 01

The [register near-miss pass](#usa-register-only-near-misses-10-december-2026) of 10 December 2026
lists the current open register ties and the shapes that resolved two of them.

Register allocation on long bodies (the dominant wall). Symptom: the instruction sequence is
right and only the register numbers differ. Measured: the available `cc1` profiles derive from
the same GCC 2.9 `reload.c` allocator, so changing profile cannot resolve a floating-point
allocation difference (October 2026). Four compiler hypotheses were refuted for the thirteen
bodies above 412 bytes — the seven pinned profiles, the RAC1 ASTRA tree, the RAC1 production
stack and the pinned tree with the division padding. Reopening condition: the authentic source
of the routine, or a source whose live ranges match the retail's. One lead remains open: the
retail copies pointer parameters with `daddu rd,rs,$zero`, a 64-bit copy, where the pinned chain
emits a 32-bit `move`. A tie that survives three formulations is a stopping signal, not a prompt
for a fourth identical trial.

**Boot measurements, 14 November 2026.** Two source causes behind "only the registers differ".
(1) The declared return type of a callee: when a call's value is unused, a callee declared
`int` keeps the result register out of reach of the next value computed after the call, where
a `void` callee lets the compiler reuse it.
[`GLOBALWAD_LoadPlayerWad`](../../src/boot/GLOBALWAD_LoadPlayerWad__F13PlayerWadType.c)
goes from 509 to 512 of 512 bytes when `HIT_fclose__FPi` is declared `int`; the accepted source
defines it `void` around a call whose value stays in the result register, so the prototype needs
reconciling before integration. (2) One variable per value: giving the "active system" pointer
of [`CAMERA_Update`](../../src/boot/CAMERA_Update__Fv.c) (accepted 21 December 2026) its own variable, instead of
reusing the loop's, lets its address arithmetic share its register as retail does; and in
[`SND_PlayPositionalSound`](../../src/boot/SND_PlayPositionalSound__FP14SND_PositionalUi.c)
the order of two independent reads decides which saved register each gets (386 to 392 of 392
under `gnu-ee-trial`). (3) Naming the object again:
[`GLOBALWAD_SplitWadToIOP`](https://github.com/OpenRAC/rac5-sm-decomp/blob/1f14de16065f0ccd9b43be4033e0a86a303c0ba8/nonmatching/boot/GLOBALWAD_SplitWadToIOP__FP10WAD_HEADERPvUiRUi.c)
goes from 270 to 360 of 360 bytes when its sizing loop reads `wad->entries[i]` although a local
already holds `wad->entries`; the repeated address becomes the register copy retail keeps before
the loop. In the same way
[`SND_FadeAllATRAC`](https://github.com/OpenRAC/rac5-sm-decomp/blob/1f14de16065f0ccd9b43be4033e0a86a303c0ba8/nonmatching/boot/SND_FadeAllATRAC__Fff.c) (116 of 116 under
`gnu-ee-trial`) is an indexed loop that names `g_AtracInstances[i]` at both calls, where a
walking pointer moved the increment across the test. (4) Loop shape read from the control flow:
[`SND_StopSoundsImmediate`](https://github.com/OpenRAC/rac5-sm-decomp/blob/1f14de16065f0ccd9b43be4033e0a86a303c0ba8/nonmatching/boot/SND_StopSoundsImmediate__Fb.c) goes from 176
to 356 of 356 bytes as `while (flush() || busy)` with `busy` set at its declaration and an
`int`-indexed scan; a signed comparison of two addresses at a loop end is the mark of a signed
index, not of a pointer walk. These are exact local witnesses after independent SN links, not
accepted matches.

### Blocker 02

The delay slot's filler and argument order. Symptom: an argument load or an input store sits one
slot earlier or later than the retail. Measured: the retail places the **second** argument in
the `jal` delay slot where the pinned `cc1` places the first; named locals, a local pointer, a
wrapper structure and a comma expression do not change it. Conversely, writing the store
**before** the call puts it in the delay slot when the retail does (`LEVEL_07:0x1983F0`).
Reading the delay slot also tells the return type of an erased call: `daddu $a0,$v0,$zero` is an
integer return, `mov.s $f12,$f0` a float return (`LEVEL_16:0x102C38`). The argument-order
measurements date from 23 October 2026. Reopening: a source shape that emits arguments in the
order `a2, a0, a1`.

**Call-argument review, 27 November 2026.** Before treating a register-only
near miss as a scheduling problem, compare the retained caller with its accepted
callee and the actual argument registers. At `LEVEL_01:0x10F6F0`, the usage
helper receives both the asset kind and consumed bytes, including alignment
padding. At `LEVEL_04:0x197870`, the finish helper receives the owner and the
record loaded from its `+0x58` field. Making those second arguments explicit
reproduces the complete 140-byte and 80-byte bodies under the pinned route;
no scheduling flag or register binding is needed. Together with the reviewed
124-byte loop below, all three pass the pinned complete 21-module C gate;
65,501 complete objects retain their expected hashes. Ghidra's inferred prototype
alone is not evidence: follow the raw argument data flow and the callee's use.

#### Quodrona post-reload scheduling

The [entry pose selector](../../src/levels/10_quodrona/LEVEL_10_173028.c)
retains a captured address before reading a single-precision table field.
The compiler traces show the address move and the floating load ready in
the same block at equal priority after reload. The default scheduler picks
the load using its count of later dependents. The opt-in move-order profile
preserves the earlier general-register move for this tie. It retains the
normal dependency comparison and generates the complete 116-byte body
with the pinned linker. The [132-byte shared-state variant](../../src/levels/15_giant_clank_metalis/LEVEL_15_1345F8.c)
in the two multiplayer modules uses the same pose and two entry fields.
Recovering the three field lifetimes first leaves the same move/load tie.
The per-source route resolves it in both placements. This variant reads
the state from a module global, while the Quodrona body takes an object
argument. The corrected multiplayer caller prototype retains the exact
object at both placements. The placement scan found only these three
occurrences of the two compiled bodies across the USA boot and 21 modules.

The [start-state dispatch](../../src/levels/10_quodrona/LEVEL_10_18E0E0.c)
has a separate cause. With delay-slot filling disabled, the integer
argument clear precedes the index adjustment. The standard backward
scan therefore chooses the adjustment for the call slot. The opt-in
argument-clear profile checks the adjacent clear against both the call
and the intervening arithmetic before choosing it. This produces an
exact 172-byte linked body. Four independent Quodrona control objects
keep their original hashes and three use call sites.

#### Boot termination chain

The two short exit wrappers end in direct transfers to their documented
callee. The eight-byte `_exit` forwards to the 40-byte `Exit`, which
restores the kernel memory translation state before transferring to
syscall 4. The [public PS2SDK declaration](https://github.com/ps2dev/ps2sdk/blob/af212628b7a3b4f7197675c7236d6bec849c883b/ee/kernel/include/kernel.h#L314)
and [syscall catalogue](https://github.com/ps2dev/ps2sdk/blob/af212628b7a3b4f7197675c7236d6bec849c883b/ee/kernel/include/syscallnr.h#L9)
document the nonreturn contract and service number. The verifier checks
the game's syscall entry and follows only byte-verified direct
transfers with no returning path. This covers `abort`, `__assert` and
`__default_terminate`. The two configurable handlers load distinct
runtime slots and call the loaded pointer. The accepted setters and the
relocated initial handlers identify each slot. The
[1997 WG21 working paper](https://www.open-std.org/jtc1/sc22/wg21/docs/wp/html/nov97-2/lib-support.html)
specifies that these callbacks have no normal return. The verifier checks
the initial termination chain, the compiler's slot relocations, and
the final indirect transfer. The slots remain writable by their setters.

The two indirect entries and both default handlers each share one C
source between the boot and the 21 USA level modules. Each level body's start is backed by a
packed pointer and its final call retains the named abort import. The
following accepted function independently bounds the 16-byte handler.
Continuing function prefixes that share its instruction shape have
separate extents. For the indirect entries, the level manifest binds
each packed load to the same slot as its accepted setter. The default
unexpected handler links its final call to the local terminate entry. The kernel wrapper uses the artifact stem
`kernel_exit` so its files can coexist with libc's `exit` on Windows.
Its ELF symbol remains `Exit`.

### Blocker 03

Prologue and entry-block ordering. Symptom: `sd $ra`, `lui`, `addiu $sp` and the first argument
loads are permuted. Measured: the retail saves the general-purpose registers before the
floating-point ones and materialises a local pointer before the first call. The pinned chain
carries the RAC2 "increasing callee-saved saves" option, which inverts the order; reverting it
and separating the two `reorg` hooks of the division-padding patch is the `gnu-ee-trial-divpad`
profile (PR #97). Fifteen of thirty-three recorded failures in one set were this class, and
`void *p = s->p54;` declared before the first call reproduces the retail prologue; declared
between two calls, it shifts it. The retail also emits `addiu $sp` before the first `lui`.

### Blocker 04

Store order is a permutation, not one rotation. Symptom: a group of stores to the same record is
right in content and wrong in order. Measured: write order is the retail's order, but the
compiler moves stores; an early measurement described a rotation, a later one found a full
permutation (`f_B4, f_04, b_35, …` at `LEVEL_06:0x182760`, found after 120 trials). The reset
form `f_00, f_0C, f_08, f_04` reproduces the 56-byte family. Reopening: sweep permutations with
a tool, not by hand.

### Blocker 05

Strict aliasing and the reload the retail keeps. Symptom: the retail reloads a global pointer
after each write; the compiler merges the loads. Measured: declare the global as a structure
(`typedef struct { Obj *p; } Holder;`) and access `D.p->field` on each line; a local pointer to
the global (`float *dst = &D_00383770;`) keeps the page alive across a call and forces the
materialisation **before** the call, in a callee-saved register, as the retail does. A field at
`+0x10` is often a **distinct symbol**, not a member of the first object.

**Boot camera unit, 14 November 2026.** The same remedy applies to the boot's current-camera
pointer at `0x01EDE330`: declared as the single member of a record, it is reloaded after every
member store, float stores included, as retail does. With it
[`CAMERA_PreUpdate`](../../src/boot/CAMERA_PreUpdate__Fv.c) (114 to 144 of 144 bytes) and
[`CAMERA_Update`](../../src/boot/CAMERA_Update__Fv.c) (accepted 21 December 2026) (255 to 444 of 444) are exact local
witnesses under the rebuilt default route and `gnu-ee-trial`, and
[`CAMERA_Reset`](../../src/boot/CAMERA_Reset__Fv.c) (accepted 21 December 2026) and
[`CAMERA_SetFovX`](../../src/boot/CAMERA_SetFovX__Ff.c) (accepted 23 December 2026) need no byte-offset casts. The
camera count in the next word is a distinct symbol: a two-member record shares one address
register between both and loses retail's second `lui`. Two adjacent stores through one pointer
value come out in the opposite order to the source in both `CAMERA_Update` and
`CAMERA_SetFovX`.

### Blocker 06

Sixteen-byte copies: a scalar `TImode` value. Measured: `lq`/`sq` come from the `movti_internal`
pattern, so they belong to a **scalar** of mode `TImode`; an assignment of an **aggregate** is
cut into eight-byte pieces by `move_by_pieces` and becomes `ld`/`sd`. The retail's sixty-four
bytes are four separate quadwords copied one at a time. The recipe is RAC1's:
`typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));`, one scalar per assignment,
and the global named directly so its address takes the first register. `FRONTEND.REL:0x0061C0`
(64 bytes) is identical to the retail this way, and the recipe rendered eight boot bodies exact
out of eight. The level pass of 21 October 2026 that measured this class with the `ldl`/`ldr`
aggregate form of blocker 07 proved 469 placements (PR #103).

#### Audio conversion loop preheader

[`copytoflat256format`](../../src/boot/copytoflat256format.c) writes the
two output channels separately. The SDK compiler initially split each
clamp bound into high and low halves and issued the independent loop
counter before both low halves. The opt-in
[`sdk991111loopconstants` patch](../../tools/compiler/patches/0017-rac5-sdk-loop-constants.patch)
finishes both proven split constants first in the same loop preheader.
The retail ELF identifies one 140-byte body followed by four bytes of
alignment. The new route reproduces that body and keeps all 224 stock
SDK-route control objects identical to their pinned hashes.

### Blocker 07

The `ldl`/`ldr` aggregate copy. Measured: the pair is an **aggregate aligned on four bytes**
copied by a structure assignment, cut into eight-byte pieces; the member types are irrelevant and
the type's alignment decides between `ldl`/`ldr` and `ld`/`sd`. 469 placements of the class were
proved (PR #103).

### Blocker 08

The float copy, field by field. Measured: the retail copies a float record **field by field**,
in its own order; an aggregate assignment gives `ldl`/`ldr`, the other class. Named intermediate
values are what fix the `$f0..$f15` allocation. The order of the parameters decides the schedule:
putting the float first reproduces the retail where `(void *, void *, float)` does not. The value
written after a call is **the return of the call**. PR #104 and PR #106 add 2,737 placements
under these forms.

### Blocker 09

The older level-only scope described below predates the boot selectors in [PR #317](https://github.com/OpenRAC/rac5-sm-decomp/pull/317). See the [current FP padding diagnosis](matching-blockers.md#blocker-09).

Division padding and the prologue save order. Measured in the SDK libm units: every `div.s` is
preceded by two `nop`, and no division sits in a delay slot. The assembler is not responsible;
the compiler is. `tools/compiler/patches/0002-rac5-div-pad.patch` and
`0003-rac5-upstream-saves-divpad.patch` define the `gnu-ee-trial-divpad` profile (cc1
`d7f3fb64…`), which reproduced the 20 `Quat_Slerp` placements without regression on the 177
accepted level sources (PR #97). `sdk-divpad` is the same idea for the SDK compiler.

**Boot camera unit, 14 November 2026.** `gnu-ee-trial-divpad` pads every division. Retail boot
code does not: in [`CAMERA_SetFovX`](../../src/boot/CAMERA_SetFovX__Ff.c) (accepted 23 December 2026) the square root
after a subtraction has its two `nop`, while the division whose divisor the previous instruction
has just loaded from memory has none. That source is instruction-for-instruction retail under
this profile except for those two extra `nop` (241 of 280 bytes).
[`CAMERA_Reset`](../../src/boot/CAMERA_Reset__Fv.c) (accepted 21 December 2026) is 452 of 452 under the same
profile, which has no boot route, and 442 of 452 under the default route (prologue order only).
Reopen with a measured padding rule and regression controls on the accepted level sources.
A private rule that skips the padding after a load of either operand makes `CAMERA_SetFovX`
exact but changes one accepted level body at its 20 placements (a divisor constant loaded just
before a padded division), so that form is refuted.

The existing level profile `gnu-ee-trial-divpad-blockmove` also reproduces
[`GLOBALWAD_CopyAndFix`](../../src/boot/GLOBALWAD_CopyAndFix__FP15WAD_FILE_HEADERRP15WAD_FILE_HEADERPvUiRUi.c)
(448 of 448; 230 under the default route, which pads its two record-copy loops), and every
other boot witness of this date: `CAMERA_PreUpdate`, `CAMERA_Update`, `CAMERA_Reset`,
`GLOBALWAD_LoadPlayerWad`, `GLOBALWAD_SplitWadToIOP` and the record overload of
`SND_PlayPositionalSound`. One profile covering these camera, WAD and sound bodies is evidence
for a boot route of that family; it is not a qualification.

**Boot positional sound update, 13 November 2026.** The retained
[candidate at `0x01E92B40`](https://github.com/OpenRAC/rac5-sm-decomp/blob/1f14de16065f0ccd9b43be4033e0a86a303c0ba8/nonmatching/boot/func_1E92B40.c) reproduces its
proposed 560-byte extent in an independent SN link under rebuilt
`gnu-ee-trial-divpad -O2 -G0`. On the same source, the default rebuilt GNU
route emits 552 bytes with 453 equal byte positions in the compared prefix,
first difference `+0x10`; `sdk-divpad` emits 560 bytes with 538 equal positions,
first difference at entry. Division padding alone therefore does not explain
all differences between these compiler bases. The unsigned all-ones handle
sentinel, distinct volume-variable lifetimes and initialization order of the
two addressable output words account for the measured source changes.

A private per-source extension trial recompiled all 714 objects and reproduced
the complete 856,120-byte boot ELF exactly. All 713 previous source/object pins
and accepted-object routes were preserved. The run used `--unpinned-tools` and
does not qualify this boot placement or expand the profile's documented scope.
The GNU profile remains level-only in the committed metadata; the trial's
replacement, selector and generated catalogue changes are not included here.

Reopen integration with explicit profile-scope review, verified recipe/tool
provenance, existing-object regression controls and a qualified complete boot
gate; do not change the global route. The reconstructed wrapper declarations
follow their accepted definitions, including the callback wrapper's word-based
address parameters. The two direct callers pass one record pointer, ignore the
return and iterate 64 records with stride `0x58`. Direct-flow and limited
address-reference scans support `0x01E92B40..0x01E92D70` as a provisional owner;
other indirect entries and original source types remain review obligations.
The following eight bytes retain unknown ownership in the assembly baseline
and are excluded from this source. No C is promoted.

**Boot route proposal, 28 November 2026.** Ten retained boot bodies were routed
per source to the unchanged level profiles: `gnu-ee-trial-divpad` for
`CAMERA_Reset`, `FOG_Update`, `Ortho`, `Perspective`, `TexPerspective`,
`SND_UpdateATRAC`, `dlib_ms_screen_matrix` and `func_1E92B40`, and
`gnu-ee-trial-divpad-blockmove` for `GLOBALWAD_CopyAndFix` and `SND_Init`. These
are 4,656 body bytes. No compiler, patch or pin changed, and no accepted body
changed route. The complete boot gate was run on the branch of PR #315 with rebuilt
tools, so it is not a qualification. It passed with 936 exact objects and the
complete ELF exact, and the 864 accepted bodies were unchanged. The promotion audit
lists all ten as `ready_for_semantic_review`. `func_1E92F40` (124 bytes, exact
under the same profile) cannot join yet. An unnamed body must fill its campaign
span, and campaign spans must be 8-byte aligned, so its 124 bytes cannot fit. The
following word at `0x01E92FBC` has no known owner. Reopen it with an ownership
decision for that word, or a named owner for the whole interval.
`CAMERA_Reset` names the word at `0x01EDE330` `camera_state`; the accepted sources
call it `camera_current` or `g_camera`, so the three names need reconciling in
review.
The same alignment rule keeps out three more anonymous boot entries that are exact
under the default GNU route: `func_1E92AB0` (140 bytes), `func_1E92D78` (108) and
`func_1E92E60` (52). Their four exact neighbours (`func_1E92DE8`, `func_1E92E48`,
`func_1E92E98` and `func_1E932D8`) fill 8-byte aligned spans, and they joined the
campaign on 28 November 2026 (PR stacked on #317).

#### Debug line labels and floating-point padding (22 December 2026)

With `-g`, `cc1` emits a label for each source line that has code. The pinned
assembler counts instructions from the last label when it pads `div.s` and
`sqrt.s`. The plain compilers (`pinned` and `gnu-ee-trial`, which carry no division patch)
therefore give 0, 1 or 2 nops with `-g`, depending on the distance between the
line label and the instruction.

The test compared the plain compiler with `-g` against the accepted code of
610 distinct accepted level sources whose C has a division or a square root.
Sources accepted under `pinned` were compiled with `pinned`, all others with
`gnu-ee-trial`. Each kept its own assembler and its other options.

| Code of the body | Sources | Same code with `-g` |
| --- | ---: | ---: |
| `div.s`, no `sqrt.s` | 197 | 175 |
| `sqrt.s` | 311 | 180 |
| neither instruction | 102 | 102 |

The rest depends on how the source is split into lines, because each line
starts a new label. For an open body, start with one statement per line.

One mechanism thus covers the three spacings that needed separate compiler
variants. It settled the mixed cases
[`LEVEL_01_07A5C8`](../../src/levels/01_pokitaru/LEVEL_01_07A5C8.c),
[`LEVEL_01_108B78`](../../src/levels/01_pokitaru/LEVEL_01_108B78.c),
[`LEVEL_01_13F898`](../../src/levels/shared/LEVEL_01_13F898.c),
[`LEVEL_01_1A51B8`](../../src/levels/shared/LEVEL_01_1A51B8.c) and
[`LEVEL_01_11F078`](../../src/levels/shared/LEVEL_01_11F078.c).
On 22 December 2026, 213 level sources carry `-g` in
[`config/cflags.txt`](../../config/cflags.txt): 139 on `gnu-ee-trial`, 32 on
`pinned` and 42 on `prodg2953`. The accepted division-padding variants keep
their sources. Use one of them when it also reproduces an open body, and
`-g` when none does.

`-g` also records the build directory in the object. `tools/level_c_gate.py`
drops that directive before it assembles, so the object hashes do not depend
on the host. The line labels stay.

Still open: whether the original build used `-g`, and whether the two boot
witnesses with square-root padding only (`CAMERA_SetFovX` and
`VEC_AngleBetweenVectors`) are exact with it.

### Blocker 10

`movn`. An earlier note called it inaccessible; a 23 October 2026 measurement gives a source
form: `p = a2 ? (void *)a2 : (void *)buf;` emits `movn $a0,$a2,$a2`, and
`if (a2 != 0) p = a2;` also works. Reopen the families recorded then with that form.

On 2 December 2026, two distinct Ryllus position predicates passed the pinned USA level gate.
The [reference-position predicate](../../src/levels/02_ryllus/LEVEL_02_1627A0.c) uses the
accepted four-float position getter and subtracts three components before testing height and
planar distance. Its 188-byte body ends at `0x16285C`, before a zero alignment word. The
[linked-target predicate](../../src/levels/02_ryllus/LEVEL_02_1B7D68.c) passes a region pointer
and a four-float stack position to the local probe. An explicit low-byte test of the null-and-flag
predicate reproduces the narrowing that differed in the earlier retained source. Its 200-byte
body ends at `0x1B7E30`. The accepted `0x1D5660` control uses a different state link and distance
threshold. Caller, data-role and boundary review supports one placement for each new body.

Both sources use `pinned` / `gnu-ee-trial` with `-quiet -O2 -G0`. The complete gate produced
65,505 distinct sources at 82,798 placements across all 21 pinned USA modules. The 20,259
named-import checks passed with zero mismatches. Source and report checks run in the
[repository workflow](../../.crow/checks.yaml).

### Blocker 11

Non-canonical pages and symbol naming. Measured: an address is `(page << 16) + sext16(low)`;
`lui 0x22` followed by `-0x78C` is **0x21F874**. A non-canonical page needs a symbol **at the
page** with the offset in the expression (`extern char D_001D0000[];`). A field at `+0x10` is
often a distinct symbol (two `lui`), and two distinct symbols on the same page are needed to
preserve two `lui`. `%hi` rounds: `lui 0x1A` with `lo −0x5324` is `0x0019ACDC`, not `0x001AACDC`.

### Blocker 12

Two functions in one body. Measured: a target can end with a second function — a comparator
`return *a0 - *a1;` in the last twenty bytes of `LEVEL_20:0x02B088`, for instance. Write both
functions in the same file; they link end to end and one family then covers both. The same
happens in a 128-byte body.

### Blocker 13

The account below describes the older address-based resolver. Follow the [current call identity guidance](matching-blockers.md#blocker-13) for named SNR2 imports that link to zero before runtime loading.

Erased calls, loader-patched calls and the harness/gate gap. Measured: the `jal` target reads
`(imm26 << 2) | (PC & 0xF0000000)`, not the PC-relative formula. An erased call is
`func_000000`; a local call is `func_<address>`; a non-canonical page is `func_<page>` with the
offset in the expression. The harness resolves a name that carries no address from the retail
site; the complete gate only accepts a name that carries an address or that the module imports
or exports. Run the pre-flight before a twenty-minute gate pass. Several erased call sites with
incompatible signatures need a sidecar `.map` (`func_erased3 = 0x0`).

### Blocker 14

A body that carries an absolute address. Such a body is not portable: the retail spells the
address differently at each placement. Keep one file per placement, with the address carried by
the symbol name; a family is shareable only when the address is identical at every placement.
This is an authoring rule, not a matching wall.

#### USA multiplayer timer and player records (LEVEL_16–20)

The pinned compiler and GNU EE assembler reproduce the 196-byte multiplayer
timer update and the 36-byte player-record selector at all five multiplayer
placements each. The strict link uses the existing accepted options and
player-record controls for each module's data references. The timer is a
variant of the single-player update with different constants. The selector
returns the first player at index zero and the second player when active for
a nonzero index. The accepted wrappers now forward their incoming index
explicitly. All 111 recompiled caller sources preserve their object pins.

The 116-byte frame dispatcher at LEVEL_16:1134D0 remains retained C. Isolated
links reproduce all five placements, using independently measured local
references. The three guard globals have potential accepted controls in all
four additional modules. Seven out of 28 call bindings have potential
accepted control pairs; the other 21 still need corroboration for the strict
resolver. Neither the isolated links nor the control search qualify it.

#### USA camera getter and retained local-binding cases

The 16-byte getter at LEVEL_08:001580 and LEVEL_10:001310 returns the float
at camera offset 0x108. Both retail callers consume a float result. The
accepted camera setters independently identify the holder in each module.
The same pinned object reproduces both placements in the strict build.

LEVEL_01:028290 now uses a byte-sized aggregate for the 0-or-1 result and
returns an integer. This reproduces its complete 68-byte body with the
pinned compiler, including the separate boolean conversion. All 20 links
use reviewed local call and data controls. The 59 corrected caller sources
preserve their complete objects, and 56 other accepted callers already
use the integer signature. The reviewed objects also cover the Quodrona
table-index users. The full USA level gate includes all 20 placements.

The 44-byte dialog relay forwards three text pointers to the accepted
window layout at the original default coordinates. All 21 USA placements
link exactly through the independently accepted layout bindings.
The 451 corrected caller sources preserve their complete objects.
The following 12-byte interval is outside the body.
[Frontend entry](../../src/levels/frontend/FRONTEND_0140E0.c),
[level entry](../../src/levels/shared/LEVEL_01_0D6F50.c).

#### USA alternate state guard and timer update

The [64-byte state guard](../../src/levels/17_multiplayer_02/LEVEL_17_16A720.c) has one direct caller, which
tests the integer result against zero. The mode byte selects whether
the primary word alone controls the result or whether either state
word can allow the inhibition check. With an explicit conditional
assignment for that last check, the pinned GNU EE compiler reproduces
the complete body. A comparison assignment of the same value keeps
the size but changes the last two instructions at offset `0x30`.

The [four-slot timer update](../../src/levels/04_metalis/LEVEL_04_0B79F0.c) (accepted 22 December 2026)
adjusts intensity after decrementing each active timer and clamps the
level to its byte range. The single-record source links to 128 bytes
against a 172-byte retail body, first differing at offset `0x04`.
The indexed clamp and the stepping pointers differ in the compiler
output. Recover the original field aliases before trying another pass.

#### USA skyboard object checks

The [Kalidon](../../src/levels/22_skyboard_kalidon/LEVEL_22_052938.c)
and [Challax](../../src/levels/23_skyboard_challax/LEVEL_23_056468.c) checks report whether the stored
skyboard object pointer is present. Their callers consult the pointer when
the timer has reached the same state. The accepted consumers read the
object from offset `0x168` in each stage's corresponding global block.
The GNU EE profile reproduces the 16-byte body at both local addresses.

The [aspect-ratio setter](../../src/levels/shared/LEVEL_01_036648.c) now links the full
52-byte body at all twenty USA placements. The earlier division-padding
profile emitted 56 bytes, with one extra padding word before the
second division. The opt-in loadfeed profile uses one padding word
after an adjacent load feeding the divisor. Independent divisions,
loads feeding the dividend, and multiplies feeding the dividend keep
their original padding and object hashes. The pinned controls were
compiled with the same source and assembler as the trial.

Two more projection setters use the same profile. The
[88-byte setter](../../src/levels/15_giant_clank_metalis/LEVEL_15_1214F0.c) computes one
reciprocal and three scaled values. The
[104-byte setter](../../src/levels/15_giant_clank_metalis/LEVEL_15_0FCA58.c) also stores
a second reciprocal. Keeping the scale calculation live across the first
division reproduces the original register order. Each body links exactly
in both corresponding level modules.

The [44-byte reciprocal pair](../../src/levels/15_giant_clank_metalis/LEVEL_15_11D580.c) writes its first result
back to the divisor register and keeps the second divisor in a separate
register. The opt-in writeback profile matches both division schedules.
The ordinary reciprocal and the loaded-dividend controls retain their
object hashes. The 104-byte projection setter is a counterexample for
using this new rule outside the measured pair and keeps its loadfeed
profile.

Four Medical Outpost effect-table routines use an opt-in in-place
addition ordering rule. With the call declarations reconciled, the
original compiler differs by one commutative integer addition at each
placement. The selected R5900 route uses the old callee-saved value as
the first source of the register addition.

- [`1843E0`](../../src/levels/05_medical_outpost/LEVEL_05_1843E0.c)
- [`184500`](../../src/levels/05_medical_outpost/LEVEL_05_184500.c)
- [`184608`](../../src/levels/05_medical_outpost/LEVEL_05_184608.c)
- [`187D88`](../../src/levels/05_medical_outpost/LEVEL_05_187D88.c)

The effect wrapper forwards the float argument, five general-purpose
arguments and the result. Its object and the gated forwarding wrapper
retain their earlier hashes with the corrected declarations. Return-value
additions, immediate additions, 64-bit additions and additions with a
separate destination reproduce the baseline control objects.

The [DynaGrid state guard](../../src/levels/shared/LEVEL_06_0133A8.c) matches twenty USA
placements with the pinned compiler. The two byte fields use the same
layout as the accepted initialization code in each module. Independent
state-role controls identify the local data address at every placement.
An explicit result record preserves the boolean value transfer at the
return.

The [triangle centroid](../../src/levels/shared/LEVEL_01_08FF60.c) uses one SDK profile
at seventeen USA placements. The standard SDK route links 140 bytes.
The opt-in sumstore route inserts one padding instruction before
the third division, where an independent floating-point store separates
the two additions feeding the dividend. Independent divisions,
uninterrupted additions, and stores outside the measured chain keep
the SDK object hashes. The caller with typed pointer declarations uses
the same pointer-to-buffer interface as the shared C body.

The [draw callback registration](../../src/levels/01_pokitaru/LEVEL_01_09A700.c)
reproduces 104 bytes at twenty USA placements. The original code evaluates
the layer stride three times. The pinned compiler's first common
subexpression pass reduces those to one. The opt-in `gnu-ee-trial-stride-cse`
profile preserves the products. The C evaluates the layer check, free-list
address, and draw-queue address independently, and sums the layer and slot
offsets before adding the table base. All 24 control objects keep their
original SHA-256 under the trial.

The third argument is the registered callback's context pointer. Updating
the declarations in 33 accepted callers to use an opaque context pointer
preserves the original object bytes.

#### USA gadget record lookup

The [84-byte lookup](../../src/levels/shared/LEVEL_02_025030.c) validates the gadget slot and table
selector before fetching a word from the selected gadget record. The
accepted neighboring selectors use the same 88-byte record stride and
identify the table in every module. Their nested layout also preserves
the independent record offsets in the pinned build. The flat-index
version changes the compiler's multiplication sequence.

One GNU EE object reproduces all 15 USA placements. The accepted callers
consume pointer results with several pointee types. All 70 declarations
now preserve that pointer contract with identical compiled objects.

#### USA multiplayer tag predicate

The retained [100-byte predicate](../../src/levels/shared/LEVEL_16_0383B8.c)
compares the tag at offset `0xFC` of both actors. The flag getter
permits the table membership check when the tags agree. The accepted
table helper compares the original actor word with four entries.

The previously retained scalar result linked at 96 bytes and first
differed at offset `0x34`. The byte-sized boolean aggregate already used
by `LEVEL_01:028290` preserves the separate assignment and integer result.
One pinned GNU EE object reproduces all five USA placements from
`LEVEL_16.REL` to `LEVEL_20.REL`. The two local calls are bound through
accepted callee pairs. All 16 updated callers keep their complete object
hashes.

#### USA player reset and Luna cutscene callbacks

The 56-byte player reset clears the two indexed words and the draw
callback. The accepted draw routines identify the callback signature in
all 20 affected modules. The original reset callers pass an integer
index. Each placement uses its measured local addresses, and the
identical Giant Clank Metalis and Déjà Vu placements share a source.

The Luna cutscene update uses the accepted waypoint interface and
releases the actor at the final waypoint. Pokitaru and Dayni Moon each
register the update in the same position relative to the matching
settings record. The two sources preserve the respective call targets
and settings addresses. Both complete 112-byte bodies reproduce the
original instructions under the pinned profile.

#### USA pickup focus setup

The 44-byte setup callback appears in the Pokitaru, Ryllus and Dayni
Moon pickup records. Its relocated entry follows the accepted neighboring
pickup callback at the same record offset in all three modules. It records
the active focus and builds the draw packet from the same texture word
read by the accepted renderer. The pinned GNU EE profile reproduces all
three complete bodies at their original data addresses.

#### USA WAD bucket lookup across the frontend and levels

The complete 192-byte WAD lookup at FRONTEND:01EF10 is byte-identical to the
boot witness at 01E8D160 and the 20 level bodies. The level source adapts the
reviewed boot witness's bounded bucket and entry layout to the frontend
symbol. The 21 independently bounded level placements need no relocation
bindings inside the body. The accepted frontend loader now passes a WAD
pointer and returns the result or the fallback pointer. Its pinned object is
identical after the declaration correction. The full pinned level gate
reproduces every USA module. The boot witness retains its existing status.

The separate 92-byte sound setup at LEVEL_01:062EC0 has 20 exact diagnostic
links. Its two handle slots are adjacent in every placement, but both the
struct and array forms produced 100 bytes and first differed at +0x08.
The second handle's independent retail reader is outside the accepted C
set. The retained source keeps the two separately measured slots.

#### USA level constructor registration wrappers

The registration-table entries represented by LEVEL_15:0753B0, 0A4B70,
and 0BBC68 have 20 independently checked level placements each. The loader
reaches them through relocated table pointers. For each role, two distinct
neighboring registrations and the sequence between them agree through all
20 level tables. The frontend does not have the same registration context.

Each 32-byte wrapper calls its local 56-byte initializer with startup
selector 1 and priority 0xFFFF. The original code tests the selector as
an integer flag. The initializer controls now use that interface. Of the
57 recompiled initializer objects, 49 retained their full hashes and
eight retained their instructions and relocations with an updated local
function label. Those labels are outside the exported symbol table.

The shared wrappers link all 60 placements using checked local calls.
The full pinned USA reconstruction validates all 21 modules and the
existing named import identities.

#### USA torso and arrival callbacks

The resource initializer callback represented by LEVEL_04:166120 has
eight reviewed registrations in Metalis and Dayni Moon. It ignores the
class record and uses the paired accepted local callee controls.

Three 32-byte callbacks at LEVEL_04:166140, 166ED8, and 167780 pass the
state subrecord at +0x11C, +0xAC, or +0x5C and forward the mode. Each has
one reviewed placement in each module. The Metalis placement keeps the
canonical numeric setter name. In Dayni Moon the accepted callback
LEVEL_08:16EED0 provides the local setter control at +0xC. The compiled
control and its pinned packed call both identify 20F0F0. The resolver
also verifies each candidate's own compiler-generated call relocation
and its original packed target before linking.

The pinned compiler and linker reproduce all fourteen placements. The
full USA level gate reproduces all 21 modules and verifies named imports.

#### USA actor wobble and effect callbacks

Three actor callbacks at LEVEL_04:17A920, 17BAA8, and 17CA40 forward the
actor's phase and wobble state at their respective 0x128, 0xD8, and 0x88
subrecord offsets. The independent Dayni Moon caller LEVEL_08:16D8C0
provides both typed call controls. The separate graphics callback at
LEVEL_01:18DD38 checks mode bit nine and forwards the float at state
offset 0x0C. Its Dayni Moon placement uses independently accepted
call sites for both local targets.

The eight producers now register a callback that receives the actor
pointer. Their pinned objects and the modified Dayni Moon call control
are unchanged. The four callback objects reproduce all eight placements
using the original packed call sites and the pinned compiler and linker.
The full USA level gate reproduces all 21 modules.

#### USA multiplayer icon display callbacks

The 48-byte display callbacks at LEVEL_16:11F7B0 and 11F938 reproduce
their five placements each. Both pass a localized text pointer, integer
display ID and the address of a four-word icon table to the renderer.
The display callbacks in the same registration slot use the no-argument
display interface. The five renderers and their five accepted callers
keep their complete object hashes after the declaration correction.

The first icon table has paired accepted C readers in all five modules.
The second table uses an explicit content binding. In each pinned module,
including the reference, its 16-byte SHA-256 matches and the corresponding
aligned block occurs once in its loaded data span. Both routes still
require the compiler and retail HI16/LO16 sites and the pinned whole-level
comparison. All 21 USA modules reproduce exactly.

### Blocker 15

The initial route comparison below describes its measured sample. Current routes are per source, including boot objects using Ps2EeAs.

The assembler is chosen per object. Measured: the pinned GNU `as` is the only one that reproduces
the retail on the boot objects (0 divergence on its twin, 1–2 on the others, about 200 for
`Ps2EeAs`). `config/cflags.txt` therefore carries an `as=NAME` selector next to the compiler
selector; `ee-sdk` needs `-G0` for libm, and `sceKernelGetSystemTimeLow__Fv` is exact only under
`Ps2EeAs`. `li.d`/`dli` is chosen by `cc1` (`mips.c:2377/2383`), not by the assembler — the
earlier "assembler gap" diagnosis is superseded.
On 2 November 2026, a fresh full-object recompilation found 19 more pinned
`Ps2EeAs` hash variants: each differs by one or two bytes only in non-loadable
`.mdebug`, while `.text` and relocations are identical. The profile now names
both complete hashes for 25 measured objects; it does not normalize object bytes.

**Level objects, 13 November 2026.** Rebuilding all 116 accepted level sources
using pinned Ps2EeAs 1.8.19.316 reproduced their canonical Windows object
hashes. Wine 10.0 produced different complete hashes, with every difference
confined to non-loadable `.mdebug`; every byte outside that section, including
code, relocations, symbols and ELF headers, remained equal. The level profile
now records these exact alternatives in `object_sha256_alternates`, bound to
each unchanged source and compiler/assembler route. The canonical Windows
pins are preserved. Unknown variants and stale bindings remain errors; the
compiled objects are never rewritten or normalized. This addresses host
metadata, not an instruction mismatch or a new compiler profile.

On 21 November 2026 the same pinned binary, run on a Windows 10 host through WSL
interop, produced a third complete hash for 194 level objects: one `.mdebug` byte
differs (a register-mask word reads `0x20C0` where the canonical object has
`0x30C0`), and every byte outside that section is equal. On 22 November 2026 the
cause was measured on that host: the bit (`0x1000` of the word) depends on the
Windows environment the assembler starts with, not on the input assembly or the
working directory. Started from the full environment of the calling shell (about
one hundred variables) it is clear; started from a minimal environment
(`SYSTEMROOT` and `PATH` only, or a WSL session launched from one) it is set. No
single variable and no environment size alone flips it, which is consistent with
a read of uninitialized memory. The recorded tables follow different conventions:
every level hash except twenty matches the set bit, and all 50 `ps2eeas` boot
hashes match the clear bit, so on that host the level gate passes from a minimal
environment and the boot gate from the full one. The twenty level objects pinned on
21 November (PR #287) had recorded the clear bit; their `object_sha256` values were
refreshed with `--refresh-bodies` from a minimal environment, and the complete
level gate then passed with all 21 modules exact and no tolerance. When recording a
new `Ps2EeAs` hash, check that the bit agrees with the other hashes of the same
table.

On 27 November 2026, a pinned level assembler invoked through WIBO produced
another complete-object hash for `LEVEL_01_0023B0.c`: two bytes differed only
in non-loadable `.mdebug`, while every other byte, including text, symbols,
relocations and ELF headers, agreed. The same input assembly and pinned binary
executed through native Windows reproduced the existing canonical object.
Use the qualified execution environment before proposing a new hash alternative;
neither clearing metadata nor changing an existing pin is a valid shortcut.

On 27 November 2026, on another Windows 11 host, a complete boot gate on master
88320879b launched from a WSL session failed on `ps2fioCreatePartition` with the
same set bit (`0x20E0` against `0x30E0` in its `.mdebug`). The `.s` input and the
assembler hash were unchanged from a passing 26 November run. On this host the
environment size alone did change the result. Assembling the same `.s` with about
5 KB of Windows environment set the bit. Adding one padding variable of 1,000 or
3,000 bytes cleared it, through `WSLENV` as well; 10 or 100 bytes did not. With the
padding exported, the complete gate passed with every pinned `ps2eeas` boot hash.
The output filename also mattered: a one-character name gave the canonical object
where `ps2fioCreatePartition.o` did not. Both observations fit the
uninitialized-read explanation above. The workaround is a host setting, not a
change to inputs, pins or objects.

#### Boot file I/O and memory-card setup (2 December 2026)

The USA boot links `ps2fioReadFileToBuffer`, `sceDopen`, `sceDevctl`
and `sceMcInit` from their complete C definitions. They account for 1,696
compiled bytes. The memory-card setup preserves both semaphore creations,
the RPC timeout, and cleanup. The file I/O sources preserve the request
sizes, slot ownership and read, close and completion return paths.

The exact SDK 2.9 compiler routes use the pinned GNU assembler.
For the existing SN assembler route, the measured Windows outputs differ
from 27 earlier whole-object pins only in non-loadable `.mdebug` bits.
The original pins were independently recovered from those measured
variations. Both unmodified object hashes are now explicit for each of
those sources. The full boot gate verifies 987 objects, 498,900 bytes of
loaded code and the complete 856,120-byte ELF. The promotion audit verifies
the four new symbol extents and all earlier accepted bodies.

#### Boot disc and file operations (2 December 2026)

Nine distinct routines cover pathname conversion and component lookup,
CD descriptor release and read retry, directory record conversion,
memory-card directory synchronization, and HDD partition size requests.
Original direct caller sites and complete returning extents were checked
for each entry. The C definitions preserve the storage service, width of
each field and error or completion path. The nine compiled bodies supply
1,024 bytes in the pinned USA boot. The complete ELF satisfies the boot
gate, and the promotion audit records each generated function extent.

#### Boot aligned file helpers (2 December 2026)

Seven file and directory operations reproduce 564 compiler-produced bytes.
Their independent direct callers and complete returns establish the body
extents before the next called or named entry. Each original span has one
untargeted zero word supplied by linker alignment. The promotion catalogue
and code map exclude those words from the accepted C byte totals.

The memory-card, CD and file service allocation tables use different slot
sizes and occupancy field offsets. The directory array converter uses the
same status and record layout as its accepted callee. The complete pinned
boot gate checks the entry points, object hashes and full USA ELF.

#### Boot split-radix transforms (2 December 2026)

Eleven distinct C bodies cover the real-transform dispatcher, coefficient
table initialization, forward and backward complex dispatch, and specialized
small transforms. The original callers and helper bindings establish the
single-precision ABI, transform direction, scratch layout and table ranges.
The matching C owns 2,696 compiled bytes. The complete pinned boot gate
checks each span and reproduces the USA ELF.

The coefficient and direction paths were cross-checked against the public
split-radix reference. The package version and attribution are listed in
[the third-party source notices](../../THIRD_PARTY_NOTICES.md#takuya-ooura-fft-reference).

#### Boot management state transitions (2 December 2026)

Seven distinct C bodies cover the pending management state update, the
startup and shutdown paths, and the associated graphics and buffer
setup. Original call sites establish the argument and return contracts.
The bound review distinguishes 788 compiled bytes from three separate
zero alignment words. The strict USA boot gate checks the source and
object pins and compares the complete linked ELF with retail.

#### Boot file-service and RPC initialization (2 December 2026)

Five C bodies initialize CD, memory-card and file-service resources and
forward the device-control request. The worker and independent boot
comparisons cover 972 compiled bytes, three separate zero alignment
words, and the file-service semaphore's 16-byte name pool. The existing
file-service and CD callers use corrected declarations with unchanged
object bytes. The complete pinned USA boot link checks all bindings and
reproduces the full retail ELF.

#### Actor animation and class callbacks (2 December 2026)

Two animation wrappers store the pose index and pass the original integer
and floating-point arguments to the toggle and blend helpers. Each wrapper
has twenty reviewed USA placements. The Metalis and Dayni Moon cleanup
and direction callbacks add four placements and use the reviewed local
callee bindings. The four distinct C bodies account for 424 unique bytes
and 2,432 placed bytes. The 145 corrected caller declarations preserve
their pinned objects. The complete USA gate checks the named imports and
all 21 module images.

#### Boot library math and formatting (2 December 2026)

The single-precision inverse sine core and the original digit-grouping
helper reproduce 1,356 compiled bytes. The inverse sine uses the Newlib
1.9.0 single-precision reference with its port credit and permission
notice. The formatting callers supply an inclusive endpoint for its
read and exclude that position from the copied length. The gate checks
their independent caller roles, the layout word following the inverse
sine and the complete USA ELF.

#### Multiplayer menu updates and actor state (2 December 2026)

The multiplayer menu input handler and descriptor update callback each
have five reviewed USA placements. The actor state transition owns a
48-byte compiler-emitted switch table. The local call and data controls
preserve the original bindings, and five corrected declarations keep their
accepted caller objects byte-identical. The three distinct bodies account
for 1,500 unique C bytes and 5,164 placed bytes. The complete USA gate
checks the named imports, table contents and all 21 module images.

#### Boot module RPC (2 December 2026)

The module version predicate and the module-buffer request account for
660 compiled bytes and one separate zero alignment word. The predicate
checks the original inline and indirect version strings. The request
preserves both reply words, the module buffer field and the original
argument copy paths. The caller now declares the argument buffer as a
pointer and compiles to the same accepted object. The complete USA boot
gate verifies both function extents and the original alias binding.

#### Indexed gadget and level state (2 December 2026)

The gadget upgrade query uses the single-player gadget database in fifteen
USA modules. The matching multiplayer wrapper shape uses a different
database and stays outside the scope. Indexed byte clearing shares one C
body across twenty USA modules. Both functions keep their original signed
word arguments and results. The call and data bindings were checked at
each placement. Forty-seven caller declaration changes preserve the
accepted objects, and the two post-return intervals stay in the baseline.

#### Boot memory-card error correction (2 December 2026)

The ECC generator reads a complete 128-byte block and writes three bytes
using the original 256-entry parity table. The page checker uses the
original per-block check, handles complete blocks, and returns the first
negative result. The two C bodies cover 256 bytes. Each has a separately
verified trailing alignment word. The complete boot gate verifies the
parity-table binding, checker call, and complete USA ELF.

#### Actor callbacks with typed producers (2 December 2026)

The Medical Outpost platform update, Multiplayer 03 switcher phase, and
Dayni Moon marker callback each have one verified USA placement. The
original packed address pairs match the previously accepted producers'
callback types and the dispatcher uses the argument at each site. The
marker callback preserves the original single capacity check for both
markers and the first-use draw registration.

Three Quodrona callbacks retain the original owner-slot argument and
matrix calls. The Dayni Moon callbacks preserve the separate actor-slot
and draw-queue contracts. The existing division-padding compiler profile
reproduces the effect callback's divide schedule. The eight bytes after
that body remain in the baseline.

The Pokitaru and Metalis beam callback shares one C definition and
uses the reviewed local teardown, allocator, registration and pool
bindings. The eight reconciled producer sources preserve their accepted
objects. The ten distinct bodies have eleven reviewed placements.

#### Boot module loader and fixups (2 December 2026)

Ten contiguous bodies validate the module header, search symbol records,
and apply the original relocation and fixup operations. The signed
addends, unsigned short keys and active-byte updates retain their
original roles. The joint link reproduces 2,192 bytes of C and six
separately verified zero alignment words. It preserves the existing
loader call alias and the original module list binding. The complete
boot gate checks the new owners in the USA ELF.

#### USA boot static initialization (2 December 2026)

Thirteen constructor leaves have different registered wrapper calls,
constructor-list entries and 16-byte destinations. The USA boot
symbols and .sndata entries identify each wrapper independently.
Their compiled guards preserve the priority equality and the
nonzero initialization test.

Each isolated pair reproduces the 56-byte body and the 32-byte
accepted wrapper with its original call alias. All thirteen wrapper
objects retain their accepted hashes. The 728 compiled bytes cover
thirteen functions with separate storage at their original addresses.

#### USA level initialization and cleanup wrappers (3 December 2026)

The original SNR2 constructor and destructor drivers resolve their respective
pointer tables through packed relocations. Each reviewed 32-byte wrapper is
registered in one of those tables and calls an already accepted local
initialization dispatcher with selector 1 (initialization) or 0 (cleanup)
and priority 65535. The caller declaration uses the measured two-integer
prototype of its destination.

There are 170 distinct dispatcher-and-selector pairs at 180 locations.
Ten pairs are shared between Giant Clank Metalis and its identical module
in Déjà Vu. The driver table entry, relocation, complete function extent,
and accepted callee role agree at every included location. The normal
pinned C profile reproduces the entire wrapper at each address.

The follow-up reviewed 144 more dispatcher-and-selector pairs at 147
USA placements. For the dispatchers declared with a pointer, every native
entry reference supplies an integer selector from a registered wrapper,
and the corresponding parameter is only tested as a predicate. The C
parameter now reflects that integer ABI. Each corrected source rebuilds
the same accepted object byte for byte. The additional wrappers compile
with the existing pinned settings and retain the original table entries.

#### Registered draw and effect callbacks (2 December 2026)

The Kalidon and Treehouse draw callbacks receive the context and
captured payload from the original render queues. The Mini Grid
callback uses the cell configuration and forwards its original
arguments to the sampler at both reviewed placements. The
registration field retains the signed cell-index argument.

The Quodrona sweep retains the original points, radius and hitbox
state changes. Its accepted installer uses a callback declaration
with the original address label. The target query preserves the
ordered integer arguments and the forwarded floating-point strength
at original accepted callers and the class dispatch.

The multiplayer effect predicate retains the two arguments supplied
by its dispatcher. The Multiplayer 04 point update preserves the
original renderer callback and its stored context, the two queue
registrations and the single capacity check for each pair of points.
Thirty-nine corrected accepted sources reproduce their complete objects
and the original links for all covered placements.

#### Boot terminal, memory-card and SIF state helpers (2 December 2026)

Two terminal ring bodies initialize the capacity, count and cursors
and advance the write cursor with its original equality wrap. The
accepted terminal initializer now uses a ring pointer and retains
its previous object.

Three memory-card dispatcher helpers clear the slot statuses or set
the request detail and substate. The single-player and multiplayer
paths preserve the same original named setter with arguments zero
and one.

Two SIF routines release a request and select the next response-ring
packet. The release preserves flags outside the busy bit and the ring
keeps the original signed remainder. The corrected accepted bind
caller preserves its object and its three named release calls.
Independent USA links cover 332 bytes across the seven functions
and five separately checked alignment words.

#### USA actor and effect updates (2 December 2026)

The reviewed callbacks cover actor state changes, point lookup and
effects, a registered menu action, and the original timer-gated
command. The Dayni Moon callback retains the measured floating-point
argument order and division schedule.

The Giant Clank step callback forwards the signed array index to the
registered handler at both placements. The producer declares the
installed callback using its original address symbol. Its complete
two-function object and both linked ranges agree with the accepted
pins.

#### Boot OSD probe and timer queue (2 December 2026)

The OSD probe retains the original read, temporary configuration,
readback and restoration. Its existing PatchIsNeeded binding still
reaches the probe. The timer helper inserts counters by the original
unsigned deadline and preserves the order of equal deadlines.

The independent links reproduce 236 compiled bytes and one verified
alignment word. The accepted callers reproduce their objects after
the declaration corrections.

#### USA actor registration and local rendering bindings (2 December 2026)

The reviewed callbacks cover the original boxed-volume tests, joint
updates, state registration and the deferred Challax transition. The
Dayni Moon effect setter preserves its state argument. The reviewed
placement ranges end at the complete return sequence and preserve the
following entries.

The shared renderer uses the original packed jump at all nine poses.
Eight local bindings are corroborated by the corresponding accepted
render helpers. Both normalized joint helper families retain their
roles; each accepted declaration correction preserves its object.

#### Boot sound RPC replies (2 December 2026)

The readiness check keeps the original IOP markers, cache operations and
separate synchronous and batch statuses. The synchronous wait keeps the
original buffer-size paths and returns the second reply word, including
after dispatching a pending batch. The original names and data bindings
are retained. The independently compiled accepted callers preserve their
complete object hashes after correcting how they declare or forward the
reply result.

#### Boot REL registry removal (2 December 2026)

The unload path removes the first registry entry for the module and
returns its signed slot index. The body preserves the registry count and
its companion check word. The original SN_LOADED_RELMODS name denotes
the same address as the existing snDllTable binding. The caller, the
complete 88-byte range and the following initialization entry were
checked independently against the pinned USA boot.

#### USA registered actor and effect follow-ups (2 December 2026)

The original actor update slots cover distinct state, volume, rendering
and launch behavior. The two Giant Clank launch callbacks use different
configuration and spin fields, with both placements of each body linked.
The Medical Outpost and Dreamtime state registrars preserve their
original callback slots and named imports. The multiplayer installer
keeps its original address symbol. The reviewed accepted declarations
preserve their complete objects and linked ranges.

#### Boot HDD paths, handles and power-off callbacks (2 December 2026)

The path append and directory scan preserve the original slash pool,
path updates, signed handle release and 64-bit total. A recursive error
retains the original early return. The owner ranges include two verified
alignment words separate from the compiled bodies.

The original power-off startup and teardown retain the thread and
semaphore fields and named callback registration. Five accepted handle
callers keep their complete objects after correcting the discarded
release result. The measured Ps2EeAs variants remain covered by the
existing qualified pins.

The directory identifier helper preserves the original version suffix and
trailing-dot checks and their separate length calls. Its named suffix
binding and four-byte alignment agree with the pinned retail range.

#### USA boot state, graphics and runtime helpers (2 December 2026)

The two boot state entries preserve their separate branch callers and named
transition. The joint update, render masks and particle texture lookup retain
their original field and callback order. The clock helper applies the original
packed-decimal conversion to the unsigned response byte.

The pad snapshot keeps the original interrupt guard, cache range, frame
selection and optional output. Two accepted caller objects remain identical
after adopting the packet declaration. The heap constructor preserves its
priority guard, linker-defined limits and existing registered wrapper.

The variadic formatter uses the measured EE argument area. The filesystem RPC
wrapper preserves the separate completion payload, bounded retry and delay.
The existing file RPC aliases keep their original targets. Ten accepted
formatter and RPC caller objects reproduce their original linked ranges.

The ten compiled bodies cover 1,376 bytes. The six verified alignment words
are outside their function extents.

#### USA linked-object state and collision grid (2 December 2026)

The guarded object predicate returns the low flag bit through the existing
integer caller paths. Its twenty complete bodies share one source. The
separate trailing ranges retain their original baseline ownership. The
fourteen filtered collision grid queries preserve the original normal test,
descent order, and hit outputs, including the four multiplayer bodies with
separate trailing fragments.

The Pokitaru state transition stores the linked object before passing two
byte-valued states. The StoneIdol cleanup preserves its own slot fields and
named `memset` site. The multiplayer countdown keeps
the original two player indices. The attachment callback keeps its original
joint, state test and removal slot. The Ryllus effect keeps its one-shot
latch and the same draw-context ABI across the renderer control sources.
The Giant Clank particle cache retains the original packed key and callback.
The Mirror event uses its fixed divisor and
named `rand` site. The Dayni Moon EnergyBlade and Lamp startup callbacks
retain their distinct class configuration producers. Replayed declaration
corrections keep the original accepted objects and linked placements.

#### USA boot media, cache and I/O (2 December 2026)

The video wait and expansion routines preserve the registered I/O callbacks
and the decoder scratch layout. The size helper produces the nine original
buffer sizes in the order consumed by BinkOpen. Two accepted callback
objects retain their original words and names.

The signed memory clear count and bounded HDD argument constructor reproduce
their original entry and exit behavior. The HDD helper uses its separately
verified nineteen-byte constant pool. The graphics cache checks both paths
returning a list pointer. Its four accepted callers and the provisional
list-size helper retain their original object bytes.

The render-effect constructor stores three zero words, a verified float and
three control bytes through the existing registered wrapper. The memory-card
completion uses the signed result and two observed bytes through a local
view of the existing region symbol.

#### USA actor callbacks and movie dispatch (2 December 2026)

The Metalis coordinate predicate and the three-configuration class
predicate share sources across Metalis, Dayni Moon, and Treehouse. The
two timed class callbacks preserve their respective packed targets and
arguments in both modules. The TrainingBot shrapnel update preserves nine
named imports. The Clone grid reload uses the original owner state and
placement-local calls.

The Pokitaru Crab callback retains its handle and actor state fields.
The arena registrar retains the original producer and callback addresses.
The MedicBot queries use the original point buffer, and the StoneIdol
target search retains its seven entries and return contract. The
multiplayer ElectroSoldier teardown updates its own registration counter.

The Ryllus movie callback retains the original message mode, result
test, and completion context. The twenty movie control variants share the
same normalized source after the declaration review. The two quaternion
callbacks retain their separate class and state-angle producers and the
original argument order. Replayed declaration changes preserve the
accepted objects and their linked bytes.

#### USA collision proxies, particles and channel state (2 December 2026)

The 0x1010 and 0x10 collision proxy callbacks preserve their separate
flag tests, bounds queries, pool selection and unlink behavior. The two
repeated caller placements in each affected module use the same local
binding targets. Each placement checks its own packed and named
relocations. The control sources each have a unique placement in their
module.

The two registered mesh sweep callbacks preserve the original basis
scaling, mesh bounds and integer result. The reviewed producer paths
skip these slots. Both slots and their functions reproduce, and the
recorded dispatcher fixtures also check the branch that calls the
callbacks. The particle walker preserves the original 0x70-byte stride,
post-tested loop, last-record copy and shared active-record slot. The
particle constructor wrapper preserves its owner write and mode byte
and leaves the separate trailing instructions under baseline ownership.

The channel refresh keeps its separately owned switch tables and the
unsigned row query. The original flag update and pickup predicates keep
their observed results and module-specific bindings. The growth-pad
initializer keeps its pool selection, conditional pointer dereference
and final clear, using the measured per-source GCSE setting. Replayed
declaration corrections preserve their accepted objects and placements.

#### USA boot terminal transfer follow-up

Seven boot bodies reproduce their complete instructions under the pinned
`sdk991111 -O2 -G0` profile. Each ends with a named terminal relocation
and has an independently delimited entry. No equivalent body was found
in the 21 USA SNR2 modules. The C startup dispatcher calls the existing
initializers in order and transfers control to the reboot notification
routine. That routine clears two status words and a 512-byte buffer.
The three timer setters have separate hardware register addresses. The
runtime exit calls destructors and cleanup before transferring to `_exit`.
The RPC queue append transfers to `EIntr`. The complete USA boot ELF
rebuild includes all seven functions.

The [RTC wrapper](../../src/boot/sceScfGetLocalTimefromRTC.c) (accepted 23 December 2026) still
has 9 differing words in its 72-byte
body under `sdk991111`, starting at `+0xB84`.
The remaining work is the callee-saved register allocation around the
two timezone queries and the order of the offset arithmetic. The linked
terminal target already agrees.

The frame registration and deregistration wrappers each use one shared
source across the USA boot and all 21 SNR2 modules. An eight-byte function
alignment in the control build moved the level entry points by four
bytes. The pinned SDK compiler uses `-malign-functions=2` for these two
sources and reproduces the original entries and extents. The boot ends
with the 12-byte deregistration body and adds no alignment within
`.text` after that final body.

The level replacements check relocated CRT entry pointers, the zero
initialization of the frame record, CIE/FDE pointer chains and hashes of
the two local runtime targets. Their terminal jump relocations preserve
those targets, and a packed high relocation can share the corresponding
low word with the other wrapper when both refer to the same frame table.
The strict gate rebuilt the complete USA boot ELF and all 21 SNR2 modules
with both wrappers linked.

#### USA boot terminal transfers and streaming routines (2 December 2026)

The RPC register function, file I/O semaphore release, TLB initialization
wrapper and executable loader end in compiler-generated direct jumps.
Each object provides a named final jump relocation, resolving respectively
to `EIntr`, `SignalSema`, `InitTLB` and `_LoadExecPS2`. Separate entry
evidence, reachable delay slots and the absence of external direct edges
to the interiors establish the four compiled extents of 208, 12, 8 and 72
bytes under `sdk991111`. The semaphore release owns one separately checked
zero alignment word. The three existing semaphore aliases still resolve
to its single entry. The observed callers discard the forwarded result.

The 224-byte WAD callback preserves the original refill limit and error
paths. The signed asynchronous wait status and byte-pointer callback
result are measured in the accepted caller objects. The 160-byte ROMVER
reader preserves its early failure return, one-byte reads, descriptor
close and signed date test. The pinned read-only ROM path ignores the
incidental third argument to the original file-open veneer.

#### USA spatial queries and sound callbacks (2 December 2026)

Three spatial query bodies reproduce at 53 placements. The volume test
retains the original inclusive bounds and affine transform. The pinned
GNU assembler moves a branch target past a floating-point hazard word.
Ps2EeAs preserves the original target and the measured per-source
four-byte function alignment excludes the extra padding. The displacement
query and actor-distance query preserve the three vector roles and the
single-precision radius or distance arguments. Independent accepted
callers establish each placement-local target.

Six sound-related bodies reproduce at six separate placements. Their
original call sites, registrations and stored presets establish the two
multiplayer updates, the multiplayer and Medical Outpost callbacks, and
the distinct Kalidon Mungo and Ryllus FloatingCamera setup functions.
The latter two load different presets through the same verified pointer
contract. The named sound lookup and original callback argument slots
are preserved. Accepted caller objects remain byte-identical across the
declaration changes, including the changes combined with earlier reviews.

#### USA boot witness promotion and typed bindings (2 December 2026)

The USA boot review established 42 complete functions and 12,840 compiled
body bytes across memory-card requests, initialization, display and texture
state, module and WAD I/O, and audio and video controls. Fourteen sources
needed corrections to their object, pointer, or callback declarations. Each
correction was compiled with the existing pinned profile and checked in the
complete boot reconstruction.

The memory-card request dispatcher uses a 15-entry absolute switch table
with ten case targets. The 372-byte compiled body and all 60 bytes of table
contents agree with the USA executable. The trailing zero alignment word is
checked separately. The glyph-width routine retains the named relocation to
the glyph lookup entry with the measured byte argument and pointer result.

The two anonymous sound callbacks occupy independent 96-byte and 24-byte
entries. The command dispatcher and the four measured address-load and queue
call sites establish their result handling and 64-bit context argument.
The sound-stop wrapper uses the same callback carrier. Independent level
entries need their own role and placement evidence before promotion.

#### USA asynchronous seek ABI (2 December 2026)

The 112-byte USA boot entry at `0x01EBD9F0` queues a signed 64-bit
seek displacement and returns the enqueue status. The worker publishes
the seek result separately. The target ProDG route uses signed `long`
for this displacement and for the synchronous result. The existing
boot dispatcher, read/write device views and directory-read callback
view use the measured seek signature. A failed lock returns `-1038`.
An accepted request signals the worker and returns zero.

The four corrected boot objects and two corrected REL wrapper objects
retain their pinned bytes. Both REL wrappers retain the named seek
relocations at all 21 USA module placements each. The complete USA
boot ELF and all 21 USA REL images reproduce under their pinned gates.

### USA player-WAD state and transition emitters

The USA boot RCPM load-state update (164 bytes) now uses an unsigned
32-bit subtraction for the state range and a signed level index. The
same index declaration is used by the accepted level-module starter.
The FALL and DREAM speck updates (456 bytes each) use the camera writer's
4-by-4 matrix type and a consistent opaque emitter-parameter record.
They preserve separate camera and particle state with their original
callers and complete extents.

All four rebuilt objects keep their existing pins. The strict boot
gate links all 1,097 witnesses and reproduces the complete 856,120-byte
USA ELF. The alignment word after the RCPM update remains separate from
its 164-byte body.

### USA transition camera callback and matrix updates

The camera callback receives two float pointers, a system ID and context.
It forwards the transition routine's matrix pointer, which the retail
camera caller stores and reads as a 64-byte matrix. The corrected C
declaration and returns preserve the complete pinned callback object.
The SHRINK, FALL and DREAM routines each retain their own destination
matrix and timer. Their 168-byte extents are verified by separate calls,
the return delay slots and a complete pinned boot reconstruction.

### USA boot mailbox and allocation contracts

The mailbox factory and its caller now use signed IDs, as do the getters and message handlers. The C body owns 124 bytes and retains the original error value and 15-slot search.

The VRAM allocator and initializer agree on the unsigned offset and the 19 unsigned totals. The 180-byte allocator keeps the original limit, signed type comparison, and allocation gap.

Every recompiled object retains its previous pin. The strict gate reproduces the complete USA boot ELF.

#### USA Quodrona effect factory contract (LEVEL_10)

The object factory at 07CB88 takes a class entry, an unsigned variant key,
a nullable transform pointer, and a full-width alpha argument. Its result
is an object pointer or null. The accepted callers now declare the same
contract. Existing word-valued wrappers explicitly carry the returned
EE address in a 32-bit word. All 27 revised sources keep their prior object
pins and reproduce their linked bodies.

The 200-byte effect wrapper at 1BBA10 looks up its class, invokes that
factory and applies the selected settings and duration after a non-null
result. It has one corroborated USA placement. The complete pinned level
gate reproduces all 21 modules, including 20,404 named import sites with
no mismatches.

### USA startup and transition sound interfaces

The 168-byte startup routine now uses the reviewed animation cursor-pool
interface. The input record has two 32-bit members. The initializer accepts a
const pointer and unsigned count, and preserves the retail signed bounds on
its two group loops.

The SHRINK, FALL and DREAM sound starters each own a 180-byte body and one
separate zero alignment word. They retain their own asset ID, positional slot
and entry caller. The common constructor receives two flag words, stores their
low bytes in the record and ignores the final byte argument. Its pointer
fields and the shutdown routines use the same positional record type. The
nine rebuilt objects preserve their existing pins and the complete USA boot
ELF matches retail.

### USA Bink and global WAD lookup

The Bink initializer registers a factory returning the six-argument sound
opener used by the video loader. The registration routine keeps the current
opener when the factory returns zero and rejects a replacement while locked.
Both recovered Bink bodies reproduce their full ranges with the pinned GNU
boot profile. The four-byte alignment word after the setter is tracked
separately.

The global WAD lookup and its callers agree on a pointer result. The lookup
checks the transition, loaded player and global headers in that order. The
five packed words resembling interior EE addresses are inside measured DVP
overlays. The SNR2 registration holds the function's real entry address.
All existing objects touched by the interface updates keep their pins.

### USA sound WAD fixup and positional sound

The WAD sound fixup calls the location-aware lookup with a writable location
word, the signature, the sound asset type and the default location. It
returns the sound block after checking the WAD version. Its existing
wrappers keep their original result representation for stored address
words and use the observed four-argument callback signature.

The positional allocator returns the address of a record and can store it
through the supplied optional slot. The GDE playback overload forwards the
integer result from the positional playback routine. The definitions and
callers use opaque pointers at the shared interface and the corresponding
record types in the boot implementations.

The reviewed bodies are 152, 132 and 176 bytes. The allocator's alignment
word is tracked separately. The declaration corrections reproduce all
171 accepted level caller objects and the nine boot objects. The full
USA boot ELF and all 21 USA modules reproduce exactly.

### USA translation-unit vector initializers

The named translation-unit wrappers call 29 separate initialization
entries with arguments 1 and 65535. Each 56-byte body tests the priority
and the initialization flag before storing the four-float default
(0, 0, 0, 1) in its own storage. The complete destination ranges are
disjoint. The entry addresses and the previous return paths were checked
before promoting the sources.

The shape search found 42 copies in the USA boot, including 13 previously
accepted entries. The 29 remaining entries link exactly at their original
addresses and the complete USA ELF rebuild passes with the pinned tools.
The wrappers retain their registered names and their existing objects.

### USA particle exhaust and pool allocation

The Clank and skyboard exhaust emitters use their own engine records,
joint storage and particle emitters. Each body is 180 bytes, with a
separate four-byte alignment word. Their existing callers supply the
joint ranges for the corresponding entity. Both sources use the
measured GNU EE trial route.

The 72-byte pool allocation routines store their requested counts and
allocate storage using their original record strides of 0x8C and 0x2C.
The corresponding level placements were already accepted. The boot
build now links these four reviewed placements and reproduces the
complete USA ELF.

### USA level field-of-view conversion

The 140-byte field-of-view calculation has fifteen measured placements.
It converts the vertical angle through the aspect ratio to a horizontal
angle. The tanf, atan2f and aspect-ratio references retain their
named import identities. Five multiplayer modules already have a
120-byte implementation using a different rounding sequence.

The opt-in gnu-ee-trial-divpad-mulfeed compiler profile preserves the
two padding words before the first division and emits one after the
adjacent single-precision multiply feeding the second dividend. Tests
of an independent division and a multiply feeding the divisor retain
the original padding and object hashes. The profile is selected for
this measured source. All 21 USA modules link exactly.

#### USA boot save and audio pause predicates (3 December 2026)

`MEMCARD_Saving` reads the two bytes written by the memory-card state
setters. Its owned interval contains 52 bytes of compiler output and a
separately verified zero alignment word. `SND_IsATRACPaused` checks the
playing state before reading the pause byte. The accepted caller uses an
integer return for the predicate and passes the same instance pointer
used by the playing query.

The byte-sized aggregate models the original boolean result and preserves
its separate conversion to the integer return value. Both sources retain
their measured object hashes on the pinned compiler profile. Both bodies
are linked into the complete USA boot ELF, with no corresponding body
found in the reviewed SNR2 code intervals.

### Blocker 16

What this toolchain has no spelling for. Measured: 128-bit computed constants (`dsll32`/`or`)
are outside the pinned `cc1`; `add_call` is refused (`MAX_INTEGER_COMPUTATION_MODE = DImode`,
`elf5900.h:33`); `register_precision` segfaults or is ignored; a register-fed `movn` needed the
form in blocker 10. A missing two-`nop` pad is blocker 09, not this entry.
On 12 November 2026, five boot bodies of the sound state layer were measured
(USA `SCUS_976.15`): `SND_LevelInit__Fv`, `SND_MCPShutdown__Fv`,
`SND_LevelShutdown__Fv`, `SND_MCPUpdate__FPC7MATRIX4T0` and
`SND_LevelUpdate__FPC7MATRIX4T0`, 52 to 68 body bytes each, each followed by one
zero alignment word. Each tests `g_SoundCtrl` and, on the unexpected state,
executes a `break` with code 1 before it continues. A scan of the boot `.text`
finds exactly five such instructions, one in each of these bodies; the other
`break` instructions are the compiler's division guard (code 7, 47 sites) and one
unrelated site. **Hypothesis:** the trap comes from a source-level assertion that
this toolchain has no C spelling for. Measured: local rebuilds of the pinned
chain and of `sdk991111` at `-O2 -G0` emit `break` only as the division guard,
so no body reaches its trap (0 exact bodies; one compile per body and per
compiler; `prodg2953` not tried). The rebuilt compiler binaries are not
hash-identical to the pins; they reproduced the pinned object hashes of the
accepted boot sources they were compared on, and no gate was run. The trap is
not the only difference: the two shutdown bodies keep the base of the global in
`$s0` across their call inside a 16-byte frame, which the rebuilt pinned chain
does not do, and `sdk991111` turns the call of `SND_LevelInit__Fv` into a tail
jump the retail does not have. No C is retained in `nonmatching/` for them: a
body without the trap does not preserve the original behaviour. Reopen with a
compiler builtin or source form that emits a code-1 `break`, or with a
maintainer decision on whether this trap is handwritten assembly.

A later isolated probe on 12 November 2026 tried the ordinary C builtin
`__builtin_trap()` with the pinned SN ProDG 3.01 compiler at `-S -O2 -G0`.
It rejected the source with `__builtin_trap not supported by this target`;
no instruction was emitted. The pinned `sdk991111` compiler and a local rebuild
of the pinned chain (not hash-identical to its pins) gave the same diagnostic
on the same three-line source. This rules out that builtin on these routes, not
every possible source form. The five complete bodies were not retried.

On 11 December 2026 the maintainer accepted a compiler builtin for this trap,
as on 18 October 2026 for the `__builtin_rac5_sync` barrier of `sdk991111sync`.
The pinned `gnu-ee-trial-debug-break` compiler is the pinned GNU EE chain plus
`tools/compiler/patches/0056-rac5-resumable-debug-break.patch`, which adds
`__builtin_rac5_debug_break`: one volatile two-word instruction, `break 1`
and its `nop`, that keeps the fall-through. A rebuild from public sources
with `tools/compiler/build_gnu_ee.sh` in its default work directory
reproduces the pinned `cc1` hash; the same build in another work directory
gave a different `cc1` hash, so the binary depends on that path. With
Ps2EeAs supplying the alignment word, the five sources link exactly in the
complete boot gate and are accepted boot C
([#479](https://github.com/OpenRAC/rac5-sm-decomp/pull/479)).

On 23 December 2026 the packed 128-bit tag was measured in the USA boot and its
21 level modules. The boot holds 12 of these blocks, FRONTEND one and each of
the 20 level modules 12, together 253. A block is six instructions, `dsll32`
and `or` three times, that pack four 32-bit values into one quadword register.
The six stand next to each other in all 253. The `sq` of the register follows
at once in 232 of them and two or three instructions later in 21.

110 small C and C++ functions were compiled on 18 routes, 12 with a C compiler
and 6 with a C++ compiler, some with `-frelax-128`: shifts, `or`, sums and
products of 128-bit values, unions, bit-fields, structures returned by value,
constructors, quadword locals written through their address, complex numbers
and builtin functions. 1,135 combinations compile; the others are refused or
call a function for the operation. None gives the block. Where a form keeps the
shift of a zero, `por` copies the value between its 64-bit and its 128-bit
view, and no form stores with `sq` a register that a 64-bit instruction of the
same function wrote.

On 23 December 2026 the project owner allowed small shared inline-assembly
helpers under the rule of OpenRAC/rac1-decomp and OpenRAC/rac2-decomp
([scope](../gates/boot-match-scope.md)). The form of the tag helper
`qpack()` was measured on 20 sources of the retail command line, 9 of level
modules and 11 of the boot. Each source was compiled with five forms of the same
six instructions. 18 of these sources are accepted. The other two, those of
`LEVEL_01:0x088350` and `SKIN_DrawMesh`, had the test that is described below
and were held until the rule of the mark came. `LEVEL_01:0x0346E8`, `LEVEL_01:0x0999B0` and `func_01E79510` became
exact later the same day, with the accepted form only.

| Operands and qualifier of the block | Exact sources |
| --- | ---: |
| Result is also an input that nothing sets, volatile (the accepted form) | 20 of 20 |
| The same, not volatile | 1 of 20 |
| Result is an output that shares no register with a word, volatile | 2 of 20 |
| The same, not volatile | 0 of 20 |
| Result is a plain output, volatile | 0 of 20 |

The unset input is what retail shows. A value that nothing sets exists from the
start of the function. Where calls come before the tag it therefore needs a
saved register, and retail saves that register with `sq`.

Four other measurements of the same day settled further differences:

- **Return type of a callee.** `DrawReferencedStripData` had three words left,
  two instructions in another order before its first call. They disappear when
  `SYSTEM_ActivateMicrocode` is declared with its accepted result `int` instead
  of `void`.
- **An index that is only ever set to 0.** In `LEVEL_01:0x088350` and
  `SKIN_DrawMesh` the packet command compares a pass index with the pass count
  of the material. Retail loads 0 into a register for the comparison and, in the
  level copy, keeps the constant of command 0x9B although nothing branches on
  it. Both follow when the index is a variable that the material, mask and 0x9B
  commands reset (in the boot, the material command alone).
- **Size of a hash table.** The two spill slots of `LEVEL_01:0x08F498` follow the
  bucket count of the compiler's expression table, which grows with the
  instruction count before the global common subexpression pass. A source with
  the same operations, split into other statements and helper functions, gives the
  retail slots.
- **An unset word passed by address.** `dlib_displist_send_dma` writes the fields
  of its channel control word through a pointer parameter of an inline function.
  With the same assignments on the local variable itself, 23 words differ.

`LEVEL_01:0x088350` and `SKIN_DrawMesh` are exact only when they test the end
flag once more behind their command loop, `if (done)`, and retail shows no
instruction of that test. The test has a
[mark](#usa-level-functions-accepted-with-the-rule-of-the-fakematch-mark-23-december-2026).
Without it six words differ in each. The
compiler computes the address of `g_cntTag` before the loop when every exit of
the loop reaches the last flush; retail computes it again
([details](#usa-functions-that-call-the-reviewed-ee-helpers-23-december-2026)).

All 253 tags now stand in accepted C, 21 of them in these two functions.
`LEVEL_01:0x08A0A0` has a 48-byte copy, which uses `$t0` to `$t2` and a `nop`
between the loads and stores, at one place in each level module and nowhere in
the boot. It is a [marked
block](#usa-level-functions-accepted-with-the-rule-of-the-fakematch-mark-23-december-2026)
there. The 16-byte save of `$s1` and the larger frame for it need a second
mark; without that one 20 words differ. RAC1 and RAC2 copy one quadword through `$v0`. Their versions of
the SIF library do not store `$gp` where the functions of this game do, so they
have no helper for it. OpenRAC/rac3-decomp has some in `include/cpu.h`, which 15 boot
functions [use here](#usa-boot-functions-that-call-the-helpers-of-rac1-rac2-and-rac3-23-december-2026) since the same day.

### Blocker 17

Compiler profiles and their measured effects. The boot carries three compilers: the pinned
reconstruction (8-byte save stride), a Sony 2.9-ee build (`sceCdSyncS`) and SN 2.95.3
(`ps2fioDopen`). Accepted level sources select `pinned`, `gnu-ee-trial`,
`gnu-ee-trial-divpad`, `sdk991111` or `sdk991111sync` in
`config/levels/body_sources.tsv`; `sdk-divpad`, `astra` and `ee991111b` remain
trial profiles. A compiler is chosen per source with measured cause and a
complete-program check. On 2 November 2026, retained C for
`LEVEL_03.REL:0x110C00` and `LEVEL_09.REL:0x0B04E0` became exact under
`sdk991111` (the latter also needed its second call's third zero argument).
The same profile left 498 other retained C bodies nonmatching in a 500-body
comparison, so these two results do not justify a global compiler switch.
Regenerate `progress/status.json` after changing source profiles.

**ProDG on level sources, 22 December 2026.** The unmodified `prodg2953`
compiler with `-O2 -G0 -fopt-stack`, with or without `-g`, gives the accepted
code for 1,117 of 1,200 random accepted level sources. Try it early on an open
body. The [measurements and their limits](../compiler/compiler-status.md#the-prodg-compiler-on-level-sources-22-december-2026)
are in the compiler status.

**R5900 assembler recipe, 27 November 2026 ([PR #307](https://github.com/OpenRAC/rac5-sm-decomp/pull/307)).**
The public `r5900-mfc1` rebuild retained a top-down expansion of some 64-bit
immediates that differed from the pinned assembler. Patch `0009` restores GNU's
generic expansion for this route, with patched-source SHA-256 `afc3bc78…`.
The rebuilt assembler reproduces the complete recorded object hashes for all
271 current sources, including the 54 added since the initial 217-source check.
The default assembler, source flags, object hashes and binary pin are unchanged.
The rebuilt binary itself differs from its pin, so this regression check stays
non-qualifying and adds no matching credit. See the
[rebuild recipe and scope](toolchain.md#rebuilt-tools-have-other-hashes).

Retained boot attempts and type reviews of 15–17 November 2026 that used these profiles are
kept in the dated log under
[Retained USA boot attempts and reviews](#retained-usa-boot-attempts-and-reviews-1517-november-2026).

### Blocker 18

The [material update registration](../../src/levels/shared/MATERIAL_RegisterForUpdate__FP12Material_PS2.c) uses one 320-byte source for the USA boot and nineteen numbered level modules. The pinned Ps2EeAs route emits the comparison constant in integer registers. In the levels, accepted reset and update routines identify the counter and list. The function-name catalogue and body hashes independently identify the module-local `fptodp`, `dpcmp` and `dpsub` helpers. Their packed call sites are checked at every placement.

The [two-slot update](../../src/levels/shared/LEVEL_16_1167A0.c) uses a 276-byte C body at five USA placements. Ps2EeAs appends one zero word; the level gate checks that the word has no incoming reference and leaves it outside counted C. The accepted slot registration identifies the state table and its address-taken callback in each module. The linked sound call preserves the observed integer and floating-register argument order.

Body boundaries, `next_label` and alignment. Measured: a compiled prefix or a `next_label`
interval does not prove a complete function. A body is measured on its declared extent; a body
that runs into the next function's entry is not a witness for those bytes. An alignment word
that the retail keeps (`ALIGN(8)`, one zero word) is admitted by the verified-alignment rule and
is not counted as body bytes. Distinct-sized bodies on the same bytes are distinct entries.
Fourteen boot bodies promoted on 2 November 2026 end before their next code label;
each has a normal return, no direct branch from its body into the remaining
interval and no direct edge from outside into its interior. The later bytes
stay in the assembly baseline and receive no C credit from that body.

**USA boot Spiral boundary, 15 November 2026.** The retained
`Spiral_EmitJoint__FP12Spiral_GroupPC12Spiral_Pointb` body occupies
`0x01E754C8..0x01E755CC` (260 bytes), followed by one zero alignment word.
Its temporary replacement ends at `0x01E755D0`; the further stack adjustment
and zero word through `0x01E755D8` remain unexplained baseline bytes.
Do not claim that entire next-label interval as a 272-byte C body.

**USA boot quaternion boundary, 15 November 2026.** The named matrix
conversion at `0x01E77F00` returns through `0x01E77FB8` (184 bytes), without
an outgoing edge into its 56-byte nonzero tail. That tail has a distinct
entry at `0x01E77FB8`, called by the accepted static initializer wrapper
at `0x01E77FF0`; it remains in the baseline. There is no direct outside edge
to the conversion's interior. The 240-byte next-label interval therefore
does not describe a 240-byte matrix conversion body. A further aligned
absolute-word scan of nonexecuting boot sections found only `.sndata`
references to the conversion entry and static wrapper, none to the body's
interior. This does not exclude constructed pointers or relocated level
references and is not a universal indirect-entry proof.

**Boot sound internal entries, 13 November 2026.** The 2,160-byte next-label
interval of `SND_StopATRACInstance__FP13ATRACInstance` is not one function.
The retained [12-byte setter](../../src/boot/SND_StopATRACInstance__FP13ATRACInstance.c) (accepted 21 December 2026)
and seven address-named C candidates at `0x01E92AB0`, `0x01E92D78`,
`0x01E92DE8`, `0x01E92E48`, `0x01E92E60`, `0x01E92E98` and `0x01E932D8`
reproduce 656 compared bytes in independent SN links using rebuilt GNU EE
tools with `-O2 -G0`. These are local witnesses, not accepted C. Direct calls,
callback-address construction and independent returns corroborate separate
entries; they do not exclude other indirect entries. The nonzero eight-byte
gap at `0x01E92D70` remains unassigned in the assembly baseline.

An isolated trial added the setter and the unpadded candidates at `0x01E92DE8`,
`0x01E92E48`, `0x01E92E98` and `0x01E932D8`: five C objects supplying 356
compiled bytes. The standard boot gate recompiled all 718 objects and reproduced
the complete 856,120-byte ELF exactly, including the full code and load image.
It ran with `--unpinned-tools` and reported `qualifying_tools: false`; no C was
promoted. The committed profile and generated catalogue retain their existing
scope pending a qualifying integration run. The unassigned gap stayed in the
assembly baseline throughout the trial.

The current boot catalogue requires an anonymous body to fill its owner span
exactly. The 140-, 108- and 52-byte candidates at `0x01E92AB0`, `0x01E92D78`
and `0x01E92E60` each have a following zero word and remain outside that gate.
Reopen their integration only with a reviewed anonymous-boundary and trailing-word
protocol; do not enlarge their body extents to absorb those words. Callback
registration stores a 32-bit function address and a 64-bit payload. The retained
callback `long` parameters are measured ABI carriers (64 bits on these rebuilt
compilers), not recovered original declarations. A static trace through the
same alternating callback banks reaches the indirect call at `0x01E94808`,
which supplies a 32-bit result and a 64-bit payload. This corroborates the
reconstructed calling convention; original source types and signedness still
require review. Positional-record iteration supports
a `0x58` stride; the larger trailing padding in a private caller sketch is not
evidence for a shared layout. Promotion requires the qualified complete gate
and semantic review of the chosen extents and contracts.

**ATRAC callback entries and trailing alignment, 6 December 2026.** A
separate review on `c9f8ba9ea` found closed control flow for all four bodies
and one zero word immediately after each final return and its delay slot.
The audit found no incoming direct edge into their interiors or trailing
words. The aligned pointer scan of allocated non-code boot sections found
no references to these words. The nonzero gap before `0x01E92D78` remains in
the assembly baseline.

| Entry | Body bytes | Alignment word | Independent entry evidence |
| --- | ---: | --- | --- |
| `0x01E92AB0` | 140 | `0x01E92B3C` | Five direct calls |
| `0x01E92D78` | 108 | `0x01E92DE4` | `snd_PlaySoundVolPanPMPB_CB` call at `0x01E91B80` |
| `0x01E92E60` | 52 | `0x01E92E94` | `snd_SoundIsStillPlaying_CB` call at `0x01E922FC` |
| `0x01E92F40` | 124 | `0x01E92FBC` | Three direct calls |

The callback sites take the entry address as an argument to the named
registration function. The dispatcher at `0x01E94808` supplies a 32-bit
result and a 64-bit payload. The checker verifies the two measured
registrations and keeps the existing return, alignment and incoming-edge
checks. The scan does not rule out arbitrary computed references.

Default GNU EE reproduces the first three bodies. The pitch helper needs
`gnu-ee-trial-divpad`; it emits the two pre-division padding words. With the
four objects and the assembly baseline, the complete USA BOOT ELF reproduces
all 856,120 bytes. These four compiled owners account for 424 body bytes.
The complete local boot gate passed with 1,177 exact
objects and the exact ELF. The regenerated witness catalogue adds these four
entries. The pinned full-profile qualification remains pending.

Declaring the positional callback with the dispatcher argument types in
its accepted caller leaves the complete compiled object equal to the
recorded hash. The two callback bodies explicitly narrow their 64-bit
payload to the 32-bit PS2 pointer width, with identical linked bytes.

**Internal join versus trailing alignment, 13 November 2026.** The retained
[148-byte body at LEVEL_16:0x16BB98](../../src/levels/16_multiplayer_01/LEVEL_16_16BB98.c)
differed at the word at `+0x28` in all sixteen reviewed placements. The
compiled internal join is at `+0x48`, while retail enters at `+0x44`. Both
GNU and SN outputs retain that internal difference. SN can additionally
produce a 148-byte function symbol in a 152-byte text section whose last
four bytes are zero and agree with the original padding. Admitting that tail
alone would therefore not make this body match. Twenty accepted caller
sources also declare incompatible argument/return contracts. Reopen with a
new, measured source or toolchain explanation for the internal join and a
coherent caller graph; neither equal length nor tail trimming is a remedy.

A subsequent isolated check on LEVEL_16:16BB98 tested the GNU assembler
modes -g, -O0 and -O with unchanged compiler output. Each kept the 148-byte
size and the single difference at +0x28. The C do-while and explicit-continue
forms gave the same result. Removing the loop reduced the body to 120 bytes,
with 34 differing words.

**Loop entry before alignment padding.** The combined-tree GNU compiler
configuration retains its assembler alignment probes and emits `.p2align`.
The GNU assembler then keeps the branch entry before the padding, as in the
original multiplayer code. A minimal test placed the label at byte 20 with
`.p2align` and at byte 24 with `.align`. This difference accounts for the
branch word at `+0x28` in all sixteen placements. Seventy accepted short
control objects also reproduce with this configuration in an isolated check.

The four roles call separate reproducible predicates and actions. They
cover proximity fading, distance checking, resource search and pending
link slots across the four multiplayer modules. Eight native callers
forward the incoming actor argument without rewriting it. The revised
callers state that argument explicitly, and all 20 edited caller objects
and eight edited predicate objects preserve their accepted bytes. The
pinned USA boot and level gates pass with this compiler selected for the
sixteen multiplayer placements.

## Closed walls

| Wall | What lifted it |
| --- | --- |
| The prologue save order | the retail saves general-purpose registers before floating-point ones; reverting the RAC2 "increasing saves" option and separating the two `reorg` hooks is the `gnu-ee-trial-divpad` profile (PR #97) |
| R5900 division padding on the measured libm routes | Two `nop` before each measured single-precision division. See the boot counterexamples under [blocker 09](matching-blockers.md#blocker-09). |
| A body with a placement-specific absolute address | Use the measured per-placement binding, with separate sources where the resolver cannot express the address. See [blocker 14](matching-blockers.md#blocker-14). |
| Two candidates claiming one placement | every candidate source is replayed at that placement; the first claim is not necessarily the one that reproduces the retail |
| A named call the loader patches | Preserve the import name at the call relocation, including at sites linked to zero. See [blocker 13](matching-blockers.md#blocker-13). |
| The 184-byte quaternion-to-matrix body | naming the nine products explicitly, in the order that fixes the allocation (`src/levels/shared/LEVEL_06_119B10.c`) |
| The 416-byte `Quat_Slerp` body | the byte-identical twin in the boot gives the routine its name and prototype; the new profile reproduces the prologue order and the division padding (PR #97) |
| Three of the twelve bodies above 412 bytes | a `VEC3` read instead of `VEC4`; pointer copies before the null test with matrix rows sixteen bytes apart; and one was a **profile** wall — the unchanged retained source gives 512 exact bytes under `gnu-ee-trial-divpad` |
| The `ldl`/`ldr` aggregate copy class | the `ldl`/`ldr` pair is a four-byte-aligned aggregate copied by structure assignment; 469 placements proved (PR #103). The float copy itself is field by field (blocker 08) |
| The 64-byte copy of `FRONTEND.REL:0x0061C0` | four separate quadwords; `lq`/`sq` come from a scalar `TImode`, and the global is named directly |
| The sixteen-bit accessor and stub families | one authored source carried at every placement that holds the same bytes, each placement proved on its own |
| Record initialization with `powf` | A new 472-byte C form reproduces 50 USA bodies at 51 placements. Keep the 16-byte head and the 64-byte record as separately named globals, and retain a pointer to the record across both `powf` calls; this reproduces the retail register lifetime and save order under `gnu-ee-trial`. The per-level colors and float constants are measured separately (4 November 2026) |
| Block-move loop count and larger record initializers | A source-specific `gnu-ee-trial-divpad-blockmove` compiler profile fixes an RTL short-loop count that inserted two unnecessary `nop` words in 32-byte aggregate copies. It reproduces 41 further USA C bodies on 42 placements (22,020 distinct-source bytes): the earlier 536-byte near miss at `LEVEL_01:0x033E58`, its 540-byte sibling family, and four 528/532-byte bodies. The old 536-byte C linked at 544 bytes with its first difference at byte 16 under the base divpad profile; with the measured patch it links exactly. The original compiler remains pinned, 140 prior divpad objects retain their hashes, and two complete 21-module gates pass (4 November 2026) |
| Boot GCC runtime library | on 13 November 2026 the nine remaining boot `libgcc` functions (`__divdi3`, `__moddi3`, `__udivdi3`, `__umoddi3`, `__muldi3`, `__fixdfdi`, `__do_global_dtors`, `__do_global_ctors`, `__unpack_f`; 6,836 body bytes) are exact from GCC's own `libgcc2.c`/`fp-bit.c` text as OpenRAC/rac1-decomp vendors it, under `sdk991111 -O2 -G0` (`__unpack_f` also under the pinned chain). Five need `longlong.h`'s original MIPS `umul_ppmm`, which AGENTS.md now allows as RAC2 does. Write such a function as the upstream module, not as rewritten C |

## What is left

At the 29 November 2026 snapshot (PR #323) (`progress/status.json`), the level scope is **82,777 measured
placements** of 10,414,272 placement bytes carried by **65,503 sources**, and many bounded
candidates remain outside the accepted scope. The boot keeps **864 accepted functions** covering
119,008 of 498,900 bytes of `.text`. [Original assembly](#original-assembly-classification-26-november-2026)
(98 boot units and 2 level shapes in `config/handwritten_asm.tsv`) is counted apart from C. The remainder of this section records earlier dated additions.
The eight newly accepted bounded families contribute 241 distinct C bodies
and 252 placements (35,536 distinct-source bytes); their zero alignment tails
are excluded. The 212-byte wrappers pass x/y/text and two scales in the
retail registers, but the callee's original formal C parameter order is not
uniquely recoverable from the ABI. The six pointer roles in the 68-byte helper
family and some callee types in the 128-byte vector family remain provisional.
The accepted 40-byte `LEVEL_01:0x123DC8` wrapper now passes its output pointer
explicitly while retaining the same compiled object and retail bytes.
Six further bounded families (120, 168, 780, 680, 228 and 864 bytes) add
**112 C sources, 115 placements and 41,692 distinct-source bytes**; their
zero alignment tails are excluded. Fifty-nine already accepted C definitions
also now make implicit call arguments or returns explicit without changing
their pinned objects or linked retail bytes. Other source-level ABI contracts
remain under review even where the compiled bytes match.
Four more bounded families (132, 100, 300 and 176 bytes) add **70 C sources,
73 placements and 12,584 distinct-source bytes**. Their accepted C retains
the measured data relocations and named `sqrtf` imports. Additional accepted
wrappers now pass their consumed GPR and FPR arguments explicitly, without
changing their pinned objects or linked retail bodies.
The 983 linked boot C bodies cover 155,088 bytes including alignment. The profile
files and their patches are the only place where a toolchain change is allowed
to move a body.

## Provenance

Issue #98 was the living wall register from the boot work to October 2026. Its body and comments
remain on GitHub as dated history, including the measurements that later entries corrected. This
document supersedes it as the active register. The maintainer imported the open and closed walls
on 23 October 2026, added the measurements recorded up to that date, and keeps the counts above
in step with `master` at the time. Issue #99 remains the only reservation board.

## Dated measurement log

These entries record earlier attempts and additions in their original order. Use the index to jump to a family or search by symbol or placement.

- [Level C forms extended to further placements (2–4 November 2026)](#level-c-forms-extended-to-further-placements-24-november-2026)
- [Retained module C attempts (4 November 2026)](#retained-module-c-attempts-4-november-2026)
- [Further frontend C attempts (4 November 2026)](#further-frontend-c-attempts-4-november-2026)
- [R5900 quad-save level prologues (4 November 2026)](#r5900-quad-save-level-prologues-4-november-2026)
- [Further level C attempts (4 November 2026)](#further-level-c-attempts-4-november-2026)
- [Corrected level-call hypotheses (4 November 2026)](#corrected-level-call-hypotheses-4-november-2026)
- [Additional retained near misses (4 November 2026)](#additional-retained-near-misses-4-november-2026)
- [Named import calls in accepted level bodies (4 November 2026)](#named-import-calls-in-accepted-level-bodies-4-november-2026)
- [Qualified compiler-generated local multiplication (5 November 2026)](#qualified-compiler-generated-local-multiplication-5-november-2026)
- [Bounded frontend C attempts of 64 bytes or less (5 November 2026)](#bounded-frontend-c-attempts-of-64-bytes-or-less-5-november-2026)
- [Short raw-identical level-body candidates (5 November 2026)](#short-raw-identical-level-body-candidates-5-november-2026)
- [Short local data relocations (5 November 2026)](#short-local-data-relocations-5-november-2026)
- [Bounded USA short-body near misses (November 2026)](#bounded-usa-short-body-near-misses-november-2026)
- [Further bounded USA short-body blockers (November 2026)](#further-bounded-usa-short-body-blockers-november-2026)
- [Later bounded USA short-body measurements (November 2026)](#later-bounded-usa-short-body-measurements-november-2026)
- [USA bounded bodies of 68–76 bytes (9 November 2026)](#usa-bounded-bodies-of-6876-bytes-9-november-2026)
- [USA bounded bodies of 61–120 bytes (9 November 2026)](#usa-bounded-bodies-of-61120-bytes-9-november-2026)
- [USA bounded bodies of 100–200 bytes (9 November 2026)](#usa-bounded-bodies-of-100200-bytes-9-november-2026)
- [Prototype review of the held 61–200-byte bodies (9 November 2026)](#prototype-review-of-the-held-61200-byte-bodies-9-november-2026)
- [Retry passes over open forms of up to 200 bytes (9 November 2026)](#retry-passes-over-open-forms-of-up-to-200-bytes-9-november-2026)
- [USA bounded bodies of 201–600 bytes (9 November 2026)](#usa-bounded-bodies-of-201600-bytes-9-november-2026)
- [Bounded USA level source updates (13 November 2026)](#bounded-usa-level-source-updates-13-november-2026)
- [USA bodies of at most 200 bytes (14 November 2026)](#usa-bodies-of-at-most-200-bytes-14-november-2026)
- [USA bodies of 201 to 400 bytes (21 November 2026)](#usa-bodies-of-201-to-400-bytes-21-november-2026)
- [USA bodies of 801 to 1,500 bytes and near-miss retries (22 November 2026)](#usa-bodies-of-801-to-1500-bytes-and-near-miss-retries-22-november-2026)
- [USA bodies of 401 to 800 bytes (22 November 2026)](#usa-bodies-of-401-to-800-bytes-22-november-2026)
- [Sister-decompilation twins (22 November 2026)](#sister-decompilation-twins-22-november-2026)
- [Shared GNU saved-register lookup (29 November 2026)](#shared-gnu-saved-register-lookup-29-november-2026)
- [Retained USA boot attempts and reviews (15–17 November 2026)](#retained-usa-boot-attempts-and-reviews-1517-november-2026)
- [USA boot bodies of 112–444 bytes (17 November 2026)](#usa-boot-bodies-of-112444-bytes-17-november-2026)
- [USA boot bodies of 164–472 bytes (26 November 2026)](#usa-boot-bodies-of-164472-bytes-26-november-2026)
- [Retained USA boot near misses revisited (28 November 2026)](#retained-usa-boot-near-misses-revisited-28-november-2026)
- [Original assembly classification (26 November 2026)](#original-assembly-classification-26-november-2026)
- [Original assembly behind accepted bodies (23 December 2026)](#original-assembly-behind-accepted-bodies-23-december-2026)
- [Original assembly counted as finished (23 December 2026)](#original-assembly-counted-as-finished-23-december-2026)
- [Code that only steers the compiler (23 December 2026)](#code-that-only-steers-the-compiler-23-december-2026)
- [USA level sources and call contracts (26-27 November 2026)](#usa-level-sources-and-call-contracts-26-27-november-2026)
- [Context-assisted structural search (27 November 2026)](#context-assisted-structural-search-27-november-2026)

### Level C forms extended to further placements (2–4 November 2026)

These rows stood in the closed-walls table until 26 November 2026. Each records C forms that
reproduced further USA level placements, checked by the complete module gate.

| Forms | Result |
| --- | --- |
| Twelve-byte scalar global accessors | `return D_<address>;` or `D_<address> = value;`, with the address recovered by `page << 16` plus signed low immediate; 498 distinct C sources reproduce 528 USA level placements, each checked by the complete module gate (2 November 2026) |
| Four short level body forms | A nonzero global test, a plain call wrapper, a wrapper passing zero first, and a pair of zero stores compile directly from C; 500 distinct sources reproduce 677 USA placements after excluding one self-calling wrapper that the compiler folds differently (2 November 2026) |
| Plain 28-byte call wrappers | `void f(void) { target(); }` reproduces 500 further distinct USA level bodies with a frame, return-address save and restore, and one call; self-calling variants are excluded because the compiler folds their control flow (2 November 2026) |
| Short call wrappers with arguments | Three C forms pass zero, a named module-global address, or that address plus the caller argument to one address-named target; 500 distinct bodies reproduce 530 USA placements (2 November 2026) |
| Scalar byte and word accessors | Typed external globals reproduce byte getters/setters, word setters, boolean getters, zero stores and immediate setters; 500 distinct C sources reproduce 533 further USA placements (2 November 2026) |
| Additional short call and indexed-data forms | Typed C for two successive calls, indexed global words, a call through a loaded global pointer, and previously proved short argument wrappers reproduces 500 distinct bodies at 510 USA placements (2 November 2026) |
| Further scalar and constant-call forms | Zero-byte stores, loads through a global pointer, boolean byte and zero tests, wrappers passing an immediate, indexed global stores and other short accessors reproduce 500 distinct C bodies at 523 USA placements (2 November 2026) |
| Medium local-record and call forms | Six typed C forms with local records, two calls, masked arguments, stride-indexed data and return-after-call behavior reproduce 500 distinct bodies at 556 USA placements. A separate 112-byte packed-argument body remains uncounted after three register-allocation variants (2 November 2026) |
| Argument shifts, stored results and conditional state initialization | Three C forms reproduce 158 further bodies at 165 USA placements. The 44-byte and 72-byte forms use the pinned compiler; the 80-byte state initializer is exact under the already qualified `sdk991111` profile, while the pinned and `gnu-ee-trial` profiles use a different stack frame (2 November 2026) |
| Timer records and floating-point clamps | A 56-byte indexed timer record with a 16.667 ms to frame conversion, and a 0.01f threshold followed by a zero clamp, reproduce 74 further bodies at 75 USA placements. Both use the pinned compiler and follow source forms already accepted at other level placements (2 November 2026) |
| Frontend state, on-demand init and halfword reads | Three accepted C forms extend to 117 additional USA bodies at 123 placements. The state transition and indexed halfword read use the pinned compiler; the 64-byte initializer is exact under the existing `sdk991111sync` profile, which supplies its frame size and call scheduling (2 November 2026) |
| Medium state updates and initialization | Three already accepted C forms extend to 62 USA bodies at 64 placements: state updates, record reset and resource initialization. The 232-byte record form needs its per-level float constant and byte-field offset measured rather than copied from another placement (2 November 2026) |
| Medium record, matrix, vector and effect forms | Four already accepted C forms extend to 72 additional USA bodies at 72 placements. The 208-byte effect setup requires the existing `gnu-ee-trial` compiler profile for the retail prologue and floating-point save order; the other forms use the pinned profile (2 November 2026) |
| Larger matrix, callback, state-copy and vector-angle forms | Four accepted C forms extend to 73 further USA bodies at 74 placements. The vector-angle form uses the existing `gnu-ee-trial-divpad` profile for retail division padding; other forms use the pinned compiler (2 November 2026) |
| Further state copies and vector midpoints | Two accepted C forms extend to 36 further USA bodies at 56 placements. The midpoint form is shared byte-for-byte across several levels; every placement is checked separately while the source earns unique-byte credit once (2 November 2026) |
| Reused C forms across level modules | Existing typed C forms extend to 732 further USA bodies at 751 placements. Each new source and placement is checked independently; the complete-module gate catches named local calls that an isolated probe accepts. Thirty-eight such calls use their measured address-named target so the full linker can resolve them (4 November 2026) |
| Additional exact C forms | Existing typed forms extend to 629 more USA bodies at 675 placements. Each source's undefined symbols were checked against every target module before the complete gate; 46 extra placements share a byte-identical body and earn unique-source credit once (4 November 2026) |
| Remaining known C forms | Previously accepted typed forms extend to 877 further USA bodies at 939 placements. All 62 extra placements of shared bodies are exact independently, and every new object resolves against its target modules before the complete gate (4 November 2026) |
| More record-initialization forms with `powf` | Four typed C forms of 308, 420, 436 and 464 bytes reproduce 55 further USA bodies at 55 placements (22,712 distinct-source bytes) under `gnu-ee-trial`. Each form uses a separately named head and record, initializes a local record and copies it after two `powf` calls. Within each structurally identical group, the varying head, record and optional data addresses were extracted per module; every linked placement and all 21 complete modules were checked (4 November 2026) |
| Additional named record forms | Existing `gnu-ee-trial` compiles 44 further C sources at 45 USA placements (14,016 distinct-source bytes), including 252- and 268-byte records. Initial zero-address call placeholders were corrected to the retail `memset`, `cosf` and `sinf` import names before promotion; all 127 new placements passed an import-identity audit and both complete-module gates (4 November 2026) |
| UI initialization families | Two related 1,120- and 924-byte C forms reproduce 38 further sources at 40 USA placements (38,836 distinct-source bytes) under `gnu-ee-trial-divpad`. A common callee's return type is `int`, supported by both retail return paths; correcting the 1,120-byte declarations preserves every exact object. LEVEL_15/21 share one source per form, each linked independently. Return/delay slots and following zero alignment words were reviewed separately (4 November 2026) |
| Further 632-, 644- and 192-byte C families | Three typed C forms reproduce 77 additional USA sources on 81 placements (32,184 distinct-source bytes). The 632-byte form retains both named `memset` imports; the 644-byte form keeps its 18 named imports and three local calls; the 192-byte form keeps six local calls. Four extra placements reuse an identical source and are checked separately. The 644-byte bodies' trailing zero alignment word is excluded from C credit. Each source and placement passes two complete 21-module gates (4 November 2026) |
| Additional known C forms | Four previously accepted forms extend to 54 further USA bodies at 55 placements. Address-named and file-scope symbol aliases are retained only where the compiler produces the exact body and every target module resolves them (4 November 2026) |

### Retained module C attempts (4 November 2026)

These USA frontend and level sources are useful hypotheses, retained in
`nonmatching/levels/` without C credit. Each result is from an isolated linked
comparison against the stated candidate extent. The complete-module gate has
not accepted any of them, and structurally similar placements elsewhere have
not been claimed.

| Source and candidate extent | Profile and linked result | Next useful check |
| --- | --- | --- |
| [`FRONTEND.REL:0x00A150`](../../src/levels/frontend/FRONTEND_00A150.c) (accepted 22 December 2026), 1,168 bytes | Pinned GNU EE: 1,116 bytes; first difference at body byte 8. The one call and eight branches are present in both, but the candidate is 52 bytes short. | Review packet-construction field types, live ranges and the full frontend boundary before extending to levels. |
| [`FRONTEND.REL:0x00DD40`](../../src/levels/frontend/FRONTEND_00DD40.c) (accepted 22 December 2026), 1,896 bytes | Pinned GNU EE: 1,800 bytes; first difference at body byte 260, initially a branch displacement; first different code shape at byte 308. | Reconstruct text-wrap control flow and local variable lifetimes; confirm other module boundaries separately. |
| [`FRONTEND.REL:0x016200`](../../src/levels/frontend/FRONTEND_016200.c) (accepted 22 December 2026), 1,924 bytes | `gnu-ee-trial-divpad`: 1,736 bytes; first difference at body byte 92. The C retains the order of 74 call targets but only 18 of the reference's 21 branches. A separate zero alignment word follows each reviewed body and earns no C credit. | Recover the missing control-flow paths and floating-point live ranges; verify every placement before promotion. |
| [`0x01A398`](../../src/levels/01_pokitaru/LEVEL_01_01A398.c) (accepted 27 November 2026), 244 bytes | Pinned GNU EE: 236 bytes; first difference at body byte 6. Both direct global indexing and local pointer spelling had this mismatch. | Review the global access and copy structure, including whether scalar float stores express the candidate body. |
| [`0x0340B8`](../../src/levels/01_pokitaru/CORE/Lightweight/LW_Model/LEVEL_01_0340B8.c) (accepted 22 December 2026), 1,192 bytes | Pinned GNU EE: 1,084 bytes; first difference at body byte 0. The candidate and reference have eight calls, but their stack frames and mask tests differ. | Reconstruct temporary groups and mask/control flow, then recheck the candidate bound and source identity. |
| [`0x0532F8`](../../src/levels/01_pokitaru/LEVEL_01_0532F8.c) (accepted 22 November 2026), 428 bytes | `gnu-ee-trial`: 428 bytes; first difference at body byte 48 in scheduling the head stores around `memset`. The retained head-field order reduces differing words from 15 to 13, but none of 24 equivalent orders matched. Aggregate initialization, local head pointer, call naming and prototype variants also remained different. | Change the source-level call-shape or qualified compiler hypothesis; another store-order permutation adds no evidence. |
| [`0x0876B8`](../../src/levels/01_pokitaru/LEVEL_01_0876B8.c) (accepted 22 December 2026), 1,840 bytes | Pinned GNU EE: 1,836 bytes; first difference at body byte 0. The source retains the pad API calls and 68-byte copy, but saves an extra register and uses a 64-byte rather than 48-byte stack frame. | Review the lifetime of the pad-mode return value and related register allocation; verify other family members only after this body matches. |
| [`0x0AC5B8`](../../src/levels/01_pokitaru/LEVEL_01_0AC5B8.c) (accepted 22 December 2026), 1,196 bytes | `gnu-ee-trial`: 1,200 bytes; first difference at body byte 12 in the saved-register sequence. The representative boundary excludes the following zero word. | Find a source/prototype with the required floating-point argument and five stack temporaries, then recheck the linked body. |
| [`0x0C0F50`](../../src/levels/01_pokitaru/LEVEL_01_0C0F50.c) (accepted 22 December 2026), 1,996 bytes | `gnu-ee-trial-divpad`: 2,020 bytes; first difference at byte 56 in a branch displacement, first different non-branch code at byte 376. Sixty call targets remain in the same order. | Review global index arithmetic and division padding before treating the structural family as one source identity. |
| [`0x0588A8`](../../src/levels/01_pokitaru/LEVEL_01_0588A8.c) (accepted 21 November 2026), 280 bytes | Pinned GNU EE links 276 bytes; first difference at body byte 25 changes the initial float register (`f3` retail, `f1` C). Both local calls keep their targets but occur four bytes early. All 20 structural placements differ. | Recover the state-field initialization order and float live ranges that add the missing instruction before the calls. |
| [`0x094098`](../../src/levels/01_pokitaru/LEVEL_01_094098.c) (accepted 21 November 2026), 280 bytes | Pinned GNU EE links 280 bytes; first difference at body byte 37 is the outer-loop index register. All 20 structural placements differ, while the named `g_MaterialHasBloomedThisFrame` import is retained. | Recover nested-loop register lifetimes and field-store scheduling before another family-wide linked comparison. |
| [`0x098108`](../../src/levels/01_pokitaru/LEVEL_01_098108.c) (accepted 21 December 2026), 236 bytes | Pinned GNU EE links 240 bytes; first difference at body byte 1 is list-owner register allocation. The compiler also adds a divide-by-zero check absent from retail. On 21 December 2026, `-mno-check-zero-division`, one block pointer shared by both branches and the pool offset read after the free-list stores reproduce the body at twenty USA placements. | Try the same source form for the retained boot copy `func_01E7B8A8`. |
| [`0x164708`](../../src/levels/01_pokitaru/LEVEL_01_164708.c) (accepted 9 November 2026), 124 bytes | Pinned GNU EE links 124 bytes; first difference at body byte 0 loads `D_00207558` before the retail float constant. Only the representative is measured. | Recover the global-load and float-constant scheduling in pure C before deriving the 16 structural placements. |
| [`0x11E9A8`](../../src/levels/01_pokitaru/LEVEL_01_11E9A8.c) (accepted 21 November 2026), 264 bytes | Pinned GNU EE links 264 bytes; first difference at body byte 88 is a branch displacement. Both local calls keep their sites and targets; all 20 structural placements differ at byte 88. | Recover the float return-value lifetime and store/branch form after the second call while preserving the retail comparison's NaN behavior. |
| [`0x0CD700`](../../src/levels/01_pokitaru/LEVEL_01_0CD700.c) (accepted 22 December 2026), 1,880 bytes | `gnu-ee-trial`: 1,848 bytes; first difference at body byte 0 for the retained clean source. A structural probe moved the first difference to byte 72 but did not match the six-entry copy loop. | Verify loop register lifetimes, source ABI and the candidate boundary before testing another form. |
| [`0x0FF2B8`](../../src/levels/01_pokitaru/LEVEL_01_0FF2B8.c) (accepted 23 December 2026), 2,004 bytes | `gnu-ee-trial-divpad`: 2,048 bytes; first difference at body byte 0. Eight `memset` calls appear, but the stack frame is 400 bytes instead of the reference's 416. | Recover local variable lifetimes and frame layout while preserving the eight calls and reviewed return/delay slot. |
| [`0x110D70`](../../src/levels/01_pokitaru/LEVEL_01_110D70.c) (accepted 22 December 2026), 1,184 bytes | Pinned GNU EE: 1,092 bytes; first difference at body byte 0. The current geometry source differs substantially beyond the prologue. | Revisit prototypes, vertex-selection logic and temporaries before trying another compiler profile. |
| [`0x11E790`](../../src/levels/01_pokitaru/LEVEL_01_11E790.c) (accepted 22 December 2026), 536 bytes | `gnu-ee-trial-divpad`: 532 bytes; first difference at body byte 0. Pinned and local-array variants also differed. | Check local record layout, stack frame and parameter ABI before changing arithmetic spelling. Settled on 22 December 2026 with the same profile: the interpolated height comes first and the three weights are stored in index order. Exact at twenty USA placements. |
| [`0x1158B8`](../../src/levels/01_pokitaru/LEVEL_01_1158B8.c) (accepted 22 December 2026), 1,856 bytes | `gnu-ee-trial-divpad`: 1,756 bytes; first difference at body byte 0. Both have twelve divisions and the direct call at byte 172, but the stack frame is 224 versus 256 bytes. | Recover the stack-based clamp temporaries and floating-point live ranges; review all other placements separately. |
| [`0x1255B0`](../../src/levels/shared/LEVEL_01_1255B0.c) (accepted 22 November 2026), 544 bytes | Pinned GNU EE: 544 bytes; first difference at body byte 32. Equal length is not a match. | Review floating-point temporary lifetimes and save order against caller and callee evidence. |
| [`0x19BFF0`](../../src/levels/01_pokitaru/LEVEL_01_19BFF0.c) (accepted 22 December 2026), 520 bytes | Pinned GNU EE: 476 bytes; first difference at body byte 4. A decompiler also flagged an unreachable block. | Confirm the full boundary and original control flow; resolve the random factor's semantics before relying on this source. Settled on 22 December 2026 with `gnu-ee-trial-divpad` and inline helpers for the vector steps. Exact at fourteen USA placements. |

### Further frontend C attempts (4 November 2026)

The sources below preserve useful C hypotheses without match credit. Each
number is an isolated linked comparison of the USA `FRONTEND.REL`
representative. Other modules may share a structural shape, but each
placement still needs its own boundary, source-identity and complete-module
checks before promotion. A zero alignment word after a reviewed body is
excluded from its C size.

| Source and candidate extent | Measured result | Reopening condition |
| --- | --- | --- |
| [`0x006850`](../../src/levels/frontend/FRONTEND_006850.c) (accepted 23 December 2026), 788 bytes | `sdk991111sync` links 784 bytes, first difference at byte 0; it supplies the required synchronization but its stack frame differs. | Find a qualified C compiler route that emits both the synchronization and the retail prologue. |
| [`0x006B68`](../../src/levels/frontend/FRONTEND_006B68.c) (accepted 23 December 2026), 768 bytes | Corrected C passes `&gRT_BackBuffer` to the late `func_0000A650` call, consistent with the retail relocation at that call. SHA-pinned `sdk991111sync` links 712 bytes and first differs at byte 0 with a 96-byte frame. An experimental per-source selective `$s0` quadword-save route links 712 bytes and first differs at byte 4 with a 64-byte frame, two `sq`, one `lq`, and five `sd`/`ld` pairs versus the retail six pairs. Neither is byte-exact. | Recover the source lifetimes that retain the incoming argument in `$s5`, the missing save/restore pair, and the original return path; then qualify the selective route with accepted controls and compare the complete linked body and module. |
| [`0x0098C0`](../../src/levels/frontend/FRONTEND_0098C0.c) (accepted 22 December 2026), 1,124 bytes | Pinned GNU EE links 1,108 bytes, first difference at byte 14. | Recover parameter live ranges and the 16-byte tag initialization. |
| [`0x009D28`](../../src/levels/frontend/FRONTEND_009D28.c) (accepted 22 December 2026), 1,064 bytes | Pinned GNU EE links 1,072 bytes, first difference at byte 28 in allocation of the alpha indicator. | Review the indicator's type and lifetime before trying another profile. |
| [`0x00D298`](../../src/levels/frontend/FRONTEND_00D298.c) (accepted 22 December 2026), 896 bytes | `gnu-ee-trial` links 872 bytes, first difference at byte 0; six call targets remain in order. Its C signature now agrees with the exact 212-byte callers' register roles, while the original formal argument order remains unproved. | Recover the missing saved-register and branch structure. |
| [`0x00D948`](../../src/levels/frontend/FRONTEND_00D948.c) (accepted 22 December 2026), 744 bytes | `gnu-ee-trial-divpad` links 728 bytes, first difference at byte 16. | Resolve color-state register lifetime and glyph-unpacking schedule. |
| [`0x00FC88`](../../src/levels/shared/FRONTEND_00FC88.c) (accepted 6 December 2026), 732 bytes | `gnu-ee-trial` links 736 bytes, first difference at byte 8. | Recover lifetimes of the module base, flags pointer and checksum. |
| [`0x011AD8`](../../src/levels/frontend/FRONTEND_011AD8.c) (accepted 23 December 2026), 744 bytes | `sdk991111sq` links 760 bytes, first difference at byte 0; its stack frame and final tail calls differ. | Find a measured source/profile that retains the retail quadword frame and call endings. |
| [`0x0149D0`](../../src/levels/frontend/FRONTEND_0149D0.c) (accepted 22 December 2026), 1,084 bytes | Pinned GNU EE links 1,064 bytes, first difference at byte 4; eleven calls retain their order but three branches are missing. | Recover the omitted control-flow paths and live ranges. |
| [`0x016CD8`](../../src/levels/frontend/FRONTEND_016CD8.c) (accepted 22 November 2026), 1,012 bytes | Pinned GNU EE links 1,012 bytes, first difference at byte 470; the remaining register allocation differs despite equal length. | Recover the C expression and temporary lifetime that select the retail general registers. |
| [`0x01F9A0`](../../src/levels/frontend/FRONTEND_01F9A0.c) (accepted 22 December 2026), 984 bytes | Pinned GNU EE links 968 bytes, first difference at byte 12. | Recover the parameter and local-variable live ranges. |
| [`0x024A70`](../../src/levels/frontend/FRONTEND_024A70.c) (accepted 22 November 2026), 816 bytes | `sdk991111` links 760 bytes, first difference at byte 8; its frame agrees more closely than GNU's but the body is incomplete. | Reconstruct the packed node traversal and saved-value lifetimes. |

### R5900 quad-save level prologues (4 November 2026)

A bounded USA-level scan found **236 candidate placements in 14 normalized
shapes** whose prologues save `$s0`–`$s7` and `$fp` with `sq`, then `$ra`
with `sd`; none is accepted C. Pinned GNU EE and `sdk991111` use doubleword
saves. The boot-only `sdk991111sq` route saves `$s0`–`$s7` as quadwords but
leaves `$fp` doubleword and reverses the retail slot order. A private opt-in
cc1 corrected the widths and slot order on a register-pressure witness, yet
pure C for `LEVEL_01.REL:0x0A2630` linked **656/948 bytes**, first differing
at byte 0. An accepted leaf control stayed exact; a nonleaf control regressed.
This is not a qualified general replacement. Reopen with a C body and a
measured per-source profile that match all 948 linked bytes, then prove its
20 placements and the complete-module gates. Settled on 22 December 2026:
[`LEVEL_01_0A2630`](../../src/levels/01_pokitaru/LEVEL_01_0A2630.c) takes nine
parameters, the color on the stack, and matches with `gnu-ee-trial-stack-slots`.

### Further level C attempts (4 November 2026)

These `LEVEL_01.REL` sources are retained hypotheses with **no C credit**.
Each measurement below is a linked comparison of the representative body
only. Structurally related level placements have not been accepted or
credited. Source types and field roles remain provisional where a callee or
record layout has not been independently confirmed.

| Source and candidate extent | Measured result | Reopening condition |
| --- | --- | --- |
| [`0x006300`](../../src/levels/01_pokitaru/LEVEL_01_006300.c) (accepted 22 December 2026), 1,172 bytes | `gnu-ee-trial-divpad` links 1,184 bytes, first difference at body byte 6; nine call targets remain in order. | Recover the global-address register choice and the missing source shape around the third square root. |
| [`0x00C860`](../../src/levels/01_pokitaru/LEVEL_01_00C860.c) (accepted 22 December 2026), 1,084 bytes | Pinned GNU EE links 1,052 bytes, first difference at byte 0; five calls retain their targets. | Revisit contiguous vector layout and persistent loop values before changing profiles. |
| [`0x040F28`](../../src/levels/01_pokitaru/LEVEL_01_040F28.c) (accepted 22 December 2026), 592 bytes | `gnu-ee-trial` links 592 bytes, first difference at byte 184 in scalar load/register scheduling; fourteen call targets stay in order. | Recover floating-point temporary lifetimes and the callback's source form. Settled on 22 December 2026 with an inline scaled vector addition and a separate state local. Exact at twenty USA placements. |
| [`0x0537E0`](../../src/levels/01_pokitaru/LEVEL_01_0537E0.c) (accepted 22 December 2026), 1,032 bytes | `gnu-ee-trial` links 1,028 bytes, first difference at byte 32. | Revisit floating-point save order and lifetime of the initial pointer. |
| [`0x0694A0`](../../src/levels/01_pokitaru/LEVEL_01_0694A0.c) (accepted 22 December 2026), 992 bytes | `gnu-ee-trial-divpad` links 996 bytes, first difference at byte 28; six calls keep their order. | Find the source ordering that removes the four surplus code bytes while preserving the measured frame. |
| [`0x069BA0`](../../src/levels/01_pokitaru/LEVEL_01_069BA0.c) (accepted 22 December 2026), 1,060 bytes | `gnu-ee-trial` links 968 bytes; first raw difference at byte 24 in a branch displacement, first other difference at byte 64 in FP register allocation. | Review the three-state interpolation record and local float lifetimes. |
| [`0x0B6218`](../../src/levels/01_pokitaru/LEVEL_01_0B6218.c) (accepted 22 December 2026), 1,156 bytes | `gnu-ee-trial-divpad` links 1,176 bytes, first difference at byte 64 in a branch displacement; the prologue before it is exact. | Review threshold selection and its floating-point live ranges. |
| [`0x0DD328`](../../src/levels/shared/LEVEL_01_0DD328.c) (accepted 11 November 2026), 460 bytes | `gnu-ee-trial-divpad` links 460 bytes, first difference at byte 41 in allocation of call-argument registers. The six calls match in count. | Recover the live ranges around the allocation helper before expanding the 31 structural candidates. |
| [`0x112B28`](../../src/levels/01_pokitaru/LEVEL_01_112B28.c) (accepted 22 December 2026), 1,068 bytes | `gnu-ee-trial-divpad` links 1,052 bytes, first difference at byte 108 in the first square root's FP destination register. | Recover five local FP slots and fallback branches before testing siblings. |
| [`0x1210A0`](../../src/levels/01_pokitaru/LEVEL_01_1210A0.c) (accepted 22 November 2026), 1,084 bytes | `gnu-ee-trial-divpad` links 1,100 bytes, first difference at byte 60 in floating-point load order. | Review vector products, small-norm fallback and the extra frame words. |
| [`0x129968`](../../src/levels/01_pokitaru/SHARED/WAD/wadLoad/LEVEL_01_129968.c) (accepted 22 December 2026), 1,056 bytes | Pinned GNU EE links 1,044 bytes; first difference at byte 76 is a branch displacement after an exact prologue. | Recover error-path lengths and allocation lifetime while keeping the observed calls. |
| [`0x08CDE0`](../../src/levels/01_pokitaru/LEVEL_01_08CDE0.c) (accepted 27 November 2026), 188 bytes | Earlier measurement: pinned GNU EE linked 192 bytes, first differing at byte 14 in mask-register allocation. The replacement is accepted on 26 November 2026. | Resolved for the independently linked placements; other candidates still require their own checks. |
| [`0x1D1248`](../../src/levels/01_pokitaru/LEVEL_01_1D1248.c) (accepted 9 November 2026), 160 bytes | Pinned GNU EE links 160 bytes, first difference at byte 8 in saved-register allocation; all 26 related placements retain that mismatch. | Recover the lifetimes of the global base, output and input cursors, loop end and choice table. |

### Corrected level-call hypotheses (4 November 2026)

These C sources retain useful, nonmatching reconstructions. Each result is an
isolated full-body linked comparison of USA `LEVEL_01.REL`; equal length does
not establish a match. No C bytes are credited until the applicable placements
and complete-module gates pass. The type and buffer limits below remain part
of the hypothesis.

| Source and retail body | Linked result | First difference | Reopen when | Type and bounds limit |
| --- | --- | --- | --- | --- |
| [`0x0B1D68`](../../src/levels/01_pokitaru/LEVEL_01_0B1D68.c) (accepted 22 December 2026), 1,148 bytes | `gnu-ee-trial-divpad`: 1,124 bytes | Body byte 24; first difference beyond branch shape at 136 | Recover menu register lifetimes, color packing and branch layout. | `func_0AE708` has a retail-inferred `int(int, void *, float)` ABI; each output buffer is 16 bytes. |
| [`0x0B1818`](../../src/levels/01_pokitaru/LEVEL_01_0B1818.c) (accepted 22 December 2026), 1,120 bytes | `gnu-ee-trial-divpad`: 1,108 bytes | Body byte 48; first difference beyond branch shape at 200 | Recover menu register allocation and color-conversion order. | The retail-inferred `func_0AE708` ABI writes up to 16 output bytes. |
| [`0x0D5668`](../../src/levels/01_pokitaru/LEVEL_01_0D5668.c) (accepted 22 December 2026), 1,084 bytes | `gnu-ee-trial`: 1,104 bytes | Body byte 8 | Recover list layout and floating-point division schedule. | The bound for dynamic text passed to `sprintf` into 256 bytes remains unproved. |
| [`0x0BF180`](../../src/levels/01_pokitaru/LEVEL_01_0BF180.c) (accepted 22 December 2026), 1,188 bytes | `gnu-ee-trial`: 1,176 bytes | Body byte 4 | Recover menu register lifetimes and branch structure. Settled on 22 December 2026: both row loops index the identifier table from the loop counter instead of advancing a pointer. Exact at twenty USA placements. | Its `UiSamples` output is 16 bytes under the retail-inferred `func_0AE708` ABI. |
| [`0x0CC5D0`](../../src/levels/01_pokitaru/LEVEL_01_0CC5D0.c) (accepted 22 November 2026), 584 bytes | Pinned GNU EE: 584 bytes | Body byte 12 | Recover menu-state register allocation without changing the 16-byte rectangle. | The fixed threshold table fits its four-byte text slots in the measured USA module. |
| [`0x0D2408`](../../src/levels/01_pokitaru/LEVEL_01_0D2408.c) (accepted 22 December 2026), 1,016 bytes | `gnu-ee-trial`: 1,016 bytes | Body byte 92 | Recover local pointer live ranges and recheck the full linked body. | Resource failure can leave later output bytes unwritten. |
| [`0x083E38`](../../src/levels/01_pokitaru/LEVEL_01_083E38.c) (accepted 22 December 2026), 1,068 bytes | `gnu-ee-trial-divpad`: 1,056 bytes | Body byte 60 | Resolve the first branch displacement, later register choices and division padding. | The accepted `func_125E78` uses 12/64/12-byte buffers. The trailing payload layout and outer item-array length remain runtime hypotheses. |
| [`0x01EF20`](../../src/levels/01_pokitaru/LEVEL_01_01EF20.c) (accepted 22 December 2026), 1,168 bytes | `gnu-ee-trial-divpad`: 1,168 bytes | Body byte 340 | Resolve the square-root padding class while preserving vector and matrix buffers. | The caller assumes a nonnegative count and readable 40-byte records. |

### Additional retained near misses (4 November 2026)

These C files are retained as hypotheses in `nonmatching/`. Each measurement
below is an isolated full-body linked comparison with the USA retail module.
No body is byte-exact or credited, and structural relatives are not accepted
from these representative results. Field layouts and helper prototypes remain
provisional where the retail callee has not established them.

| Source and retail extent | Qualified linked result | Reopen when | Source-level limit |
| --- | --- | --- | --- |
| [`LEVEL_01:0x00A320`](../../src/levels/01_pokitaru/LEVEL_01_00A320.c) (accepted 22 December 2026), 928 bytes | `gnu-ee-trial-divpad`: 876 bytes; first difference at body byte 18 in the global-pointer register. | Recover the missing float operations and pointer live range before rechecking the pilot and related placements. | The 36-byte matrix and 16-byte quaternion match the accepted local relay; the surrounding state layout remains a hypothesis. |
| [`LEVEL_01:0x00AE08`](../../src/levels/01_pokitaru/LEVEL_01_00AE08.c) (accepted 22 November 2026), 948 bytes | Pinned GNU EE: 952 bytes; first difference at byte 0 in the stack frame. Five local calls remain in order. | Recover the flag bitfield form and constant live ranges, then relink the pilot. | The motion record passed to the accepted five-argument callee has the measured field offsets; bitfields and caller aliasing remain provisional. |
| [`LEVEL_01:0x018848`](../../src/levels/01_pokitaru/LEVEL_01_018848.c) (accepted 22 November 2026), 868 bytes | `gnu-ee-trial`: 844 bytes; first difference at byte 14 in initial register allocation. The two `memcpy` imports remain. | Recover the missing copy and bound-test instructions without losing the measured unaligned moves. | Only the 64-byte block is packed; record layout and source strides remain hypotheses. |
| [`LEVEL_01:0x01D1E0`](../../src/levels/01_pokitaru/LEVEL_01_01D1E0.c) (accepted 22 December 2026), 712 bytes | `gnu-ee-trial-divpad`: 692 bytes; first difference at byte 22 in pointer-register allocation. | Recover pointer and floating-point live ranges, confirm the two local helper prototypes, then relink the pilot. Settled on 22 December 2026: `func_01CE48` takes its two floats before the last two pointers, which gives the argument order. Exact at twenty USA placements. | One `sqrtf` import and two local calls are measured; their record-field roles are provisional. |
| [`LEVEL_01:0x02ED98`](../../src/levels/01_pokitaru/LEVEL_01_02ED98.c) (accepted 22 December 2026), 880 bytes | `gnu-ee-trial-divpad`: 884 bytes; first difference at byte 0 in the stack frame. All four calls keep their order; 20 structural poses were linked and none matched. | Explain the extra 16 bytes of retail local frame and initial float lifetimes before retesting. | Vector fields and the local collision callee's role remain hypotheses. |
| [`LEVEL_01:0x03EEE0`](../../src/levels/shared/LEVEL_01_03EEE0.c), 244 bytes | The early `gnu-ee-trial-divpad` attempt was 232 bytes, with its first difference at byte 22. | The typed vector layout and division-only profile now match all twenty placements. | All placements preserve the named `sqrtf` fallback. |
| [`LEVEL_01:0x048F68`](../../src/levels/01_pokitaru/LEVEL_01_048F68.c) (accepted 22 December 2026), 696 bytes | `gnu-ee-trial-divpad`: 656 bytes; first difference at byte 4 in floating-point zero materialization. | Recover vector aliasing and float live ranges, then relink the pilot before other placements. Settled on 22 December 2026 with `prodg2953` and `-fopt-stack -g` ([ProDG on level sources](../compiler/compiler-status.md#the-prodg-compiler-on-level-sources-22-december-2026)). Exact at twenty USA placements. | Both named `sqrtf` calls are retained; the structural relatives remain unproved. |
| [`LEVEL_01:0x064DF0`](../../src/levels/01_pokitaru/LEVEL_01_064DF0.c) (accepted 22 November 2026), 152 bytes | Pinned GNU EE: 148 bytes; first difference at byte 8 is a branch displacement; first different non-branch code is at byte 32. | Recover the shared float condition and pointer selection for the clamp. | No calls or imports; actor fields and the global fade value remain inferred. |
| [`LEVEL_01:0x068DB8`](../../src/levels/01_pokitaru/LEVEL_01_068DB8.c) (accepted 22 November 2026), 912 bytes | Pinned GNU EE: 872 bytes; first difference at byte 282 in local float/register scheduling. Eight local calls retain their order. | Recover the two angle temporaries and record-tail pointer lifetime, then the later field stores. | The accepted angle helper's pointer roles are aligned; other record fields and helper prototypes remain provisional. |
| [`LEVEL_01:0x08C960`](../../src/levels/01_pokitaru/LEVEL_01_08C960.c) (accepted 22 December 2026), 924 bytes | Pinned GNU EE: 912 bytes; first difference at byte 0; the C frame is `0x120` against retail `0xE0`. Three named calls retain their order. | Recover display-list payload layout and register lifetimes before further placements. | Two payloads and the display-list packet structure remain layout hypotheses; named data imports are distinct from calls. |
| [`LEVEL_01:0x098FD0`](../../src/levels/01_pokitaru/DRAW_ApplyDisplay__FPC7MATRIX4N20Ui_LEVEL_01.c) (accepted 22 November 2026), 852 bytes | Pinned GNU EE: 812 bytes; first difference at byte 4. Six local calls retain their order. | Recover record-base and slot-index live ranges and missing call-argument setup. | The unaligned 64-byte copy is expressed in C; the last callee prototype and record layout remain provisional. |
| [`LEVEL_01:0x0B9E90`](../../src/levels/01_pokitaru/LEVEL_01_0B9E90.c) (accepted 21 November 2026), 200 bytes | Pinned GNU EE with source-specific `-mno-check-zero-division`: 200 bytes, first difference at body byte 118, 46/50 words identical; without that flag the linked body is 208 bytes. | Recover the argument-register live ranges for `right - 16` and constant `2`, then reprove all 20 related placements. | The local helper's integer return is supported by retail arithmetic and preserves all 21 accepted helper poses; the UI record layout remains provisional. |
| [`LEVEL_01:0x19CEB0`](../../src/levels/01_pokitaru/LEVEL_01_19CEB0.c) (accepted 11 November 2026), 436 bytes | `gnu-ee-trial`: 428 bytes; first difference at byte 76 in the x-coordinate load. Four local calls are eight bytes early in the C. | Recover the x/y/z load-and-store order while preserving callee register flow. | The local callee's detailed prototype is an ABI hypothesis from retail register use. |
| [`LEVEL_01:0x1B4330`](../../src/levels/01_pokitaru/LEVEL_01_1B4330.c) (accepted 22 December 2026), 628 bytes | `gnu-ee-trial-divpad`: 588 bytes; first difference at byte 6 in register allocation. | Recover basis-local scheduling and record-search control flow before other placements. | One `sqrtf` import and two local calls are measured; record and service types remain provisional. |
| [`LEVEL_01:0x1CAAE8`](../../src/levels/01_pokitaru/LEVEL_01_1CAAE8.c) (accepted 22 December 2026), 296 bytes | Pinned GNU EE: 276 bytes; first difference at byte 1 in the object-pointer register (`t4` retail, `t2` compiled). | Recover the pointer and float-temporary lifetimes or copy shape, then relink the pilot. | No calls or imports; both lazy record initializations are retained but field roles are provisional. |
| [`FRONTEND:0x0073B8`](../../src/levels/frontend/SYSTEM_SetAlphaTestMode__FbUcUi_FRONTEND.c) (accepted 27 November 2026), 284 bytes | `gnu-ee-trial`: 284 bytes; first difference at byte 172 in UI-field load scheduling. | Recover the four UI-field register live ranges or qualify a new compiler profile. | Three named display-list calls and the two named data imports are retained; the local UI state is 20 bytes. |

| [`LEVEL_01:0x001740`](../../src/levels/01_pokitaru/LEVEL_01_001740.c) (accepted 22 December 2026), 260 bytes | Pinned GNU EE: 260 bytes; first difference at body byte 9 in float-register allocation. All 20 structural placements retain two named local calls but none matches. | Recover the float-register lifetime and field-store order while preserving the 64-byte copy and call identities. Settled on 22 December 2026: `func_001088` returns nothing, as in its accepted definition, and `func_123068` receives the matrix as its second argument. Exact at twenty USA placements. | Record field roles and the registration helper's return type remain provisional. |

### Named import calls in accepted level bodies (4 November 2026)

An audit of the earlier accepted corpus found **592 wrong C import names**
at named `R_MIPS_26` call sites in 496 placements and 246 sources. The
linked bodies were byte-exact because several different SNR2 imports have
address zero before loading; equal call words alone do not identify the
callee. This was a source-naming problem, not evidence that the linked
retail bytes differed.

The 246 existing C sources now use the retail import names. One shared
28-byte wrapper had served 146 placements spanning seven different imports;
it was split into seven named C sources and 125 placement paths were
reassigned. All **496/496** affected placements remain byte-exact after
relinking. The strict level gate now checks every named imported call of
accepted C, including the shared-level and frontend witnesses. Its normal
complete-module run reports **2,933 body import sites + 24 witness sites,
zero mismatches and 21/21 complete modules exact**.

The split adds six authored source definitions and **168 bytes to the
source-counted unique C total**, while adding no new covered retail bytes or
placements. This small accounting increase is disclosed in the ByteMatch
estimate; it is not new decompilation coverage. The historical audit and
full per-site proof remain private, with names, counts and limits recorded
here for contributors.

### Qualified compiler-generated local multiplication (5 November 2026)

Twenty C sources adapted from the public GCC 2.95.3 `fp-bit.c` multiplication
path reproduce **21 bounded 680-byte placements** (13,600 distinct-source
bytes). Their provenance, original license and linking exception are recorded
in [`THIRD_PARTY_NOTICES.md`](../../THIRD_PARTY_NOTICES.md). The compiler emits
four `__muldi3` calls per body. A versioned table qualifies only the pinned
module/source/object pairs and four call sites, after verifying the unique
96-byte helper and its SHA in each retail module. The strict resolver remains
in force for every source without such a row. Both individual and batched
complete-module gates reproduce all 21 USA modules; this is a measured local
link target, not a general rule for unresolved compiler calls.

### Bounded frontend C attempts of 64 bytes or less (5 November 2026)

These candidate entries have source-level C retained under `nonmatching/levels/`. The listed objects are isolated linked trials against the pinned USA frontend, not accepted matches. Accepted bounded frontend entries, including `0x020968`, pass the complete 21-module gate as C. Each retained source records a concrete next experiment; equal length alone earns no credit.

| Candidate | Retail body | Best isolated trial | Reopening condition |
| --- | ---: | --- | --- |
| [`0x0004D8`](../../src/levels/frontend/FRONTEND_0004D8.c) (accepted 9 November 2026) | 44 B | pinned: 44 B, first difference +2 | Recover the two-global test expression that assigns the retail value registers. |
| [`0x002620`](../../src/levels/shared/FRONTEND_002620.c) (accepted 10 November 2026) | 28 B | pinned: 28 B, first difference +12 | Recover the second-argument ABI conversion that places a move in the imported lseek call delay slot. |
| [`0x003600`](../../src/levels/frontend/FRONTEND_003600.c) (accepted 9 November 2026) | 52 B | pinned: 48 B, first difference +6 | Recover the global flag store and imported-call argument register order. |
| [`0x005618`](../../src/levels/frontend/FRONTEND_005618.c) (accepted 11 November 2026) | 56 B | sdk991111: 56 B, first difference +22 | Recover the branch-dependent global-pointer load and selected field offset. |
| [`0x006120`](../../src/levels/frontend/MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType.c) (accepted 9 November 2026) | 56 B | pinned: 56 B, first difference +2 | Recover the state-table base and index register lifetimes across the three updates. |
| [`0x00AB70`](../../src/levels/frontend/FRONTEND_00AB70.c) (accepted 22 November 2026) | 56 B | pinned: 56 B, first difference +2 | Recover the record-stride multiply and argument-bank setup for the local call. |
| [`0x01E380`](../../src/levels/frontend/FRONTEND_01E380.c) (accepted 11 November 2026) | 60 B | pinned: 60 B, first difference +11 | Recover the masked-index register and final record comparison control flow. |
| [`0x020698`](../../src/levels/frontend/FRONTEND_020698.c) (accepted 21 November 2026) | 64 B | pinned: 60 B, first difference +8 | Recover the flag set/clear branch and the two pointer reload lifetimes. |
| [`0x020918`](../../src/levels/frontend/FRONTEND_020918.c) (accepted 26 November 2026) | 44 B | pinned: 40 B, first difference +2 | Recover the mask-expression order and the retail literal/register lifetimes. |
| [`0x0209B0`](../../src/levels/frontend/FRONTEND_0209B0.c) (accepted 9 November 2026) | 48 B | pinned: 44 B, first difference +20 | Recover the conditional masked return without shortening away the retail conditional move. |
| [`0x021188`](../../src/levels/frontend/FRONTEND_021188.c) (accepted 9 November 2026) | 40 B | pinned: 40 B, first difference +28 | Recover the null-check and sign-test branch layout without the branch-likely shortening. |
| [`0x021A00`](../../src/levels/frontend/FRONTEND_021A00.c) (accepted 9 November 2026) | 44 B | pinned: 44 B, first difference +8 | Recover the bounds-failure branch and stride-calculation lifetime. |
| [`0x021C40`](../../src/levels/frontend/FRONTEND_021C40.c) (accepted 9 November 2026) | 52 B | sdk991111: 52 B, first difference +10 | Recover the bounds-failure branch while retaining the indexed comparison and SDK compiler route. |
| [`0x024140`](../../src/levels/shared/FRONTEND_024140.c) (accepted 6 December 2026) | 64 B | pinned: 64 B, first difference +12 | Recover the local float store versus output-pointer setup around the first call. |
| [`0x026878`](../../src/levels/shared/__eq__C9type_infoRC9type_info_shared.c) (accepted 25 November 2026) | 64 B | pinned: 48 B, first difference +0 | Recover the saved-register frame and comparison-result lifetime around the imported strcmp call. |
| [`0x0275D0`](../../src/levels/frontend/FRONTEND_0275D0.c) (accepted 11 November 2026) | 52 B | pinned: 52 B, first difference +2 | Recover the lazy-initialization pointer test and its address/register lifetimes without an artificial null check. |

The previous `FRONTEND:0x020968` attempt linked to 24 bytes and first differed at
body byte 4 because the compiler reduced the high-bit mask to a shift. The
accepted [C source](../../src/levels/frontend/FRONTEND_020968.c) uses a signed
`(flags & 0x40000) > 0` comparison. It links exactly at the frontend and 15
level placements, and the complete 21-module gate passes (5 November 2026).

### Short raw-identical level-body candidates (5 November 2026)

The following USA candidate bodies are raw-identical across the listed numbered levels and contain no body relocations. This is boundary and code-shape evidence only; each retained C source differs in an isolated linked trial and none of its placements earns C credit. In this short-body scope, 237 reviewed families have passed the complete 21-module gate as accepted C. Eight 16–32-byte forms cover 148 linked placements with 168 distinct-source bytes: a floating-point constant return, conditional field assignment, two unsigned range tests, a range-length accessor, a state store, a floating-point affine result and three field clears. Another 23 source forms add 429 exact placements and 296 distinct-source bytes; two more placements reuse an existing qualified C source. A further 38 source forms of 8–64 bytes add 340 exact placements and 924 distinct-source bytes. The next 46 short forms add 121 exact placements and 1,164 distinct-source bytes. Eleven more sources cover 98 exact placements, including repeated uses inside a module, while adding 204 distinct-source bytes. Forty-eight isolated 8–32-byte sources add 48 exact placements and 824 distinct-source bytes; one 24-byte candidate interval remains uncounted pending boundary review. Twenty-one isolated 36–64-byte C sources add 21 exact placements and 1,048 distinct-source bytes; 18 further C hypotheses remain uncounted. Each new placement was linked independently before the complete-module gate.

| Representative | Retail body | Candidate placements | Best isolated trial | Reopening condition |
| --- | ---: | ---: | --- | --- |
| [`0x0B9800`](../../src/levels/01_pokitaru/LEVEL_01_0B9800.c) (accepted 9 November 2026) | 64 B | 20 | pinned: 64 B, first difference +24 | Recover the array-index shift before the record-stride multiply and their temporary-register lifetimes. |
| [`0x058738`](../../src/levels/shared/LEVEL_01_058738.c) (accepted 9 November 2026) | 60 B | 20 | pinned: 60 B, first difference +15 | Recover the local zero-float and stack pointer selection after the initial field load. |
| [`0x0BCBA0`](../../src/levels/shared/LEVEL_01_0BCBA0.c) (accepted 26 November 2026) | 60 B | 20 | pinned: 56 B, first difference +0 | Recover the owner-pointer lifetime and the two-stage count/output checks. |
| [`0x129DF8`](../../src/levels/01_pokitaru/WAD_NextAssetByType__FP15WAD_FILE_HEADER_LEVEL_01.c) (accepted 9 November 2026) | 56 B | 20 | pinned: 56 B, first difference +8 | Recover the linked-list loop entry without the compiler shortening it to a branch-likely return. |
| [`0x037238`](../../src/levels/shared/LEVEL_01_037238.c) (accepted 9 November 2026) | 52 B | 20 | pinned: 56 B, first difference +2 | Recover the insertion-loop entry and value truncation before the first comparison. |
| [`0x03C0E8`](../../src/levels/shared/LEVEL_01_03C0E8.c) (accepted 26 November 2026) | 52 B | 20 | pinned: 56 B, first difference +9 | Recover the retail 64-bit clear-mask materialization and final field update. |
| [`0x02E568`](../../src/levels/shared/LEVEL_01_02E568.c) (accepted 9 November 2026) | 48 B | 20 | pinned: 48 B, first difference +6 | Recover the three field-load lifetimes and subtraction register assignment. |
| [`0x03BF08`](../../src/levels/01_pokitaru/LEVEL_01_03BF08.c) (accepted 11 November 2026) | 48 B | 20 | pinned: 48 B, first difference +2 | Recover the child-pointer and flag temporary registers while keeping the short signed clear mask. |
| [`0x03BF60`](../../src/levels/01_pokitaru/LEVEL_01_03BF60.c) (accepted 10 November 2026) | 48 B | 20 | pinned: 48 B, first difference +2 | Recover the child-pointer and flag temporary registers while keeping the short signed clear mask. |
| [`0x0A60C8`](../../src/levels/shared/LEVEL_01_0A60C8.c) (accepted 9 November 2026) | 48 B | 20 | pinned: 48 B, first difference +4 | Recover the packed high-byte extraction and alpha mask scheduling before field stores. |
| [`0x0D83C8`](../../src/levels/01_pokitaru/LEVEL_01_0D83C8.c) (accepted 9 November 2026) | 48 B | 20 | pinned: 48 B, first difference +12 | Recover the unsigned-range and zero-sentinel branch layout without reordering the half-width subtraction. |
| [`0x0294C0`](../../src/levels/shared/LEVEL_01_0294C0.c) (accepted 26 November 2026) | 44 B | 20 | pinned: 40 B, first difference +4 | Recover the nested byte-flag tests and the retail boolean return lifetime that adds one operation. |
| [`0x134F68`](../../src/levels/01_pokitaru/LEVEL_01_134F68.c) (accepted 22 November 2026) | 52 B | 15 | pinned: 52 B, first difference +24 | Recover the record field-store and zero-fill grouping after the first six exact operations. |
| [`0x08BE88`](../../src/levels/01_pokitaru/LEVEL_01_08BE88.c) (accepted 9 November 2026) | 36 B | 20 | pinned: 36 B, first difference +12 | Recover the byte and zero-store ordering while retaining the signed -1 constant and the final delay-slot store. |
| [`0x09FB18`](../../src/levels/shared/LEVEL_01_09FB18.c) (now accepted) | 36 B | 20 | pinned: 36 B, first difference +8 | Recover the self-linked node pointer-store order relative to the four zeroed fields. |
| [`0x04B4C0`](../../src/levels/01_pokitaru/LEVEL_01_04B4C0.c) (accepted 9 November 2026) | 32 B | 20 | pinned: 44 B, first difference +5 | The 64-bit clear mask materializes too long; test a natural source form or a narrowly qualified opt-in compiler remedy with prior-mask controls. |
| [`0x06DDE8`](../../src/levels/shared/LEVEL_01_06DDE8.c) (accepted 9 November 2026) | 36 B | 13 | pinned: 44 B, first difference +20 | The compiler inserts a redundant zero-divisor trap before modulo by the constant 12; qualify a narrow source/compiler remedy with controls for accepted division users. |
| [`0x036648`](../../src/levels/shared/LEVEL_01_036648.c) | 52 B | 20 | Earlier divpad links 56 B and first differs at +40 | The opt-in divisor-load rule reproduces the complete body at every placement. |
| [`0x0B91F0`](../../src/levels/shared/LEVEL_01_0B91F0.c) (accepted 9 November 2026) | 12 B | 20 | pinned: 12 B, first difference +0 | The compiler folds the unsigned constant comparison into a different instruction form; recover the original source or a narrow qualified profile. |
| [`0x049780`](../../src/levels/shared/LEVEL_01_049780.c) (accepted 9 November 2026) | 12 B | 15 | pinned: 8 B, first difference +0 | The no-op C body drops retail's balanced stack frame; establish the frame's source-level cause or original compiler behavior. |
| [`LEVEL_03:0x039678`](../../src/levels/shared/LEVEL_03_039678.c) (accepted 9 November 2026) | 64 B | 7 | pinned: 64 B, first difference +22 | Recover the callback ABI or source-level lifetime that assigns the nested pointer loads to the retail temporaries. |
| [`LEVEL_02:0x1805A0`](../../src/levels/shared/LEVEL_02_1805A0.c) (accepted 9 November 2026) | 60 B | 4 | pinned: 60 B, first difference +18 | Recover the indexed slot access shape that assigns the byte index and slot base to the retail temporaries. |
| [`LEVEL_08:0x20FA38`](../../src/levels/shared/CORE/Lightweight/LW_Anim/LEVEL_08_20FA38.c) (accepted 9 November 2026) | 64 B | 3 | pinned: 64 B, first difference +13 | Recover the original list-initialization loop and end-pointer lifetime before rechecking the shared sites. |
| [`LEVEL_04:0x165538`](../../src/levels/shared/LEVEL_04_165538.c) (accepted 26 November 2026) | 48 B | 3 | pinned: 44 B, first difference +16 | Retain the second byte comparison's result lifetime and final boolean move without artificial compiler steering. |
| [`LEVEL_22:0x1311A0`](../../src/levels/shared/LEVEL_22_1311A0.c) (accepted 26 November 2026) | 64 B | 2 | pinned: 64 B, first difference +2 | Recover the selector source and child-pointer register lifetime around the early sentinel return. |
| [`LEVEL_15:0x11D580`](../../src/levels/15_giant_clank_metalis/LEVEL_15_11D580.c) | 44 B | 2 | Earlier pinned source links 40 B; ordinary divpad links 56 B | The writeback variant emits zero padding words at the overwritten divisor and one before the second division. Both placements link exactly. |
| [`LEVEL_22:0x131218`](../../src/levels/shared/LEVEL_22_131218.c) (accepted 9 November 2026) | 44 B | 2 | pinned: 44 B, first difference +4 | Recover the null and index-bound branch ordering before retrying both sites. |
| [`LEVEL_08:0x1AE4C0`](../../src/levels/08_dayni_moon/LEVEL_08_1AE4C0.c) (accepted 11 November 2026) | 24 B candidate interval | 1 | pinned empty C: 8 B, first difference +0 | Review the two return sequences and incoming references to establish actual function ownership before C promotion. |
| [`LEVEL_16:0x0752D0`](../../src/levels/16_multiplayer_01/LEVEL_16_0752D0.c) (accepted 9 November 2026) | 64 B | 1 | pinned: 64 B, first difference +2 | Recover the loop-end pointer and accumulator register lifetimes while retaining the 0x80 record stride. |
| [`LEVEL_17:0x16A720`](../../src/levels/17_multiplayer_02/LEVEL_17_16A720.c) | 64 B | 1 | pinned: 64 B, first difference +12 with the original retained source | A mode-specific early result and a conditional assignment in the alternate path reproduce the entire body. |
| [`LEVEL_10:0x1E2060`](../../src/levels/10_quodrona/LEVEL_10_1E2060.c) (accepted 9 November 2026) | 60 B | 1 | pinned: 68 B, first difference +4 | Establish the virtual callback prototype and saved-register setup before retrying the indirect call. |
| [`LEVEL_10:0x174150`](../../src/levels/10_quodrona/LEVEL_10_174150.c) (accepted 9 November 2026) | 56 B | 1 | pinned: 56 B, first difference +12 | Recover the subobject pointer and callback-call source shape around the 0x50 record offset. |
| [`LEVEL_16:0x136178`](../../src/levels/shared/LEVEL_16_136178.c) (accepted 9 November 2026) | 56 B | 1 | pinned: 60 B, first difference +16 | Recover the floating constant store and branch layout while preserving the final child update. |
| [`LEVEL_16:0x156D50`](../../src/levels/16_multiplayer_01/LEVEL_16_156D50.c) (accepted 9 November 2026) | 52 B | 1 | pinned: 48 B, first difference +0 | Recover the source and destination field-load schedule for the five record updates. |
| [`LEVEL_17:0x16A7E0`](../../src/levels/17_multiplayer_02/LEVEL_17_16A7E0.c) (accepted 9 November 2026) | 52 B | 1 | pinned: 52 B, first difference +8 | Recover the two-entry loop counter and pointer register lifetimes. |
| [`LEVEL_05:0x07A520`](../../src/levels/05_medical_outpost/LEVEL_05_07A520.c) (accepted 9 November 2026) | 48 B | 1 | pinned: 48 B, first difference +2 | Recover the primary/fallback pointer branch layout and the nested result-pointer lifetime. |
| [`LEVEL_10:0x088F10`](../../nonmatching/levels/LEVEL_10_088F10.c) | 48 B | 1 | pinned: 32 B, first difference +4 | Recover the nullable flag test without the compiler shortening the masked boolean expression. |
| [`LEVEL_07:0x1C3468`](../../src/levels/07_dreamtime/LEVEL_07_1C3468.c) (accepted 9 November 2026) | 44 B | 1 | pinned: 44 B, first difference +8 | Recover the early-return branch and second-child preload schedule. |
| [`LEVEL_09:0x1A01B0`](../../src/levels/09_inside_clank/LEVEL_09_1A01B0.c) (accepted 9 November 2026) | 44 B | 1 | pinned: 44 B, first difference +8 | Recover the early-return branch and second-child preload schedule. |
| [`LEVEL_09:0x1A0718`](../../src/levels/09_inside_clank/LEVEL_09_1A0718.c) (accepted 26 November 2026) | 44 B | 1 | pinned: 44 B, first difference +2 | Recover the three-condition boolean accumulator and state-compare register lifetimes. |
| [`LEVEL_18:0x17A768`](../../src/levels/18_multiplayer_03/LEVEL_18_17A768.c) (accepted 9 November 2026) | 44 B | 1 | pinned: 44 B, first difference +8 | Recover the early-return branch and second-child preload schedule. |
| [`LEVEL_02:0x166B00`](../../src/levels/02_ryllus/LEVEL_02_166B00.c) (accepted 9 November 2026) | 40 B | 1 | pinned: 40 B, first difference +2 | Recover the byte-counter load, clear store and limit-pointer register order. |
| [`LEVEL_02:0x1A3510`](../../src/levels/02_ryllus/LEVEL_02_1A3510.c) (accepted 9 November 2026) | 40 B | 1 | pinned: 40 B, first difference +2 | Recover the byte-counter load, clear store and limit-pointer register order. |
| [`LEVEL_02:0x1D9670`](../../src/levels/02_ryllus/LEVEL_02_1D9670.c) (accepted 9 November 2026) | 40 B | 1 | pinned: 36 B, first difference +2 | Recover the indexed record's separate +4 subrecord address and output-register lifetime. |
| [`LEVEL_16:0x1599E8`](../../src/levels/16_multiplayer_01/LEVEL_16_1599E8.c) (accepted 9 November 2026) | 40 B | 1 | pinned: 32 B, first difference +2 | Recover the two independent stride calculations; the compiler shortens the conditional stride. |
| [`LEVEL_16:0x177F60`](../../src/levels/16_multiplayer_01/LEVEL_16_177F60.c) (accepted 9 November 2026) | 40 B | 1 | pinned: 40 B, first difference +2 | Recover the byte-counter load, clear store and limit-pointer register order. |

### Short local data relocations (5 November 2026)

Forty-four site-specific 12- and 16-byte C sources in USA levels 01–06 link
exactly at their reviewed placements (664 distinct and placement bytes). Each
body has one local HI16/LO16 relocation pair; none calls a named import. The
sources express seven small data-access forms with the correct address for
their own module. Byte similarity across levels alone does not justify a
shared source. The complete 21-module gate verifies the linked addresses and
retail bytes for all accepted placements.

Another 147 site-specific 12- and 16-byte C bodies in USA levels 07–24 link
exactly (2,180 distinct and placement bytes). They use 147 local HI16 and 149
local LO16 relocations; two bodies read and clear the same byte through two
LO16 sites. None has a named import. For `LEVEL_24:0x1A5B78`, Ghidra did not
create a function label, but the candidate inventory records a direct call
from `0x19BF98`, a complete 16-byte return interval with no tail, and no
overlap. Its own linked C and the full module gate are exact. These are
reviewed boundaries and placements, not a claim that all remaining short
intervals are functions.

Another 229 20-byte USA placements link exactly from 210 C sources (4,580
placement bytes, 4,200 distinct-source bytes). Twenty levels share one
[`ALPHASORT` reset source](../../src/levels/shared/LEVEL_01_08F2F8.c): its two
named imports and their relocation roles are identical at every site. The
other 209 sources use their own local data targets. The complete 21-module
gate checks every linked placement and named import identity.

The next 162 reviewed 24-byte local-data placements link exactly from 155 C
sources (3,888 placement bytes, 3,720 distinct-source bytes). Seven pairs in
levels 15 and 21 use one source per pair after verifying equal retail bodies,
data targets, relocation roles and linked bytes at both sites. The other
sources retain their site-specific data addresses. The complete 21-module
gate verifies all linked placements.

The subsequent 267 reviewed 28-byte placements with local HI16/LO16 pairs
link exactly from 253 C sources (7,476 placement bytes, 7,084 distinct-source
bytes). A typed field and a separate record pointer preserve the retail base
and field offset where a flattened address changed the instructions. An
unsigned bit test shortened the frontend mask body; the signed positive
comparison above preserved its explicit mask. Fourteen source reuses were
verified by relinking at each target before the 21-module gate passed.

Another 209 reviewed 28-byte call wrappers with one relocation link exactly
from 201 C sources (5,852 placement bytes, 5,628 distinct-source bytes).
Local calls keep their measured targets; imported calls keep their symbol
names. Eight identical sources were relinked at each placement before the
complete 21-module gate passed.

Another 81 reviewed 28-byte local-data placements with three or four local
relocations link exactly from 76 C sources (2,268 placement bytes, 2,128
distinct-source bytes). Seven ordinary C forms cover paired global reads,
conditional updates, byte extraction, a pointer-based difference, bitmask
updates and a global maximum. Five identical sources were relinked at their
second level placement before the complete 21-module gate passed.

Another 246 reviewed 32-byte call wrappers link exactly from 238 C sources
(7,872 placement bytes, 7,616 distinct-source bytes). Their local calls keep
the measured targets, and 20 imported `memset` calls keep that exact name.
The pointer and floating-point argument forms were confirmed by the retail
register use; eight identical sources were relinked at their other placement
before the complete 21-module gate passed.

Another 131 reviewed 32-byte local-data placements with one HI16/LO16 pair
link exactly from 125 C sources (4,192 placement bytes, 4,000 distinct-source
bytes). Six identical sources were relinked at their second placement before
the complete 21-module gate passed. Byte and record-field source forms retain
the retail base and displacement where a flattened Ghidra address did not.

Another 94 reviewed 32-byte placements with three, four or six relocations
link exactly from 90 C sources (3,008 placement bytes, 2,880 distinct-source
bytes). The imported `SND_Fixup` call retains its exact name at 20 sites; 21
other sites retain local call targets. Code-pointer arguments are distinguished
from level-data pointers using the measured code boundary. For the three-global
store form, placing the two zero stores first in C yields the retail byte
store first after compilation. Four identical sources were relinked at both
sites before the complete 21-module gate passed.

Another 209 reviewed 36-byte call bodies link exactly from 182 C sources
(7,524 placement bytes, 6,552 distinct-source bytes). All call relocations
are local and retain their measured targets. Floating-point arguments,
unsigned literal width and an output-pointer argument explain three
otherwise incorrect call shapes. Twenty-seven identical sources were
relinked at their other placements before the complete 21-module gate passed.

Another 186 reviewed 36-byte placements with two relocations link exactly
from 179 C sources (6,696 placement bytes, 6,444 distinct-source bytes).
Seven identical sources were relinked at their second placement before the
complete 21-module gate passed. Signed bounds, natural branch direction and
the arithmetic expression tree preserve the retail instruction order.

Another 230 reviewed 36-byte placements with three to eight relocations
link exactly from 222 C sources (8,280 placement bytes, 7,992 distinct-source
bytes). The 20 named `SND_FixupSoundSignaturesIOP` imports keep their identity;
other calls keep their local target. Callback pointers into code are kept
distinct from level-data addresses. Measured byte fields, record offsets,
signed literal width and store order account for the exact C forms. Eight
identical sources were relinked at both sites before the 21-module gate passed.

Another 226 reviewed 40-byte call bodies link exactly from 204 C sources
(9,040 placement bytes, 8,160 distinct-source bytes). Thirteen imported
`SignalSema` calls keep their exact name; the other calls retain their local
target. The retail argument register use showed a forwarded semaphore ID,
floating-point constants and a longer wrapper that inserts an argument into
the outgoing register bank. Twenty-two identical sources were relinked at
both sites before the 21-module gate passed.

Another 256 reviewed 40-byte placements with two relocations link exactly
from 256 C sources (10,240 placement and distinct-source bytes). Eleven
`g_bRenderPlayerShadow` data imports retain their exact name; other bodies
retain local data references or both local call targets. All 21 complete
modules remain exact.

Another 91 reviewed 40-byte placements in levels 19–24 link exactly from
91 C sources (3,640 placement and distinct-source bytes). Seven further
40-byte placements remain nonmatching with retained C because they reproduce
the signed-test or boolean-conversion differences documented below. The
complete 21-module gate passes; the seven retained bodies earn no C credit.

Another 226 reviewed 40-byte placements with three or more relocations link
exactly from 216 C sources (9,040 placement bytes, 8,640 distinct-source
bytes). Ten C sources each reproduce two placements in levels 15 and 21,
independently recompiled and linked at both sites. The full 21-module gate
passes. Fifteen other sites keep their C attempts in `nonmatching/levels/`
without match credit:

- Thirteen boolean-return bodies (for example,
  [`LEVEL_01:0x0133C0`](../../src/levels/shared/LEVEL_06_0133A8.c)) link 36
  bytes against the 40-byte retail body. The first difference is the branch
  displacement at byte 12; the retail path retains an extra value transfer
  before returning. Natural conditional forms and five qualified `cc1`
  routes did not restore it. Reopen with evidence for the original value
  lifetime or a qualified compiler route.
- Two call wrappers (for example,
  [`LEVEL_02:0x03FBD0`](../../src/levels/02_ryllus/LEVEL_02_03FBD0.c) (accepted 9 November 2026)) link the
  correct 40 bytes but first differ at byte 8. The compiler swaps a parameter
  move with local-address setup. Reopen with a natural source form or a
  qualified compiler route that preserves the retail order.

Another 108 reviewed 44-byte one-call placements link exactly from 96 C
sources (4,752 placement bytes, 4,224 distinct-source bytes). Twelve
additional placements reuse a source only after it linked exactly at every
site. Five integer-modulo bodies (including `rand` callers) were 52 bytes
with the default zero-divisor guard and become exact at 44 bytes using the
existing source-specific `-mno-check-zero-division` flag. The level-body gate
now applies `config/cflags.txt` entries to accepted body sources, while
`tools/cflags.py` recognizes their placement-table sources. All 21 complete
modules pass; the flag is limited to the five measured bodies. Eighty other
44-byte placements retain C without match credit:

- Forty record-update wrappers (for example,
  [`LEVEL_01:0x04DA70`](../../nonmatching/levels/LEVEL_01_04DA70.c)) link at 40
  rather than 44 bytes, first differing at byte 5 where the retail preserves
  another input-register copy. Natural record layouts, value types and five
  other qualified `cc1` routes did not restore it. Reopen with evidenced
  input lifetimes or a qualified compiler route.
- Twenty signed-condition wrappers (for example,
  [`LEVEL_01:0x0035D0`](../../src/levels/shared/LEVEL_01_0035D0.c) (accepted 11 November 2026)) link at 44
  bytes but first differ at byte 13: the signed comparison result uses a
  different register. Natural early-return and typed forms and five other
  qualified `cc1` routes did not select the retail register.
- Twenty constant-comparison wrappers (for example,
  [`LEVEL_01:0x0413E8`](../../src/levels/01_pokitaru/LEVEL_01_0413E8.c) (accepted 9 November 2026)) link at 44
  bytes but first differ at byte 6: the constant and field load use opposite
  registers. Natural comparison forms and five other qualified `cc1` routes
  did not select the retail allocation. Reopen both comparison families with
  source or compiler evidence for their original value lifetimes.

Another 200 reviewed 44-byte two-relocation placements link exactly from
192 C sources (8,800 placement bytes, 8,448 distinct-source bytes). Eight
extra placements reuse a source only after the canonical file linked exactly
at both sites. All 21 complete modules pass. Eighty-three other placements
keep useful C attempts under `nonmatching/levels/` without match credit:

- Twenty pointer-table guards (for example,
  [`LEVEL_01:0x024A38`](../../src/levels/01_pokitaru/LEVEL_01_024A38.c) (accepted 10 November 2026)) link at 44
  bytes but first differ at byte 0: the compiler folds a nonzero check and
  upper bound into one adjusted unsigned range test. Nested conditions,
  five qualified `cc1` routes and scoped flags did not preserve both checks.
- Twenty-five byte-mask setters (for example,
  [`LEVEL_01:0x027480`](../../src/levels/01_pokitaru/LEVEL_01_027480.c) (accepted 10 November 2026)) link at 44
  bytes but first differ at byte 4, where clear-mask normalization and
  indexed-address setup are scheduled in the opposite order. Typed record
  and operand-order forms and qualified compiler routes did not restore it.
- Twenty boolean-return bodies (for example,
  [`LEVEL_01:0x0639B8`](../../src/levels/01_pokitaru/LEVEL_01_0639B8.c) (accepted 26 November 2026)) link at 40
  instead of 44 bytes; the first difference at byte 8 is the branch span.
  The retail retains an extra value transfer. A wider return reaches 44 bytes
  but selects a different conditional move.
- Fifteen flag-mask queries (for example,
  [`LEVEL_01:0x132F48`](../../src/levels/01_pokitaru/LEVEL_01_132F48.c) (accepted 26 November 2026)) link at 40
  instead of 44 bytes, first differing at byte 2 in register allocation.
  Direct C folds both masks into 28 bytes. Reopen these families with source
  or compiler evidence for the original value lifetimes and scheduling.
- Three isolated condition bodies (for example,
  [`LEVEL_04:0x0B7C58`](../../src/levels/04_metalis/LEVEL_04_0B7C58.c) (accepted 22 November 2026)) link at 40
  instead of 44 bytes, first differing at byte 4. Recover the original
  condition form before retrying.

Another 155 reviewed 44-byte three-relocation placements link exactly from
146 C sources (6,820 placement bytes, 6,424 distinct-source bytes). Nine
extra placements reuse a source only after the canonical file linked exactly
at both sites. The natural C for the 40 global-update wrappers also preserves
the first local call's return value through the global store. All 21 complete
modules pass. One call wrapper,
[`LEVEL_10:0x0C5D98`](../../src/levels/10_quodrona/LEVEL_10_0C5D98.c) (accepted 9 November 2026), remains
nonmatching: pinned C links 44 bytes but first differs at byte 4, where the
global-address setup precedes forwarded argument copies. Natural argument
types, five qualified `cc1` routes and scoped scheduling flags did not restore
the retail order. Reopen with an evidenced source form or qualified compiler
route; this retained C earns no match credit.

Another 115 reviewed 44-byte four-relocation placements link exactly from
109 C sources (5,060 placement bytes, 4,796 distinct-source bytes). Six
additional placements reuse a source only after the canonical file linked
exactly at both sites. The 20 named `PS2HEAP_Free__FPv` imports keep their
retail name. All 21 complete modules pass. Twenty two-global zero queries
remain nonmatching (for example,
[`LEVEL_01:0x025580`](../../src/levels/01_pokitaru/LEVEL_01_025580.c) (accepted 9 November 2026)): pinned C
links 44 bytes but first differs at byte 8, where the first branch span and
second global load are scheduled differently. Nested and typed conditions,
five other qualified `cc1` routes and scoped flags did not restore the retail
flow. Reopen with an evidenced source form or compiler route; they earn no C
credit.

All 130 reviewed 44-byte placements with five or six relocations link exactly
from 124 C sources (5,720 placement bytes, 5,456 distinct-source bytes). Six
additional placements reuse a source only after it linked exactly at both
sites. For 80 two-global call wrappers, 60 require reading the second value
before the call and 20 require direct arguments; this preserves the retail
order of the two address setups. Twenty other bodies require 64-bit C values
to reproduce the two quadword stores. All 21 complete modules pass; no new C
attempt is parked for this scope.

Another 342 reviewed 48-byte placements with one or two relocations link
exactly from 329 C sources (16,416 placement bytes, 15,792 distinct-source
bytes). Thirteen extra placements reuse a source only after it linked exactly
at both sites. Four signed-modulo wrappers use the existing source-specific
`-mno-check-zero-division` flag. Twenty wrappers call an error path that is
nonreturning in the matching C; a read-only decompilation of the exemplar
callee shows an indirect call followed by unconditional self-recursion.
A packed C structure reproduces the unaligned 16-byte copy in
`LEVEL_24:0x0BEAE8` without instruction assembly. The full 21-module gate
passes. Eleven other sites retain useful C without match credit:

- Five bounded-index wrappers (for example,
  [`LEVEL_16:0x022C28`](../../src/levels/16_multiplayer_01/LEVEL_16_022C28.c)) link 48
  bytes but first differ at byte 6 in the range-result register and branch
  layout. Natural positive-branch and local-result forms and five qualified
  `cc1` routes did not reproduce the retail sequence. The example was later
  [accepted after contract and control-flow corrections](#context-assisted-structural-search-27-november-2026).
- Five record-reset wrappers (for example,
  [`LEVEL_16:0x112480`](../../src/levels/16_multiplayer_01/LEVEL_16_112480.c) (accepted 9 November 2026)) link 44
  rather than 48 bytes and first differ at byte 4: the compiler omits a
  record-pointer copy and schedules the byte clear before the call rather
  than in its delay slot. Typed records and natural store orders did not
  restore it.
- One nested-condition wrapper,
  [`LEVEL_02:0x16F9F8`](../../src/levels/02_ryllus/LEVEL_02_16F9F8.c) (accepted 9 November 2026), links 48
  bytes but first differs at byte 14 in the condition register. A direct
  expression and five qualified `cc1` routes did not select the retail
  register. Reopen these families with source-value lifetime or a qualified
  compiler route that explains the register and branch choices.

Another 116 reviewed 48-byte placements with three relocations link exactly
from 111 C sources (5,568 placement bytes, 5,328 distinct-source bytes).
Five extra placements reuse a source only after it linked exactly at both
sites, and all 21 complete modules pass. Two address-clear wrappers
([`LEVEL_15:0x0F73A0`](../../src/levels/15_giant_clank_metalis/LEVEL_15_0F73A0.c) (accepted 9 November 2026),
[`LEVEL_21:0x0F73A0`](../../src/levels/15_giant_clank_metalis/LEVEL_15_0F73A0.c) (accepted 9 November 2026)) remain
nonmatching: pinned C links 36 bytes against 48 retail bytes and first
differs at byte 16. It folds `base + 0x40000 + 0x4048` into one address,
while retail materializes `0x40000` separately. Natural pointer, array and
integer-base forms and scoped flags did not keep both additions. Reopen with
evidence for the original data layout or a qualified compiler route; these
two retained sources earn no match credit.

Another 99 reviewed 48-byte placements with four or more relocations link
exactly from 95 C sources (4,752 placement bytes, 4,560 distinct-source
bytes). Four extra placements reuse a source only after it linked exactly
at both sites. Fifty named `memset` imports retain their retail name, and
all 21 complete modules pass. Forty-three sites retain useful C attempts
without match credit:

- Twenty two-global boolean tests (for example,
  [`LEVEL_01:0x0A7330`](../../src/levels/01_pokitaru/LEVEL_01_0A7330.c) (accepted 26 November 2026)) link 44
  bytes against 48 retail bytes. The first difference is the branch span
  at byte 12; retail keeps an additional boolean transfer. Wide-return and
  local-result forms and five qualified `cc1` routes did not reproduce it.
- Twenty table setters (for example,
  [`LEVEL_01:0x0CB260`](../../src/levels/01_pokitaru/LEVEL_01_0CB260.c))
  initially linked to 48 bytes with register differences. At these
  call sites the result register is overwritten immediately after
  return. The void signature and record layout now reproduce all
  twenty placements with the pinned compiler.
- Two floating-point condition bodies (for example,
  [`LEVEL_22:0x0571F8`](../../src/levels/22_skyboard_kalidon/LEVEL_22_0571F8.c) (accepted 14 November 2026)) link 44
  bytes against 48 retail bytes and first differ at byte 4. Retail has a
  scheduling gap after materializing floating-point zero before comparing;
  five qualified `cc1` routes omit it. Reopen with a qualified, narrowly
  tested compiler or assembler scheduling remedy.
- One float-and-call body,
  [`LEVEL_02:0x001410`](../../src/levels/02_ryllus/CAMERA_SetFov__Ff_LEVEL_02.c) (accepted 9 November 2026), links 44
  bytes against 48 retail bytes and first differs at byte 12. Retail copies
  the input float before its first call and stores that copy in the call's
  delay slot. Reopen with source-value lifetime or qualified compiler
  evidence. None of these 43 attempts earns C match credit.

Another 301 reviewed 52-byte placements with one relocation link exactly
from 290 C sources (15,652 placement bytes, 15,080 distinct-source bytes).
Eleven additional placements reuse a source only after an independent exact
link at each target, and all 21 complete USA modules pass. The source forms
include record and conditional-call wrappers, bounded loops, field updates
and floating-point arguments. The linked register choices establish where a
call receives the record pointer or a floating-point value; signed `-1`
uses the retail single immediate instruction where an unsigned constant
would expand to two. No candidate in this scope remains nonmatching.

Another 346 reviewed 52-byte placements with two or more relocations
link exactly from 328 C sources (17,992 placement bytes, 17,056
distinct-source bytes). Eighteen extra placements reuse a source only
after an independent exact link at the target. All 21 complete USA
modules pass. Fifty-one other placements retain publishable C without
match credit:

- Twenty bound-checked record clears (for example,
  [LEVEL_01:0x0B2618](../../src/levels/01_pokitaru/LEVEL_01_0B2618.c) (accepted 9 November 2026))
  link 48 against 52 bytes and first differ at byte 4. The compiler
  removes the retail boolean complement and shortens the branch.
- Twenty lazy pointer initializers (for example,
  [LEVEL_01:0x1EEA20](../../src/levels/01_pokitaru/LEVEL_01_1EEA20.c) (accepted 11 November 2026))
  link 48 against 52 bytes and first differ at byte 8. The compiler
  folds a pointer-null guard, including with an inline C helper.
- Five four-entry table clears (for example,
  [LEVEL_02:0x028F80](../../src/levels/02_ryllus/LEVEL_02_028F80.c) (accepted 9 November 2026))
  link 52 bytes but first differ at byte 8 because the global base
  and field offset combine and loop registers change.
- Two masked global setters (for example,
  [LEVEL_04:0x0B7E80](../../src/levels/04_metalis/LEVEL_04_0B7E80.c) (accepted 9 November 2026))
  link 52 bytes but first differ at byte 30 in the final address register.
- Two global read wrappers (for example,
  [LEVEL_15:0x0F52D8](../../src/levels/15_giant_clank_metalis/LEVEL_15_0F52D8.c) (accepted 9 November 2026))
  link 40 against 52 bytes and first differ at byte 4 in the staged
  global address calculation.
- Two fallback indexed reads (for example,
  [LEVEL_22:0x1311E0](../../src/levels/22_skyboard_kalidon/LEVEL_22_1311E0.c) (accepted 9 November 2026))
  link 52 bytes but first differ at byte 6 in the index-mask register.

For the bound checks, lazy initializers, table clears, masked setters
and fallback reads, five other already qualified compiler routes did
not resolve their representative mismatches. Reopen the retained
sources with original type, layout or value-lifetime evidence; any new
compiler remedy needs per-source qualification and complete-module gates.

Another 417 reviewed 56-byte placements with one to three relocations
link exactly from 402 C sources (23,352 placement bytes, 22,512
distinct-source bytes). Fifteen extra placements reuse a source only
after an independent exact link at the target; all 21 complete USA
modules pass. Eighty-one other placements retain publishable C without
match credit. The largest recurring blockers are:

- Twenty conditional call results (for example,
  [LEVEL_01:0x023B38](../../src/levels/01_pokitaru/LEVEL_01_023B38.c) (accepted 9 November 2026)):
  pinned C links 56 bytes but first differs in the post-call branch
  and field load at byte 35.
- Twenty 24-byte-stride call wrappers (for example,
  [LEVEL_01:0x0A6000](../../src/levels/01_pokitaru/LEVEL_01_0A6000.c) (accepted 22 November 2026)):
  pinned C links 56 bytes but first differs at byte 2 in register
  allocation for the stride and data base.
- Sixteen indexed record lookups (for example,
  [LEVEL_01:0x16B640](../../src/levels/01_pokitaru/LEVEL_01_16B640.c) (accepted 11 November 2026)):
  pinned C links 52 bytes and first differs at byte 28 in the
  conditional table-entry tests.

The remaining 25 retained C bodies cover global-state checks, four-entry
scans, float-argument calls and isolated field access or return-value
differences. Their source comments record the measured first difference
and a concrete reopening condition. New compiler or type hypotheses
need an isolated exact link and the complete-module gate before promotion.

Another 236 reviewed 56-byte placements with four or more relocations
link exactly from 226 C sources (13,216 placement bytes, 12,656
distinct-source bytes). Ten additional placements reuse a source only
after an independent exact link at the target; all 21 complete USA
modules pass. The [LEVEL_19:0x1515C8](../../src/levels/19_multiplayer_04/LEVEL_19_1515C8.c)
body has a verified complete return and one direct local caller despite
having no Ghidra function entry; its linked C reproduces all 56 bytes.

Forty more placements retain publishable C without match credit:
twenty 36-byte-stride table clears (for example,
[LEVEL_01:0x0744A0](../../src/levels/01_pokitaru/LEVEL_01_0744A0.c) (accepted 9 November 2026))
first differ at byte 2 in global and table register allocation; twenty
two-global initializers (for example,
[LEVEL_01:0x0D1800](../../src/levels/01_pokitaru/LEVEL_01_0D1800.c) (accepted 14 November 2026))
first differ at byte 6 in global address register and store scheduling.
Each retained C links 56 bytes. Five other already qualified compiler
routes failed both representatives. Reopen with evidenced table layout
or initializer value lifetime before qualifying a source-specific remedy.

Another 383 reviewed 60-byte placements with one to four relocations
link exactly from 366 C sources (22,980 placement bytes, 21,960
distinct-source bytes). Seventeen additional placements reuse a source
only after an independent exact link at the target; all 21 complete
USA modules pass.

Forty-six placements retain publishable C without match credit.
Twenty indexed-table lookups (for example,
[LEVEL_01:0x11A248](../../src/levels/01_pokitaru/LEVEL_01_11A248.c) (accepted 11 November 2026))
link 60 bytes but differ at byte 6 in masked-index and table-base
registers. Fifteen conditional call wrappers (for example,
[LEVEL_01:0x023C68](../../src/levels/01_pokitaru/LEVEL_01_023C68.c) (accepted 9 November 2026))
link 60 bytes but choose another comparison register and argument
schedule. Five paired-array clears, two extended-argument float calls,
two indirect calls and two shift results retain their measured first
difference and reopening condition in their C comments. A new source
or compiler hypothesis must pass isolated links and complete-module
gates before receiving C credit.

A review of 144 putative 60-byte intervals with five or more relocations
found 129 exact 60-byte C placements from 123 sources. Thirteen guarded
pair-array stores retain C without match credit (for example,
[LEVEL_01:0x080C98](../../src/levels/01_pokitaru/LEVEL_01_080C98.c) (accepted 9 November 2026)):
pinned C links 68 bytes and first differs at byte 2 in argument and
global register allocation.

The other two putative intervals, in LEVEL_15.REL and LEVEL_21.REL at
0x0F78B8, each contain **two distinct complete functions**: a 32-byte
global state store followed by a 28-byte call wrapper at 0x0F78D8.
Ghidra recognizes both entries, and each retail body has its own
return. The [call wrapper](../../src/levels/15_giant_clank_metalis/LEVEL_15_0F78D8.c)
links exactly at both placements from one C source. The two
[32-byte stores](../../nonmatching/levels/LEVEL_15_0F78B8.c) retain C
without credit: pinned C links 20 bytes and first differs at byte 0
after folding a staged global address into one constant. Reopen with
evidence for the original data layout or a qualified address route.
No 60-byte match is claimed for those split intervals.

Taken together, this review adds 131 exact placements from 124 C
sources (7,796 placement bytes, 7,408 distinct-source bytes) while
retaining 15 useful nonmatching C bodies. All 21 complete USA modules
remain exact.

A review of 485 candidate 64-byte intervals with relocations found 246
exact placements from 238 C sources (15,744 placement bytes, 15,232
distinct-source bytes). Eight placements reuse the same C after an
independent exact link. The complete 21-module USA gate passes. Natural
loop forms recovered the [array initializer](../../src/levels/01_pokitaru/LEVEL_01_02A118.c)
and the [table search](../../src/levels/02_ryllus/LEVEL_02_027F08.c); correcting
the declared width of `g_bRenderPlayerShadow` recovered five more
placements. Another 230 complete candidate bodies retain measured C in
`nonmatching/`, with their first difference and reopening condition in
the source comments. For example, the [flag update](../../src/levels/01_pokitaru/LEVEL_01_132CD8.c) (accepted 21 November 2026)
still differs in branch-likely scheduling. Nine candidate entries lacked
a Ghidra function at their start; they receive neither C credit nor an
invented boundary until reviewed further.

Three repeated short-body leads remain blocked after further measured trials.
For the 20 [indexed lookups](../../src/levels/01_pokitaru/LEVEL_01_039B18.c) (accepted 9 November 2026),
reordering C locals and nesting the call expression produced the same
64-byte object and byte-6 register difference; three qualified GNU routes
kept that difference, while both SDK routes produced 44 bytes with a
byte-0 difference. For the 40 [conditional byte conversions](../../src/levels/01_pokitaru/LEVEL_01_0881D8.c) (accepted 9 November 2026),
a mutable result and a conditional expression missed the retail
branch-likely instruction; three GNU routes retained a byte-24 difference,
and the SDK routes differed from byte 0. For the 20
[field initializers](../../src/levels/01_pokitaru/LEVEL_01_08BE88.c) (accepted 9 November 2026),
source-order and ordinary structure-field variants still scheduled the
36-byte stores differently at byte 8 across all five qualified routes.
These remain C attempts without match credit; reopen only with evidence
for a different source-level data layout or a qualified scheduling remedy.

The 20 raw-identical 36-byte linked-list initializers now reproduce the
retail body from one [C source](../../src/levels/shared/LEVEL_01_09FB18.c)
(720 placement bytes, 36 distinct-source bytes). The embedded list head
is represented explicitly: its second pointer is addressed relative to
the head rather than through the enclosing node, which reproduces the
retail pointer-store order without assembly or barriers. All 20 isolated
links and all 21 complete USA modules are exact; the former retained
attempt at the representative placement is promoted.

Three more reviewed short-body forms add 59 exact USA placements (9,192
placement bytes, 300 new distinct-source bytes). A
[152-byte flag update](../../src/levels/shared/LEVEL_01_087620.c) and a
[148-byte phase update](../../src/levels/shared/LEVEL_01_0639E8.c) each link
exactly at twenty numbered levels. The phase update alone selects the
hash-pinned `r5900-mfc1` assembler route; the default assembler inserts
an extra load-delay word after `mfc1`. Another nineteen placements reuse
the already accepted [168-byte source](../../src/levels/shared/LEVEL_01_088EC0.c)
without adding a source. All 21 complete USA modules remain exact, and
all previously accepted object pins are unchanged.

Seventeen other reviewed C hypotheses from the same 140–196-byte scope
remain in `nonmatching/` with their first difference and reopening
condition. The [164-byte float clamp](../../src/levels/01_pokitaru/LEVEL_01_0023B0.c) (accepted 9 November 2026)
differs only in one branch destination after natural C restructuring.
The [double classifier](../../src/levels/shared/FRONTEND_023528.c) (accepted 22 November 2026) has a
156-byte extent at the FRONTEND entry and all twenty numbered USA level
placements. The 152-byte Ghidra extent ends at the return instruction.
The following word executes in its delay slot. The 152-byte flow check
therefore leaves a delay slot outside the body, while the 156-byte check
closes at all twenty-one placements. The audit found no incoming direct
edge from outside the body into its interior, and no relocated code
pointer to the final word. Five qualified `cc1` routes did not resolve
the other representative differences.

Four new shared C sources and four existing sources cover 112 exact USA
placements of 84–152 bytes (11,908 placement bytes, 388 new
distinct-source bytes). Thirty-five placements reuse the existing sources
after independent exact links. The new C sources cover a
[100-byte float step](../../src/levels/shared/LEVEL_01_001940.c),
[100-byte status count](../../src/levels/shared/LEVEL_01_07D1C8.c),
[92-byte record write](../../src/levels/shared/LEVEL_01_0B9840.c) and
[96-byte interpolation](../../src/levels/shared/LEVEL_01_12F218.c).
The interpolation preserves the measured zero-valued polynomial terms;
removing those floating-point operations would change NaN behavior.
Only the float step selects the hash-pinned `ee-frozen` assembler;
the default GNU assembler yields 96 bytes from the same C. All 21
complete USA modules remain exact, and the previously accepted source
and placement rows retain their original pins.

Twelve other reviewed C hypotheses remain in `nonmatching/` with their
first difference and reopening condition. For example, the
[88-byte pointer-array removal](../../src/levels/01_pokitaru/LEVEL_01_08BE18.c) (accepted 9 November 2026)
still swaps one commutative address operand near its end. The
[frontend table count](../../src/levels/shared/FRONTEND_025CC0.c) (accepted 9 November 2026) has a
68-byte Ghidra body inside a 72-byte candidate interval; the following
word is nonzero at all 21 placements and receives no C credit or assumed
ownership. Five other qualified compiler routes and two alternate
assemblers did not resolve the retained representative differences.

Fourteen sign-test bodies remain nonmatching (for example,
[`LEVEL_01:0x1337E8`](../../src/levels/01_pokitaru/LEVEL_01_1337E8.c) (accepted 9 November 2026)). Pinned C
links 40 bytes but first differs at byte 28: it reduces the retail signed
comparison to a bit shift. A complemented-value expression and longer signed
type did not match, nor did five other qualified `cc1` routes on the
representative. Reopen with a natural source form or qualified compiler
route that preserves the signed comparison.

Four byte-conjunction bodies also remain nonmatching (for example,
[`LEVEL_16:0x078A30`](../../src/levels/16_multiplayer_01/LEVEL_16_078A30.c) (accepted 22 November 2026)). The retained
40-byte C first differs at byte 24: a conditional move replaces the retail
boolean conversion and register copies. Wide and local-return variants and
five other qualified `cc1` routes did not match. Reopen with evidenced value
lifetimes or a narrowly qualified compiler remedy.

Four pointer-condition bodies remain nonmatching (for example,
[`LEVEL_02:0x1D2090`](../../src/levels/02_ryllus/LEVEL_02_1D2090.c) (accepted 14 November 2026)). The retained
pinned C object has the correct 36-byte length but first differs at byte 2
in the global-pointer and result registers. Nested conditionals, ternary and
pointer-return forms did not select the retail registers; five other
qualified `cc1` routes did not match the representative. Reopen with an
evidenced source-level lifetime or narrowly qualified compiler remedy.

Twenty halfword-mask bodies remain nonmatching (for example,
[`LEVEL_01:0x027528`](../../src/levels/01_pokitaru/LEVEL_01_027528.c) (accepted 9 November 2026)). The pinned C
object is 32 bytes, but first differs at byte 6 because the mask and data
pointer temporaries use the opposite registers. Reordering the operands,
using local pointers, a typed field view and a separate bit-array base did
not change the register assignment. Five other qualified `cc1` routes on
the representative had the same difference. Reopen with a source-level
lifetime that selects the retail registers or a narrowly qualified compiler
remedy; all 20 retained C attempts remain uncounted.

Twenty-one `asyncPs2fioLseek` wrappers remain nonmatching: the existing
[`FRONTEND:0x002620`](../../src/levels/shared/FRONTEND_002620.c) (accepted 10 November 2026) attempt and
20 additional retained level attempts. The pinned object has the correct
28-byte length but first differs at byte 12: the retail call-delay slot has
a 64-bit argument move, while the compiler emits a no-op. Wider, narrower,
pointer and old-style parameter declarations did not recover that move on
the frontend representative; five other qualified `cc1` routes had the
same difference. Reopen with source-level ABI evidence or a narrowly
qualified compiler remedy.

The self-calling bodies at [`LEVEL_15:0x093E00`](../../src/levels/15_giant_clank_metalis/LEVEL_15_093E00.c) (accepted 9 November 2026)
and [`LEVEL_21:0x093E00`](../../src/levels/15_giant_clank_metalis/LEVEL_15_093E00.c) (accepted 9 November 2026)
also remain nonmatching. The retail has an explicit 28-byte call and return,
while pinned C folds the recursive call to a 24-byte loop (first difference
at byte 0). The available `cc1` rejects `-fno-optimize-sibling-calls`.
Reopen with a natural source form or a qualified compiler profile that keeps
the call without changing its behavior.

Twenty 20-byte local global-copy bodies remain nonmatching despite one
authored C source per site under `nonmatching/levels/` (for example,
[`LEVEL_01:0x08CDC8`](../../src/levels/01_pokitaru/LEVEL_01_08CDC8.c) (accepted 9 November 2026)).
The pinned compiler emits the same 20-byte length but first differs at
body byte 2 by exchanging the source-address and copied-word temporary
registers. Typed pointers, arrays and a one-word structure, as well as
the qualified SDK and GNU trial profiles on the representative, did not
change this mismatch. The 20 candidate sites remain uncounted until a
source-level lifetime or narrowly qualified compiler remedy reproduces
all retail bytes and the complete modules.

Another 463 relocation-bearing candidate bodies of 68–100 bytes have matching
Ghidra body extents. Pure C under the pinned GNU EE route reproduces **260
placements from 211 authored sources** (23,600 placement bytes and 19,236
distinct-source bytes). Forty-nine placements reuse a canonical source after
an independent exact link and object-hash check. Examples include the
[four-call wrapper](../../src/levels/01_pokitaru/LEVEL_01_0C0B18.c),
[global-state call guard](../../src/levels/01_pokitaru/LEVEL_01_0BC530.c) and
[callback-list traversal](../../src/levels/01_pokitaru/LEVEL_01_09FA48.c).
All 21 complete USA modules remain exact; the prior source and placement rows
are unchanged.

The other 203 candidate bodies retain pure C in `nonmatching/levels/`, with
their linked size, first difference and a source-level reopening condition in
each file. For example, the
[guarded removal](../../src/levels/01_pokitaru/LEVEL_01_0BB340.c) (accepted 9 November 2026) currently links
108 rather than 100 bytes, while the
[frontend stack wrapper](../../src/levels/frontend/dpsub_FRONTEND.c) (accepted 9 November 2026) links 100
bytes but differs from its first byte. These receive no C credit. The
relocation-masked shapes used to select the sites were research leads; they
did not by themselves establish source sharing or match status.

Another 424 relocation-bearing candidate sites of 104–152 bytes have
Ghidra-corroborated complete body extents. Four pure C forms reproduce **83
placements from 79 authored sources** (11,700 placement bytes and 11,136
distinct-source bytes). Four placements reuse canonical C after independent
exact links and equal object hashes. The forms are a
[140-byte pool-slot search](../../src/levels/frontend/FRONTEND_01E2F0.c),
[136-byte indexed-object traversal](../../src/levels/frontend/FRONTEND_022B48.c),
[144-byte allocation](../../src/levels/frontend/__cp_push_exception_FRONTEND.c) and
[144-byte saved-flags callback](../../src/levels/01_pokitaru/LEVEL_01_088A90.c).
Only the allocation selects the already pinned `sdk991111` compiler route;
the other three use the default profile. All 21 complete USA modules remain
exact, with previous source and placement pins unchanged.

Sixteen other representative C attempts remain in `nonmatching/levels/`,
with measured first differences and specific reopening conditions. The
[140-byte frontend division](../../src/levels/frontend/FRONTEND_012600.c) (accepted 22 November 2026)
requires the source-specific `-mno-check-zero-division` flag to reach the
correct length but still differs at byte 36. The
[108-byte float packet](../../src/levels/01_pokitaru/LEVEL_01_1D1BD0.c) (accepted 27 November 2026) has a
callee signature corroborated as float, float, pointer, pointer, int. Its earlier
112-byte attempt first differed at byte 12; the 26 November replacement reproduces
the complete 108-byte body. The other 341 candidate
sites have no new matching credit from this review. Relocation-masked
similarity alone still does not establish C source identity.

Another 394 relocation-bearing candidate sites of 80–100 bytes have
Ghidra-corroborated complete body extents. Six pure C forms reproduce **117
placements from 112 authored sources** (10,508 placement bytes and 10,068
distinct-source bytes). Five placements reuse canonical C after independent
exact links and equal object hashes. The forms are a
[84-byte countdown wrapper](../../src/levels/01_pokitaru/LEVEL_01_028510.c),
[84-byte guarded record loop](../../src/levels/01_pokitaru/LEVEL_01_013368.c),
[88-byte float-indexed table lookup](../../src/levels/01_pokitaru/LEVEL_01_0001A8.c),
[92-byte ATRAC fade wrapper](../../src/levels/01_pokitaru/LEVEL_01_18D2E0.c),
[100-byte record initializer](../../src/levels/01_pokitaru/LEVEL_01_06AF60.c) and
[92-byte callback-array traversal](../../src/levels/01_pokitaru/LEVEL_01_07DCD8.c).
They use the default pinned C and assembler route. All 21 complete USA
modules remain exact, and previous source and placement pins are unchanged.

Fourteen other representative C attempts remain in `nonmatching/levels/`
with measured first differences and reopening conditions. The
[88-byte packed-table initializer](../../src/levels/01_pokitaru/ENGINE/par/LEVEL_01_0974A8.c)
originally reached the correct length with the source-specific
`-mno-check-zero-division` flag and differed at byte 2. Computing the block
address before the first store reproduces all twenty level placements. The
[80-byte frontend state guard](../../src/levels/frontend/FRONTEND_021438.c) (accepted 9 November 2026)
links 72 bytes and first differs at byte 32; the retail retains a redundant
state check that must not be introduced as purposeless C. The other 277
candidate sites receive no new matching credit from this review. Their
masked structural similarity is not a source-identity proof.

Another 409 relocation-bearing candidate sites of 156–200 bytes have
Ghidra-corroborated complete body extents. Four pure C forms reproduce **82
placements from 78 authored sources** (15,492 placement bytes and 14,736
distinct-source bytes) under the default pinned route. Four placements reuse
canonical C after independent exact links and equal object hashes. These
forms are a
[176-byte pointer-field initializer](../../src/levels/frontend/FRONTEND_0170D0.c),
a [196-byte range update](../../src/levels/frontend/FRONTEND_012690.c), a
[192-byte effect-state update](../../src/levels/01_pokitaru/LEVEL_01_066230.c) and a
[192-byte guarded state update](../../src/levels/01_pokitaru/LEVEL_01_04A998.c).
Previous source and placement pins are unchanged.

Sixteen other representative C attempts remain in `nonmatching/levels/` with
measured first differences and specific reopening conditions. For example,
the [200-byte effect call](../../src/levels/01_pokitaru/LEVEL_01_0DC120.c) (accepted 22 December 2026) links to
the right length under the already qualified `gnu-ee-trial-divpad` route but
first differs at byte 4 in 64-bit mask construction. The
[196-byte pointer clamp](../../src/levels/01_pokitaru/LEVEL_01_055018.c) (accepted 9 November 2026) links to
200 bytes and first differs at byte 2. The qualified SDK, GNU trial and
division-pad compiler routes emit the same 200-byte object for that source. The
[196-byte refcounted list removal](../../src/levels/frontend/__cp_pop_exception_FRONTEND.c) (accepted 27 November 2026)
links 220 bytes and first differs at byte 8 because the fallback call extends
the link-pointer lifetime. The
[200-byte path CRC](../../src/levels/01_pokitaru/LEVEL_01_10F380.c) (accepted 22 December 2026) links 108 bytes
and differs from its first byte; its separator scan remains unresolved.
The other 327 candidate sites receive no new matching credit; masked
structural similarity remains a research lead only.

Another 363 bounded USA candidate placements of 104–196 bytes were reviewed
without relocations. Twenty raw-identical groups each have matching Ghidra
body extents and one normalized pseudocode form across their sites. This
supports source-sharing experiments but does not qualify a shared C source.
One pure C exemplar per group remains under `nonmatching/levels/` with its
linked length, first difference and reopening condition. None is exact, so
the accepted placement tables and progress reports are unchanged.

The [matrix-vector calculation](../../src/levels/shared/LEVEL_01_126078.c) (accepted 14 November 2026)
links to the correct 136-byte length but still differs at byte 8 after a
source-level load-order change. The
[bitfield decoder](../../src/levels/shared/FRONTEND_00B928.c) (accepted 9 November 2026) links to the
correct 104-byte length but first differs at byte 1; unsigned byte input
corrected the earlier 92-byte candidate. The
[enumerated-type test](../../src/levels/shared/LEVEL_01_0374B8.c) (accepted 9 November 2026) links 128
rather than 132 bytes and first differs at byte 2. For five close
representatives, the qualified default, GNU trial, division-pad and SDK
compiler routes did not resolve the mismatch. All 363 placements remain
uncounted until the source reproduces each complete body and the full-module
gate passes.

Another 402 bounded USA relocation-bearing candidate sites of 76–80 bytes
have Ghidra-corroborated complete body extents. Five pure C forms reproduce
**122 placements from 107 authored sources** (9,512 placement bytes and 8,324
distinct-source bytes) under the default pinned route. Fifteen placements
reuse a canonical source after independent exact links and equal object
hashes. The forms are a
[four-call sequence](../../src/levels/shared/LEVEL_01_002570.c),
[six-call sequence](../../src/levels/01_pokitaru/LEVEL_01_01B630.c),
[allocation and named `memset`](../../src/levels/01_pokitaru/LEVEL_01_10F7D8.c),
[callback wrapper](../../src/levels/01_pokitaru/__is_pointer__FPv_LEVEL_01.c),
[frontend state guard](../../src/levels/frontend/FRONTEND_0032E8.c) and
[frontend forwarding wrapper](../../src/levels/frontend/FRONTEND_00ECF0.c).
The prior source and placement pins remain unchanged.

Fourteen other representative C attempts remain under `nonmatching/levels/`
with measured first differences and reopening conditions. The
[80-byte conditional call](../../src/levels/01_pokitaru/LEVEL_01_0D7680.c) (accepted 9 November 2026)
reached the correct length and matches through byte 33 after changing its
source branch order, but its equality test still lowers differently. The
[80-byte global table search](../../src/levels/01_pokitaru/LEVEL_01_074D60.c) (accepted 9 November 2026)
links 72 bytes and first differs at byte 18 in its end-pointer traversal.
The other 280
candidate sites receive no new match credit. A relocation-masked form remains
a research lead until every claimed placement links exactly.

Another 402 bounded USA relocation-bearing candidate sites of 68–76 bytes
have Ghidra-corroborated complete body extents and one normalized pseudocode
form per selected group. Five pure C forms reproduce **101 placements from
96 authored sources** (7,192 placement bytes and 6,836 distinct-source bytes)
under the default pinned route. Five placements reuse canonical C after
independent exact links and equal object hashes. The forms are a
[frontend loop](../../src/levels/frontend/FRONTEND_003B10.c),
[named `memset` call](../../src/levels/01_pokitaru/LEVEL_01_018800.c),
[global table search](../../src/levels/01_pokitaru/LEVEL_01_07A538.c),
[guarded call chain](../../src/levels/01_pokitaru/LEVEL_01_0A75C8.c) and
[stack-buffer call](../../src/levels/01_pokitaru/LEVEL_01_068CF0.c).
Previous source and placement pins remain unchanged.

Fifteen other representative C attempts remain in `nonmatching/levels/` with
measured first differences and reopening conditions. The
[frontend global reset](../../src/levels/frontend/FRONTEND_021668.c) (accepted 9 November 2026) has the
correct 68-byte length after changing its source control flow, but first
differs at byte 23 in its branch form and register use. The
[68-byte forwarding helper](../../src/levels/01_pokitaru/LEVEL_01_0362D8.c) (accepted 26 November 2026) links
60 bytes after accounting for two additional call arguments; its stack
argument convention remains unresolved. The other 301 candidate sites gain
no match credit. Relocation-masked similarity alone does not qualify a shared
source or prove a match.

Another 279 bounded USA relocation-bearing candidate sites of 68 bytes have
Ghidra-corroborated complete body extents and one normalized pseudocode form
per selected group. Seven pure C forms reproduce **120 placements from 97
authored sources** (8,160 placement bytes and 6,596 distinct-source bytes)
under the default pinned route. Twenty-three placements reuse canonical C
after independent exact links and equal object hashes. Notably, the
[paired named `memset` calls](../../src/levels/shared/LEVEL_01_1318D0.c) use one
source at twenty raw-identical placements. Other forms include a
[two-call global mask](../../src/levels/01_pokitaru/LEVEL_01_087E00.c),
[call and global stores](../../src/levels/01_pokitaru/LEVEL_01_0A7360.c),
[shared record layout](../../src/levels/01_pokitaru/LEVEL_01_0C48D8.c) and
[conditional state wrapper](../../src/levels/04_metalis/LEVEL_04_1C71F0.c).
Previous source and placement pins remain unchanged.

Thirteen other representative C attempts remain under `nonmatching/levels/`
with measured first differences and reopening conditions. The
[global sentinel test](../../src/levels/01_pokitaru/LEVEL_01_0A6958.c) (accepted 26 November 2026) links 48
rather than 68 bytes, while the
[halfword bit update](../../src/levels/16_multiplayer_01/LEVEL_16_024FE8.c) (accepted 9 November 2026) links 64 bytes
and first differs at byte 2. The other 159 candidate sites receive no match
credit. Relocation-masked similarity alone does not qualify source reuse.

Another 353 bounded USA relocation-bearing candidate sites of 72–84 bytes
have Ghidra-corroborated complete body extents. Nine pure C forms reproduce
**158 placements from 153 authored sources** (12,236 placement bytes and
11,844 distinct-source bytes) under the default pinned route. Five placements
reuse canonical C after independent exact links and equal object hashes.
The forms include
[hashed-value stores](../../src/levels/01_pokitaru/LEVEL_01_0B5C78.c),
[four calls with a saved global](../../src/levels/01_pokitaru/LEVEL_01_0B6F78.c),
[three repeated calls](../../src/levels/01_pokitaru/LEVEL_01_028DC0.c),
[state initialization](../../src/levels/01_pokitaru/LEVEL_01_075420.c) and a
[0x58-byte record field](../../src/levels/01_pokitaru/LEVEL_01_024468.c) at offset
0x3c. The last source uses the record base corroborated by its linked
instructions; treating that field as an isolated global left a byte-56
difference. Previous source and placement pins remain unchanged.

Eleven other representative C attempts remain under `nonmatching/levels/`
with measured first differences and reopening conditions. The
[related record lookup](../../nonmatching/levels/LEVEL_01_0246D0.c) links 80
rather than 84 bytes after adopting the same record base, while the
[global table scan](../../src/levels/01_pokitaru/LEVEL_01_079BD0.c) (accepted 25 November 2026) has the correct
72-byte length but first differs at byte 6 in register allocation. The other
195 candidate sites receive no match credit. One masked group also has ten
normalized Ghidra pseudocode variants, so its apparent structural similarity
does not by itself establish a shared C definition.

Another 385 bounded USA relocation-bearing candidate sites were reviewed:
366 sites of 84–100 bytes and 19 sites of an 80-byte named ATRAC stop wrapper.
All have Ghidra-corroborated complete body extents. Six pure C forms reproduce
**119 placements from 113 authored sources** (11,120 placement bytes and
10,560 distinct-source bytes) under the default pinned route. Six placements
reuse canonical C after independent exact links and equal object hashes.
The forms include [two function-address dispatchers](../../src/levels/01_pokitaru/LEVEL_01_079608.c),
[graphics setup](../../src/levels/01_pokitaru/CORE/Lightweight/LW_Model/LEVEL_01_0349B8.c),
[guarded global calls](../../src/levels/01_pokitaru/LEVEL_01_0C9620.c),
[four-call initialization](../../src/levels/01_pokitaru/LEVEL_01_019420.c) and the
[ATRAC stop wrapper](../../src/levels/01_pokitaru/LEVEL_01_18D290.c).

The dispatchers initially linked to the correct 100-byte length but differed
because numeric comparison constants lowered with `ori`; naming the compared
functions produced the retail relocations and exact links. The ATRAC wrapper
was reopened from its retained C using evidence that the named import takes
the instance stored in the list entry. Its prior
`nonmatching/levels/LEVEL_01_18D290.c` file is removed on promotion.
Fifteen other representative C attempts remain under `nonmatching/levels/`
with measured first differences and reopening conditions. The other 266
candidate sites receive no match credit. Previous source and placement pins
remain unchanged.

Another 478 bounded USA relocation-bearing candidate sites of 104–128 bytes
have Ghidra-corroborated complete body extents. Five pure C forms reproduce
**124 placements from 118 authored sources** (15,204 placement bytes and
14,468 distinct-source bytes) under the default pinned route. Six placements
reuse canonical C after independent exact links and equal object hashes.
The forms include a [file-close loop](../../src/levels/frontend/FRONTEND_002888.c)
using the named `ps2fioClose` import,
[UI state handling](../../src/levels/frontend/FRONTEND_01E438.c),
[named `sscanf`](../../src/levels/frontend/FRONTEND_01CB08.c),
[guarded frees](../../src/levels/01_pokitaru/LEVEL_01_110C88.c) and
[conditional calls](../../src/levels/01_pokitaru/LEVEL_01_023AB8.c).

The file-close loop initially linked to the correct 120-byte length but
first differed at byte 83: an early `return 0` caused a constant to replace
the saved close result. Breaking the loop and returning that result once
reproduced all 42 placements. Fifteen other representative C attempts remain
under `nonmatching/levels/` with measured first differences and reopening
conditions. For example, the
[frontend text scan](../../nonmatching/levels/FRONTEND_00C448.c) has the correct
128-byte length but differs at byte 4 in its saved registers, and the
[frontend copy wrapper](../../src/levels/frontend/FRONTEND_024958.c) (accepted 9 November 2026) links 124
bytes but differs from the start of its prologue. The other 354 candidate
sites receive no match credit. Previous source and placement pins remain
unchanged.

Another 410 bounded USA candidate sites of 129–175 bytes were measured in
November 2026. Thirteen C forms reproduced 268 placements exactly; see
`docs/gates/level-c-witness.md`. Seven representative forms remain blocked, each
retained under `nonmatching/levels/` and none counted:

- `FRONTEND.REL:0x014838` (168 B) matches its first 78 bytes. The retail and
  the pinned chain disagree on the `high`/`found` registers, on duplicate
  epilogues and on the loop rotation.
- `LEVEL_01.REL:0x0B5868` (172 B) matches through body byte 84; four
  instructions of the clamp block are ordered differently.
- `FRONTEND.REL:0x01C9C0` (160 B) matches its first 32 bytes. The retail
  computes `dst + len + 1` once and reuses it for the terminator store and the
  return; the pinned chain materialises two addresses. The [lowercase copy](../../src/levels/shared/FRONTEND_01C9C0.c) now
  reproduces all 21 USA placements.
- `LEVEL_01.REL:0x007AD8` (168 B) has an exact frame and prologue; the first
  difference is the floating-point register that receives `D_00217E88[2]`.
- `LEVEL_01.REL:0x029548` (168 B) links 168 bytes. The default chain differs
  at body byte 4; `gnu-ee-trial-divpad` moves the difference to two swapped
  delay slots at body byte 60.
- `LEVEL_01.REL:0x02E488` (164 B) matches through body byte 70; only the
  register of the second `addiu 0x1F` differs, and the rest follows from it.
- `LEVEL_01.REL:0x036F58` (160 B) links 148 bytes. The loop body is identical
  instruction by instruction, but the prologue loses a second `heap` register
  and merges the guard's `end - heap` with the count's. Settled on
  22 December 2026 as
  [C++](../../src/levels/01_pokitaru/LEVEL_01_036F58.cc): the type-tag helpers
  of the standard library heap take the iterator by reference, which keeps the
  second register.

Another 1,666 bounded USA candidate sites of 129–200 bytes were measured in
November 2026. Seventeen C forms reproduced 361 placements exactly; see
`docs/gates/level-c-witness.md`. Forty-seven representative forms remain blocked and
are retained under `nonmatching/levels/` with their measured difference and a
reopening condition; none is counted. The measured blockers cluster into four
classes:

- **Register allocation permutations**: the same instructions are present but
  a pair of temporaries is allocated in the opposite registers (for example
  `LEVEL_01.REL:0x0C3AA8` and the float-register permutation of
  `LEVEL_02.REL:0x059F40`).
- **Prologue and epilogue order**: `FRONTEND.REL:0x0026B0` differs only in the
  restore order (`s1,s0,s2,ra` instead of `s0,s1,s2,ra`), and
  `LEVEL_02.REL:0x09EA50` hoists the division constant after the register
  saves.
- **Constant materialisation and hoisting**: `LEVEL_01.REL:0x0DD080`
  reassociates the `|5`, `LEVEL_01.REL:0x0AE658` folds a `+4` that the retail
  materialises in a delay slot, and `LEVEL_01.REL:0x0D9248` rotates five
  constants through the argument registers.
- **Flow reconstruction**: `LEVEL_01.REL:0x0C9AA8` merges `lui` pairs the
  retail keeps distinct, and `LEVEL_01.REL:0x0D0E28` duplicates a table-scan
  test that the retail keeps as two top-tested loops.

One form needs a measured flag rather than new C: `LEVEL_02.REL:0x0C07A0`
links 200 bytes only with `-mno-check-zero-division`. Two exact forms require
the `gnu-ee-trial-divpad` profile (see `level-c-witness.md`).

Another 1,206 bounded USA candidates of 104–200 bytes were measured in two
later scopes. Twenty forms reproduced 459 placements exactly; twenty-eight
representative forms remain blocked and are retained under
`nonmatching/levels/` with measured differences and reopening conditions. The
new evidence adds four reusable facts:

- **Assembler expansion of 64-bit constants.** The pinned GNU assembler
  expands a `dli` as `ori`/`dsll16`; the retail uses `lui`/`ori`/`dsll3`/`ori`.
  SN `Ps2EeAs` reproduces the retail expansion. It is now registered as the
  per-source `ps2eeas` level-body assembler for the measured 18 placements;
  its SHA-256 is the one already pinned for the boot reconstruction.
- **Hazard nop after `mtc1`.** One 168-byte body is exact only with the same
  `ee-frozen` assembler; the pinned GNU assembler omits the coprocessor hazard
  nop, the `gnu-ee-trial` assembler emits 164 bytes.
- **Adjacent-store swap.** GCC 2.9 exchanges two independent adjacent stores of
  the same value. Writing the source stores in the opposite order restores the
  retail order; `volatile` was measured as unnecessary and is not used.
- **Conditional-move conversion.** GCC 2.9 converts a branch-based value
  selection (`sltu`/`xori`/`beqz`/two `addiu`) into a conditional move in
  `jump.c`; a real 0/1 boolean used as a value is the remaining hypothesis.

Two forms need a different allocation behaviour rather than a new source form:
`LEVEL_02.REL:0x0E3A10` and `LEVEL_03.REL:0x0B9E58` differ only in the register
holding a live temporary, across all six qualified cc1 profiles. Both are
accepted since 22 December 2026 with the SN compiler; the cells of the second
are an array inside the row record.

Another 559 bounded USA candidates of 148–192 bytes were measured in the next
scope. Eighteen forms reproduced 334 placements exactly; twelve representative
forms remain blocked and are retained under `nonmatching/levels/`. The new
evidence adds:

- **Assembler and alignment together.** One 164-byte body needs the `ps2eeas`
  route *and* `-malign-functions=2`: the GNU assembler binds the internal join
  label after the compare/coprocessor-branch hazard nop (body byte 128 wrong),
  `ps2eeas` alone pads the section to 168 bytes, and the alignment flag brings
  it back to 164 with all 19 placements exact.
- **64-bit soft-float frame.** One 152-byte body is exact only under
  `sdk991111`: the retail saves its registers at 16-byte spacing for a body
  that manipulates 64-bit values, while the pinned chain uses 8-byte spacing.
- **32-bit mask encoding.** The retail forms a zero-extended 32-bit -1 with
  `addiu`/`dsrl32`; GCC uses `lui 0xFFFF`/`dsrl32`. Same value, same size, two
  immediate bytes differ; all six cc1 profiles agree.
- **Floating-point allocation order.** Two parked forms differ only in `f1`/`f4`
  versus `f0`/`f3` (or `v0`/`v1`) allocation while every instruction and size
  match.
- **Gate symbol resolution.** Generic source-level names resolve in the private
  harness through retail relocations but not in the repository gate, which
  accepts only imports/exports and `func_`/`D_<address>`. A shared source must
  be expanded to per-site sources with the measured names before promotion.

### Bounded USA short-body near misses (November 2026)

Forty-eight representative pure-C attempts for selected bodies of at most 200 bytes were recompiled and linked at their stated USA sites. All 48 remain nonmatching; their forms account for 414 individually measured nonmatching placements, with no C match credit. Twenty-two representatives link at the retail length, twenty are shorter, and six are longer. A matching length or relocation-masked shape does not extend a measurement to untested placements. The useful sources are retained under `nonmatching/levels/` with their first differences and reopening conditions.

- **Register lifetimes and call ABI.** The [frontend table lookup](../../src/levels/frontend/FRONTEND_01F1A0.c) (accepted 10 November 2026) links 104/104 bytes but swaps two temporary registers from byte 62; its caller's second-argument type also needs review. The [global fade selector](../../src/levels/02_ryllus/LEVEL_02_069E68.c) (accepted 22 November 2026) links 148/152 bytes and changes the branch at byte 8 because the global pointer and stack bound have different lifetimes. The [global state initializer](../../src/levels/01_pokitaru/LEVEL_01_035988.c) (accepted 14 November 2026) links 100/104 bytes and first differs at byte 2 in its base-register allocation.
- **Control flow, delay slots and returns.** The [byte-store helper](../../src/levels/01_pokitaru/LEVEL_01_133FE8.c) (accepted 9 November 2026) links 132/132 bytes but lacks the retail callee-argument move in the call delay slot at byte 52. The [copy wrapper](../../src/levels/01_pokitaru/LEVEL_01_1EBBD0.c) (accepted 9 November 2026) uses the qualified `sdk991111` profile and preserves the named `memcpy` import, yet links 120/124 bytes: after an exact 92-byte prefix it emits a tail jump instead of the retail call and return. The [signed clamp](../../src/levels/01_pokitaru/LEVEL_01_0B9D20.c) (accepted 22 November 2026) links 140/140 bytes but selects a shift where retail uses a signed comparison at byte 92.
- **Layout, aliasing and store order.** The [twelve-byte record copy](../../src/levels/shared/FRONTEND_015E68.c) (accepted 9 November 2026) links 144/140 bytes and differs from entry, leaving its alignment and copy-before-guard ABI open. The [rotation matrix](../../src/levels/shared/LEVEL_01_123F10.c) (accepted 14 November 2026) links 144/144 bytes but first changes the sine/cosine store and float-register schedule at byte 16. The [float-state initializer](../../src/levels/01_pokitaru/LEVEL_01_0589C0.c) (accepted 9 November 2026) links 192/196 bytes; constant loading and field-store order diverge from byte 13.
- **Integer width and lowering.** The [packed 64-bit field return](../../src/levels/01_pokitaru/LEVEL_01_03B368.c) (accepted 11 November 2026) reproduces the initial unaligned load/copy but links 44/72 bytes; the remaining stack-word reconstruction and masks require a faithful source form. The [partial-product multiplication](../../src/levels/shared/__muldi3_shared.c) (accepted 26 November 2026) has the correct 96-byte length but differs at entry in multiplier and register order. The [upper-coordinate helper](../../src/levels/01_pokitaru/LEVEL_01_0AD0C0.c) (accepted 14 November 2026) links 132/132 bytes and first differs at byte 26 in the operand order of two additions; preserve the original upper-Y calculation when reopening it.
- **Assembler and alignment.** The [bit-mask helper](../../src/levels/shared/LEVEL_01_03C450.c) (accepted 27 November 2026) earlier linked 152/148 bytes with the qualified per-source `ps2eeas` route and first differed at byte 6. The 26 November replacement reproduces the complete 148-byte body; its measured `-malign-functions=2` option removes the final alignment word.

The 132-byte [resource-selection body](../../src/levels/01_pokitaru/LEVEL_01_089B60.c) (accepted 9 November 2026) has a separate **defined-behavior blocker**. An earlier C version linked exactly at 20 USA placements with `1U << item[-1]`, but `item[-1]` is a byte and a 32-bit C shift is undefined when it is at least 32. The R5900 variable shift uses only the low five bits. The reviewed direct callers in the representative level do not prove that the byte is in 0..31; their record pointers come from resource data, and an all-ones flag mask does not bound the shift. The retained defined C uses `1U << (item[-1] & 31U)` and links 136/132 bytes, first differing at byte 20 at all 20 placements. None of those placements receives match credit. Reopen only with a range proof covering every applicable producer/caller or a qualified compiler route that reproduces the retail from defined C.

#### Further bounded USA short-body blockers (November 2026)

In the reviewed USA selection, 45 representative pure-C attempts still differ from retail after isolated links. Their handoffs record 460 nonmatching placements; 18 representatives link at the retail length, 19 shorter and eight longer. These are measured source leads, not C match credit, and a masked form does not extend one representative's result to untested sites.

- **Register lifetimes, branches and calls (earlier measurements).** The [tag parser](../../src/levels/shared/CORE/Lightweight/LW_Model/LEVEL_01_034678.c) (accepted 27 November 2026) links 112/112 bytes but first changes constant placement at +17; the [global scan](../../src/levels/02_ryllus/LEVEL_02_07B648.c) (accepted 9 November 2026) links 72/80 bytes and loses the base copy and guarded load schedule at +18. The [previous-field call](../../src/levels/01_pokitaru/LEVEL_01_062DB8.c) (accepted 27 November 2026) links 148/148 bytes but differs at +52: recover its argument preparation without adding a parameter that contradicts the callee ABI. The [stack-argument forwarding body](../../src/levels/02_ryllus/LEVEL_02_03AD20.c) (accepted 26 November 2026) earlier linked 60/68 bytes. The tag parser, previous-field call and stack-argument forwarding body now reproduce their complete retail extents after the 26 November source and prototype corrections; the global scan records an older result.
- **Floating-point scheduling and assembler scope.** The [matrix product](../../nonmatching/levels/LEVEL_02_12EDC0.c) links 196/196 bytes but assigns the first float registers differently from +2; recover live ranges under a qualified compiler route. The [two-division body](../../nonmatching/levels/LEVEL_02_03B090.c) links 56/52 bytes: retail needs two latency words before its first division and one before its second, while the available division-padding route adds two to both. A route change needs per-source qualification and regression controls.
- **Integer width, address expressions and defined behavior.** The [aligned-address helper](../../src/levels/shared/LEVEL_01_058738.c) (accepted 9 November 2026) links 60/60 bytes but first differs at +15 because retail uses aligned-address OR semantics rather than addition. The [64-bit mask builder](../../src/levels/shared/LEVEL_01_03C0E8.c) (accepted 26 November 2026) links 56/52 bytes and needs the original constant expansion. The [72-byte shift helper](../../src/levels/02_ryllus/LEVEL_02_028C90.c) (accepted 9 November 2026) retains defined C and links 76 bytes, first differing at +48; its privately exact unmasked shift needs a proof that every applicable value is below 32, or a qualified route that matches from defined C.
- **Partial masked forms.** The [124-byte output helper](../../src/levels/02_ryllus/LEVEL_02_05E888.c) (accepted 9 November 2026) has 12 nonmatching placements (132/124 bytes, first difference +60) alongside seven separately exact placements. Recover its stack loads and call behavior for the per-module output stub; do not promote the remaining 12 by masked similarity.
- **Semantic holds.** The earlier 132-byte resource-selection shift at LEVEL_01.REL:0x089B60 described above remains uncredited without an input-range proof. The [124-byte byte conversion](../../src/levels/shared/LEVEL_01_132280.c) (accepted 9 November 2026) links 116/124 bytes without a redundant zero guard; the privately exact guarded C is held because that guard is unreachable after the lowercase-range test. Reopen only with credible source-level evidence for the guard or a natural defined C match. At the previous snapshot, the 68-byte setter at `LEVEL_02.REL:0x07BCA0` was locally exact but uncredited because accepted callers declared a zero-argument prototype; the measured resolution below supersedes that hold.

**Resolved: 68-byte setter/getter ABI chain (USA).** The 68-byte
[setter](../../src/levels/02_ryllus/LEVEL_02_07BCA0.c) passes its object key to an
80-byte getter and writes the selected value. A complete accepted-C callgraph
review found 322 direct edges through this chain. Correcting the declarations
in 153 accepted C sources preserved their object hashes at 160 placements;
36 compatible controls remained unchanged. Nineteen setter placements now
link exactly from 18 canonical C sources, with 114 terminal callees reviewed
as Ghidra boundary/ABI witnesses rather than credited C. The pinned USA
complete-program gate passes 21/21 modules with no named-import mismatch.
This fixes the previous local ABI hold, without claiming indirect-call or
runtime validation, PAL matches, or a game-wide function denominator.

#### Later bounded USA short-body measurements (November 2026)

In this reviewed USA selection, 42 representative pure-C attempts still differ from retail at 669 individually tested placements; none of those placements earns C match credit. Seventeen representatives link at the retail length, 23 shorter and two longer. Across all 1,229 selected sites, 489 have accepted C, 669 are measured nonmatches, and 71 remain semantic holds; none is untested. A matching length or masked form does not prove source identity.

- **Register and loop lifetimes.** The [signed bit extractor](../../src/levels/02_ryllus/LEVEL_02_03BE70.c) (accepted 26 November 2026) links 88/92 bytes, first difference +36: recover the separate result-register transfer. The [record linker](../../src/levels/shared/ENGINE/par/LEVEL_01_098018.c) (accepted 9 November 2026) links 92/92 bytes, first difference +10: recover its first-pointer register and source multiplication, and establish the count-zero domain before promoting a replacement.
- **Floating-point allocation.** The [weighted-coordinate body](../../nonmatching/levels/LEVEL_02_121690.c) links 160/160 bytes but differs from entry in the absolute-value and accumulator FPR schedule. The [three-product update](../../src/levels/shared/LEVEL_01_055C38.c) (accepted 9 November 2026) links 92/96 bytes, first difference +4 in its stack spills. Reopen these with measured live ranges or a qualified per-source compiler route, preserving the original arithmetic order.
- **Calls and return flow.** The [two-argument caller](../../src/levels/01_pokitaru/LEVEL_01_1B63C8.c) (accepted 9 November 2026) links 116/116 bytes, first difference +42, while its accepted callee still declares one argument; reconcile both sides of that ABI before credit. The [guarded getter](../../src/levels/02_ryllus/LEVEL_02_07AA10.c) (accepted 26 November 2026) links 92/96 bytes, first difference +28: retain its pointer-key contract while restoring the boolean temporary and branch schedule.
- **Defined operations and unexplained frames.** The [byte-indexed bit update](../../src/levels/02_ryllus/LEVEL_02_027CB8.c) (accepted 9 November 2026) links 80/84 bytes, first difference +2; an explicit low-five-bit shift mask is needed for defined behavior over all byte values. The [global division body](../../nonmatching/levels/LEVEL_02_09DB78.c) links 104/88 bytes, first difference +4; establish a nonzero divisor invariant or defined divide-zero behavior before promotion. The [empty body](../../src/levels/shared/LEVEL_01_049780.c) (accepted 9 November 2026) links 8/12 bytes from plain C, first difference +0; explain the retail transient frame rather than adding dead or volatile locals for bytes.

**Semantic holds, separately uncredited.** Five defined C witnesses are retained separately under `nonmatching/levels/`: the [168-byte list walker](../../src/levels/01_pokitaru/LEVEL_01_154D58.c) (accepted 9 November 2026) needs a nonzero record-count invariant; the [136-byte float conversion](../../src/levels/01_pokitaru/LEVEL_01_06AD30.c) (accepted 9 November 2026) needs a finite, bounded input; and the [80-byte selector](../../src/levels/01_pokitaru/LEVEL_01_025098.c) (accepted 9 November 2026) needs a non-null callee result on all paths. The [76-byte wrapper](../../src/levels/01_pokitaru/LEVEL_01_16B020.c) (accepted 11 November 2026) and [72-byte wrapper](../../src/levels/01_pokitaru/LEVEL_01_144050.c) (accepted 10 November 2026) link byte-exact in isolation but remain uncredited because accepted callers use conflicting ABI declarations. The [80-byte return-code wrapper](../../src/levels/02_ryllus/LEVEL_02_0DE010.c) (accepted 9 November 2026) and [72-byte four-call wrapper](../../src/levels/01_pokitaru/LEVEL_01_0B6EC0.c) (accepted 9 November 2026) use defined natural C that links 80/80 bytes (first difference +34) and 52/72 bytes (first difference +6), respectively; their privately exact XOR test and one-iteration loop have no independent source justification. None of these holds is C match credit. Reopen only with the stated range, ABI or source evidence and then repeat isolated links and the complete-program gate.

#### USA bounded bodies of 68–76 bytes (9 November 2026)

This USA selection covers the 40–76-byte bounded candidates whose relocation-masked form had no retained attempt. Nine representative pure-C attempts still differ from retail and earn no credit; 25 other forms are byte-exact but held for ABI review. Equal length is not a match.

- **Loop induction.** The [pool-slot claim](../../src/levels/shared/LEVEL_16_15D9A8.c) (accepted 14 November 2026) and its [0x2D0-displacement sibling](../../src/levels/shared/LEVEL_16_14D788.c) (accepted 9 November 2026) link 68/68 bytes under `sdk991111`, first difference +8: the retail keeps the pool base as the induction pointer and reads the slot flag by displacement, while the compiler folds the displacement into the pointer; the pinned and `gnu-ee-trial` profiles keep a separate counter (60 bytes). Find a loop or element form that keeps the displacement out of the induction variable.
- **Address constants and register choice.** The [clamped counter decrement](../../src/levels/18_multiplayer_03/LEVEL_18_114188.c) (accepted 9 November 2026) links 68/72 bytes, first difference +4: the retail adds the 0x18 field offset after materialising the global, the compiler folds it into the address constant. The [table-entry division](../../src/levels/10_quodrona/LEVEL_10_173168.c) (accepted 14 November 2026) needs `gnu-ee-trial-divpad` for its division and links 72/72 bytes, first difference +8, with the index product in another register. The [timer start or stop](../../src/levels/10_quodrona/LEVEL_10_19B498.c) (accepted 11 November 2026) links 68/68 bytes, first difference +4: the retail places the float zero in the second float argument register; establish that parameter from callee or caller evidence before retrying.
- **Branch and tail layout.** The [mode selector](../../src/levels/22_skyboard_kalidon/LEVEL_22_11BBC0.c) (accepted 26 November 2026) (68/68 bytes, +28) becomes a conditional move in every measured form and profile; the [identifier test](../../src/levels/07_dreamtime/LEVEL_07_1983A8.c) (accepted 26 November 2026) (68/72 bytes, +24) lacks the retail copy of the comparison into a second result register; the [kind-to-class mapping](../../src/levels/03_kalidon/LEVEL_03_193860.c) (accepted 26 November 2026) (68/68 bytes, +28) keeps a separate case-3 block where the retail shares one return; the [leading-entry count](../../src/levels/16_multiplayer_01/LEVEL_16_168C98.c) (accepted 9 November 2026) (68/68 bytes, +4) fills the first delay slot with the counter reset instead of the list base. Recover the original statement shapes; do not add dead code.

**ABI holds, separately uncredited.** Twenty-five forms (78 placements) link byte-exact, but their prototypes disagree with an accepted callee definition or with accepted callers. The largest are the [resource registration](../../src/levels/01_pokitaru/LEVEL_01_1D4138.c) (accepted 11 November 2026) (13 placements; the accepted callee is defined with four `long long` parameters and no return value), the [sub-record reset](../../src/levels/01_pokitaru/LEVEL_01_0EFB00.c) (accepted 11 November 2026) (12 placements; it passes an argument to the shared empty stub), the [tag-and-mask update](../../src/levels/03_kalidon/LEVEL_03_177C18.c) (accepted 9 November 2026) (7 placements) and the [bounded table cell](../../src/levels/16_multiplayer_01/LEVEL_16_0220C8.c) (accepted 11 November 2026) (5 placements; the accepted callers disagree with each other). Reopen by reconciling those prototypes while keeping every accepted object hash, then relink each placement and rerun the complete-module gate.

#### USA bounded bodies of 61–120 bytes (9 November 2026)

Parallel attempts covered the 240 smallest relocation-masked forms of 61–120 bytes that had no retained attempt. Eighty-two representative pure-C attempts still differ from retail and earn no credit; 35 of them link at a different length. The eleven closest attempts (equal length, at most four differing words) are retained under `nonmatching/levels/` with their measured first difference and a reopening condition:

- **Statement and scheduling order.** [LEVEL_04:0x14F6F8](../../src/levels/04_metalis/LEVEL_04_14F6F8.c) (accepted 9 November 2026) and [LEVEL_04:0x1DDE00](../../src/levels/04_metalis/LEVEL_04_1DDE00.c) (accepted 9 November 2026) schedule a load or a constant before the counter update; [LEVEL_16:0x15D590](../../src/levels/16_multiplayer_01/LEVEL_16_15D590.c) (accepted 9 November 2026) fills its first loop delay slot differently; [LEVEL_16:0x021FA8](../../src/levels/16_multiplayer_01/LEVEL_16_021FA8.c) (accepted 14 November 2026) leaves empty a delay slot in which the retail copies the table pointer.
- **Register order.** [LEVEL_15:0x029980](../../src/levels/15_giant_clank_metalis/CORE/Lightweight/LW_Model/LEVEL_15_029980.c) (accepted 9 November 2026) differs only in the order of two prologue saves under `gnu-ee-trial`; [LEVEL_07:0x1DC8A8](../../src/levels/07_dreamtime/LEVEL_07_1DC8A8.c) (accepted 22 November 2026) swaps the registers of two float constants; [LEVEL_01:0x000A08](../../src/levels/01_pokitaru/LEVEL_01_000A08.c) (accepted 11 November 2026) swaps two table-base loads.
- **Boolean results and addresses.** [LEVEL_18:0x15A048](../../src/levels/18_multiplayer_03/LEVEL_18_15A048.c) (accepted 9 November 2026) and [LEVEL_18:0x159CF0](../../src/levels/18_multiplayer_03/LEVEL_18_159CF0.c) (accepted 14 November 2026) produce a different final flag test; [LEVEL_15:0x137288](../../src/levels/15_giant_clank_metalis/LEVEL_15_137288.c) (accepted 9 November 2026) differs only in the form of one stack temporary address; [LEVEL_22:0x10EE78](../../src/levels/22_skyboard_kalidon/LEVEL_22_10EE78.c) (accepted 9 November 2026) derives its flags pointer from another register.

**ABI holds, separately uncredited.** In the same selection and the extended accepted families, 219 placements in 63 forms link byte-exact but disagree with an accepted callee definition or accepted callers: 78 conflicts differ only between pointer and integer arguments, 64 in the argument count and 49 in whether a value is returned. Many involve shared stubs such as `FRONTEND_0025B0.c` and `FRONTEND_001E08.c`. Reopen them together by reconciling those prototypes while keeping every accepted object hash, then relink each placement and rerun the complete-module gate.

#### USA bounded bodies of 100–200 bytes (9 November 2026)

Parallel attempts covered the 748 relocation-masked forms of 100–200 bytes that had no retained attempt; 124 forms are now accepted. The other attempts stay outside the repository for a measured retry pass and earn no credit.

**ABI holds, separately uncredited.** In this selection 748 placements in 104 forms link byte-exact (102,236 placement bytes) but disagree with an accepted callee definition or accepted callers. Of the 1,007 conflicts, 322 differ in the argument count, 291 only between pointer and integer arguments, 273 in whether a value is returned and 121 in other argument classes. The largest group uses the return value of accepted per-level helpers that are defined as `void` (for example [LEVEL_03_0FB398.c](../../src/levels/03_kalidon/LEVEL_03_0FB398.c)); many others pass arguments to the empty shared stub [FRONTEND_001E08.c](../../src/levels/shared/FRONTEND_001E08.c), which is defined without parameters at 2,219 placements. One representative per form is retained under `nonmatching/levels/`. Reopen them by reconciling those prototypes with the accepted definitions and callers while keeping every accepted object hash, then relink each placement and rerun the complete-module gate.

#### Prototype review of the held 61–200-byte bodies (9 November 2026)

Two rules that keep every linked byte released 142 of the held placements: a caller's `void` declaration of a callee whose accepted definition returns a value now takes that return class, and accepted parameterless constant stubs whose callers pass arguments moved to six typed stub sources at 127 placements. The other **899 byte-exact placements in 175 forms** (108,520 placement bytes) stay held, with one representative each under `nonmatching/levels/`. Most remaining conflicts differ between pointer and integer arguments or in the argument count. Casting at each call would only hide the disagreement: when a caller passes small integer constants where an accepted definition declares pointers, the accepted definition is the likelier error. Reopen them per callee family: recover the parameter types from the callee body and all of its callers, correct the accepted definition and every accepted caller while each keeps its object hash, then relink the held placements and rerun the complete-module gate.

#### Retry passes over open forms of up to 200 bytes (9 November 2026)

Two retry passes restarted from earlier attempts: of 446 forms with a retained attempt, 37 now match, and of 200 forms whose first attempt in the 61–200-byte selections did not match, 29 do. Their 211 retained files left `nonmatching/levels/`; the entries above that cited them are marked accepted and link the accepted sources. The remaining attempts stay outside the repository for a further measured pass and earn no credit.

**ABI holds, separately uncredited.** 294 byte-exact placements in 22 forms (25,784 placement bytes) disagree with an accepted callee definition or accepted callers after the two prototype rules. Their representative sources are under `nonmatching/levels/`; for 16 forms that already had a retained attempt, the byte-exact candidate sits beside it under [`nonmatching/levels/alternatives/`](../../nonmatching/levels/alternatives/) with an `_abi_hold` suffix. Reopen them like the other ABI holds above.

A second retry pass matched 57 more forms; their 112 retained files left `nonmatching/levels/` and the entries above that cited them now link the accepted sources. **ABI holds:** 203 byte-exact placements in 23 forms (18,464 placement bytes) stay held, with representatives under `nonmatching/levels/` or, beside an earlier retained attempt, under `nonmatching/levels/alternatives/` with an `_abi_hold` suffix.

A third retry pass and a review of address variants of accepted sources matched 113 more forms; their 216 retained files left `nonmatching/levels/` and the entries above that cited them now link the accepted sources. **ABI holds:** 228 byte-exact placements in 53 forms (24,660 placement bytes) stay held, with representatives under `nonmatching/levels/` or, beside an earlier retained attempt, under `nonmatching/levels/alternatives/`.

The rest of the third retry pass matched 57 more forms; their 148 retained files left `nonmatching/levels/` and the entries above that cited them now link the accepted sources. **Withdrawn or refused exact C:** [FRONTEND:0x0249D8](../../nonmatching/levels/alternatives/FRONTEND_0249D8_volatile.c) links 140/140 bytes only because a callee's return type points at a `volatile` 64-bit value, which forces the retail 64-bit load; it was accepted in #229 and is withdrawn, with its earlier [attempt](../../src/levels/frontend/FRONTEND_0249D8.c) (accepted 11 November 2026) restored. [FRONTEND:0x012600](../../nonmatching/levels/alternatives/FRONTEND_012600_zero_temp.c) and its 20 level copies link 140/140 bytes only through a local zero temporary in a clamp; the natural `if (quotient < 0) quotient = 0;` links 144 bytes (19 differing words, first at +0x34). Retry both by recovering the natural types and control flow. **ABI holds:** 305 byte-exact placements in 23 forms (35,904 placement bytes) stay held, with representatives under `nonmatching/levels/` or its `alternatives/` directory.

#### USA bounded bodies of 201–600 bytes (9 November 2026)

Never-attempted forms of 201–300 and 401–600 bytes are being worked in parallel; 113 forms are accepted so far, and their nonmatching attempts stay outside the repository for a measured retry. **ABI holds:** 395 byte-exact placements in 49 forms (98,656 placement bytes) disagree with accepted callers or callees — larger bodies call more accepted helpers, so a higher share is held. Their representatives are under `nonmatching/levels/`. Reopen them like the other ABI holds above.

A further 60 of those forms are accepted. **Not yet accepted:** `FRONTEND:0x0233F8` is exact only with the `ee-frozen` assembler route and reconstructs the soft-float packing routine of GNU libgcc's `fp-bit`; it needs a provenance and licence review against the public GNU source, like the boot `__pack_d`, before acceptance; its attempt stays private until then. **ABI holds:** 472 byte-exact placements in 40 forms (146,416 placement bytes) stay held, with representatives under `nonmatching/levels/`.

A further 56 of those forms are accepted. **ABI holds:** 332 byte-exact placements in 44 forms (97,988 placement bytes) stay held, with representatives under `nonmatching/levels/`.

A further 191 forms of up to 800 bytes are accepted, including retries of earlier attempts; the six retained files of those forms left `nonmatching/levels/` and the entries above that cited them now link the accepted sources. **Refused exact C:** [LEVEL_01:0x1413E8](../../src/levels/01_pokitaru/LEVEL_01_1413E8.c) (accepted 10 November 2026) links 164/164 bytes only because the release step of an inline helper is wrapped in `do { ... } while (0)`, whose loop note aligns the else label and emits the retail nop before each call; the same helper without the wrapper links 152 bytes (31 differing words, first at +0x18). Retry with a natural form, for example evidence of a statement macro in the original. **ABI holds:** 631 byte-exact placements in 107 forms (174,560 placement bytes) stay held, with representatives under `nonmatching/levels/`.

Prototype reconciliation of the held forms has started: 421 held placements in 70 forms are accepted after their sources were retyped to agree with the accepted definitions and callers, and 121 retained representatives and attempts of now-accepted placements left `nonmatching/levels/` (eleven of them from its `alternatives/` directory). Two further retyped forms were refused because they replaced a prototype with an empty parameter list while still passing arguments to a callee that the accepted definition gives none; they stay held. For many other held forms the accepted callee's own prototype looks wrong, for example a `void` definition whose callers branch on its return register; those need a change to the accepted definition and to all of its callers. A further 96 forms of up to 1,000 bytes are accepted. **ABI holds:** 733 byte-exact placements in 83 forms (228,468 placement bytes) stay held, with representatives under `nonmatching/levels/` or its `alternatives/` directory.

Prototype reconciliation accepts 993 more held placements in 159 forms; 220 retained representatives and attempts of now-accepted placements left `nonmatching/levels/` (31 of them from its `alternatives/` directory) and the eleven entries above that cited such files now link the accepted sources. Retyped sources were refused when they replaced a prototype with an empty parameter list while still passing arguments, gave a function a non-void type without returning a value, or needed a constant cast to a pointer (`LEVEL_16:0x022010` compares its parameter with `(void *)12`, so its accepted callers may declare the wrong type). A further 58 forms of up to 1,228 bytes are accepted; another exact source that relies on a `do { ... } while (0)` wrapper around a single call was refused and is not published. **ABI holds:** 775 byte-exact placements in 74 forms (246,120 placement bytes) stay held, with representatives under `nonmatching/levels/` or its `alternatives/` directory.

Prototype reconciliation accepts 191 more held placements in 14 forms, and 42 further forms of up to 1,184 bytes are accepted; fourteen retained representatives of now-accepted placements left `nonmatching/levels/`. **ABI holds:** 325 byte-exact placements in 31 forms (167,256 placement bytes) stay held, with representatives under `nonmatching/levels/` or its `alternatives/` directory.

Prototype reconciliation accepts 47 more held placements in seven forms, and 40 further forms of up to 1,688 bytes are accepted; seven retained representatives of now-accepted placements left `nonmatching/levels/`. `FRONTEND:0x0235C8` links exactly but appears to reproduce a soft-float routine of GNU libgcc's `fp-bit`, so it waits for the same provenance review as `FRONTEND:0x0233F8`; its attempt is not published. **ABI holds:** 376 byte-exact placements in 40 forms (147,616 placement bytes) stay held, with representatives under `nonmatching/levels/`.

Prototype reconciliation accepts 62 more held placements in seven forms, and seven further forms are accepted; eight retained representatives of now-accepted placements left `nonmatching/levels/`. **ABI holds:** 118 byte-exact placements in ten forms (46,864 placement bytes) stay held, with representatives under `nonmatching/levels/`.

Following the RAC1 and RAC2 decompilations, the prototype review now treats 32-bit integers and pointers as one register class and lets the integer and floating-point banks be declared independently; a declaration still has to keep each bank's argument order, count and widths and the return contract. Under that rule 585 held placements in 62 forms are accepted, and the remaining holds above are the ones whose accepted and held declarations differ in a return contract, an argument count, a width or a register bank. The same projects allow a nonempty `do { ... } while (0)` group of real operations, so the two refusals for it above are reversed and both bodies are accepted. Two forms that are exact only with the per-source `-fno-gcse` option are accepted, and two earlier holds no longer conflict; 174 retained representatives and attempts of now-accepted placements left `nonmatching/levels/` (32 of them from its `alternatives/` directory). **ABI holds:** 55 byte-exact placements in four forms (20,520 placement bytes) stay held, with representatives under `nonmatching/levels/`.

The prototypes of 105 accepted functions that their retail callers contradict were corrected in 1,215 accepted sources, each still exact at all of its placements, which releases 1,325 held placements in 140 forms; 160 retained representatives of now-accepted placements left `nonmatching/levels/` (15 of them from its `alternatives/` directory) and the two entries above that cited them now link the accepted sources.

A second round of prototype corrections releases 1,059 held placements in 161 forms: 120 more accepted functions were retyped in 1,030 accepted sources, and the byte-exact held callers of 55 accepted functions now declare them as defined. The prototype review previously read an unnamed `long long` parameter as a 32-bit argument and could not resolve a multi-line `typedef struct` return; both are fixed, and the disagreements this had hidden on definitions accepted since 6 November 2026 are corrected. 201 retained representatives of now-accepted placements left `nonmatching/levels/` (24 of them from its `alternatives/` directory).

**Prototype disagreements that stay held (11 November 2026).** Three measured cases keep byte-exact held placements out. The handle getter family of [LEVEL_01:0x1337C8](../../src/levels/01_pokitaru/LEVEL_01_1337C8.c) has twenty held level callers that set `$a0` before the call, but its reviewed family also contains [FRONTEND:0x021168](../../src/levels/frontend/FRONTEND_021168.c), whose caller at `FRONTEND:0x020D40` calls it right after another call without setting `$a0`; one shared source cannot both take and omit the argument, so the getter stays parameterless and the twenty callers stay held. The accepted `int` result of [LEVEL_01:0x0CF4A0](../../src/levels/shared/LEVEL_01_0CF4A0.c) is right (the accepted callers branch on it), but declaring it `int` in the twenty held callers that ignore it moves a temporary loaded after the call from `$v0` to `$v1` (two words), also with a `(void)` cast and under `gnu-ee-trial`. Four held slot callers of [LEVEL_16:0x112E38](../../src/levels/16_multiplayer_01/LEVEL_16_112E38.c) agree with its parameterless definition only under `gnu-ee-trial`, which has no independent cause for those sources yet. Reopen the first with evidence that the FRONTEND member is a different source function, the second with a caller shape that keeps the result register free, and the third with a measured route for the callers.

A third round of prototype corrections releases 113 held placements: 97 more accepted functions were retyped in 255 accepted sources and the byte-exact held callers of 78 more accepted functions now declare them as defined. A second correction of the [LEVEL_01:0x1337C8](../../src/levels/01_pokitaru/LEVEL_01_1337C8.c) getter family to an unused argument was withdrawn for the reason recorded above (its FRONTEND member is called without one), so its twenty held callers stay held. 34 retained representatives of now-accepted placements left `nonmatching/levels/` (three of them from its `alternatives/` directory). About 600 held placements remain, in a long tail of about 420 distinct caller/callee disagreements; the largest is a twenty-level getter family whose held callers declare `void` while its accepted definition returns `int`.

A fourth round of prototype corrections releases 79 held placements: 38 more accepted functions were retyped in 419 accepted sources. A third correction of the [LEVEL_01:0x1337C8](../../src/levels/01_pokitaru/LEVEL_01_1337C8.c) getter family to an unused argument was withdrawn for the reason recorded above. The prototype review now reads `long` and `unsigned long` as 64-bit, as they are under this compiler (`sizeof (long)` is 8 under both profiles), which raises the count of caller/callee disagreements on `master` from 1,691 to 1,753. [LEVEL_01:0x0CAA30](../../src/levels/01_pokitaru/LEVEL_01_0CAA30.c) (accepted 11 November 2026) (2,096 bytes) links exactly at fifteen placements but stays held: it passes three floats to the accepted wrapper at `LEVEL_01:0x0B7B58`, whose definition forwards only three pointers to `LEVEL_01:0x0B7978`. [LEVEL_01:0x063628](../../src/levels/01_pokitaru/LEVEL_01_063628.c) (accepted 26 November 2026) (676 bytes) reproduces all of its function bytes only with the qualified `ps2eeas` route, but that assembler aligns its text section to 8 bytes and pads it to 680, so the gate's section check rejects it; under the base assembler one word differs. The return-0 stub source [FRONTEND:0x0025B0](../../src/levels/shared/FRONTEND_0025B0.c) is accepted at 407 placements that are different retail functions, and their held callers declare them in eight incompatible ways (197 held placements, 54,292 bytes); one shared prototype cannot serve them all, so those placements need typed stub sources per caller class. 36 retained representatives of now-accepted placements left `nonmatching/levels/` (four of them from its `alternatives/` directory). About 560 held placements remain.

A fifth round releases 22 held placements: the byte-exact held callers of 61 more accepted functions now declare them as they are defined. The held caller at `LEVEL_16:0x11D978` is exact with its corrected declaration only under another compiler profile than the one it is held with, and is checked again later. Fourteen newly exact forms of 420–700 bytes (245 placements, 121,616 bytes) are held because their prototypes disagree with accepted code: their callers declare `void` for local callees whose accepted definitions return `int`, pass arguments that the accepted definitions do not take, or are declared otherwise by the accepted callers of their own function. Among them, `LEVEL_01:0x0B7978` takes three floats before its four integer arguments, while the accepted wrapper [LEVEL_01:0x0B7B58](../../src/levels/01_pokitaru/LEVEL_01_0B7B58.c) and its copies in the other levels declare only the four integers and forward no floats; it waits, with [LEVEL_01:0x0CAA30](../../src/levels/01_pokitaru/LEVEL_01_0CAA30.c) (accepted 11 November 2026), for those wrappers to forward the floats that their callers pass. Three retained representatives of now-accepted placements left `nonmatching/levels/`. About 800 held placements remain.

A sixth round releases 130 held placements. `LEVEL_01:0x0B7978` and [LEVEL_01:0x0CAA30](../../src/levels/01_pokitaru/LEVEL_01_0CAA30.c) are accepted now that the wrapper at `LEVEL_01:0x0B7B58` and its copies forward the three floats; the slab clip at `LEVEL_01:0x00BAB0` is accepted now that its callers pass the upper bound they hold in their second float argument; `LEVEL_01:0x0895C8` takes the unused third argument that its callers pass, and three forms only needed their callers to declare `int` callees as `int`. Four newly exact forms (53 placements) stay held: two pass an argument to accepted functions that are defined without parameters (`LEVEL_01:0x0D5C98` and `LEVEL_16:0x0793B8`), one passes two to the return-0 stub, and one declares the accepted `LEVEL_01:0x10F660` with 32-bit arguments and a pointer result where its definition takes three 64-bit arguments and returns nothing. One retained representative of a now-accepted placement left `nonmatching/levels/`. About 720 held placements remain.

A seventh round releases 61 held placements. Three accepted function families that their callers pass arguments to now take those arguments, unused (`LEVEL_01:0x03BEC0`, `LEVEL_01:0x0D5C98` and `LEVEL_16:0x0793B8`, with their copies in the other levels), and the accepted callers of `FRONTEND:0x015308` and of `LEVEL_16:0x09E4A8`, with their copies, now declare the `int` that these functions return. Three newly exact forms (nine placements) stay held: two use the result of accepted callees that are defined as `void` (`LEVEL_16:0x115350` and `LEVEL_01:0x026D38`, with their copies), and the accepted caller of `LEVEL_08:0x001580` declares a pointer result where the definition returns a float. About 620 held placements remain.

An eighth round releases 135 held placements. The 241 placements of the shared stub sources at `FRONTEND:0x001E08` (empty, `void`) and `FRONTEND:0x0025B0` (returns 0) whose callers pass arguments now use seven typed stub sources, one per argument list (one to three integer arguments, or one integer and one float), so the held callers that pass those arguments agree with the definitions. At five more return-0 placements the held callers declare `void`, and at five others, in `LEVEL_16` to `LEVEL_20`, one caller declares a 64-bit result; those stay on the shared source. Four newly exact forms (11 placements) stay held for their prototypes. Fourteen retained representatives of now-accepted placements left `nonmatching/levels/` (one of them from its `alternatives/` directory). About 490 held placements remain.

Copies of accepted shapes at pointer-only and nonzero-tail candidate bodies: 1,163 stay held because their callers or callees disagree with an accepted prototype. Eleven of them were found only by the accepted-tree review, because accepted callers call them by name with two arguments while the copied definition takes none, and one copy at `FRONTEND:0x0249D8` is left out because it would carry a `volatile` from the body it copies. About 1,650 held placements remain.

Pointer-only and nonzero-tail bodies written as new C (11 November 2026): 680 placements in 59 forms stay held because their callers or callees disagree with an accepted prototype; 21 of the forward disagreements involve callees named after their boot twins, which the review saw only once it read definitions of any name. About 2,320 held placements remain.

### Bounded USA level source updates (13 November 2026)

The reviewed C now supplies 123 additional placements of at most 200 bytes,
17,640 bytes by placement. This adds 117 source files, including one explicitly
typed empty callback shared by four previously accepted 8-byte placements;
those four bindings are not new coverage. Sixty-eight accepted sources also
have coherent declarations and layouts with their previous complete object
hashes preserved. The qualifying native Linux build checks 68,624 body
placements from 52,712 sources, 15,543 named import sites and all 21 complete
module files, with no mismatch. The change adds USA credit only.

The 172-byte angle normalizer uses a measured per-source
`-fno-expensive-optimizations` flag: the default common-subexpression lifetime
kept a floating constant across `fmodf`, changing the frame and reload order.
The source retains the real signed-angle and floating-point behavior; no
compiler binary or global optimization setting changes.

One hundred useful unaccepted representatives remain in `nonmatching/levels/`
with their measured size, first differing word and reopening condition. Eight
are byte-exact in isolation but remain uncredited because their contracts or
input domains are not closed. Unmeasured address variants are not promoted or
reported as individually tested. Further constraints established in this scope:

- Wrappers that pass byte IDs other than 255 to an accepted unmasked shift
  helper still need a producer/domain proof of IDs below 32. A byte argument
  alone does not establish that range, even when the wrapper itself is exact.
- The 88-byte table getter's nested five-cell view admits a sixth-cell access.
  Its retained flat view remains nonmatching until the actual backing extent
  and caller index domain are established.
- The `LEVEL_01:0x096B20` return family has 430 accepted caller sources:
  198 declare `void`, 231 `int`, and one declares a pointer and propagates it
  through another pointer-returning wrapper. The reviewed result is a signed
  index or creator index/failure value. Changing only the ignored-return
  declarations leaves that pointer chain open; fourteen exact placements
  therefore remain unaccepted.
- `LEVEL_08:0x1AE3A8` is a composite 180-byte inventory interval with separate
  complete bodies of 152 and 28 bytes, the latter independently referenced.
  Treating the whole interval as one function would be incorrect.

The native build used Wine 10.0 for the pinned SN assembler and a private
`wibo` runtime for the same pinned SN linker. Three real multi-object batches
and a local-library-call control produced completely identical ELF files
under both linker runtimes before the full-module check. Known whole-object
alternatives address only assembler debug metadata, as documented in blocker 15.
The provisional masked-shape denominator and runtime-behavior limitations remain.

#### USA bodies of at most 200 bytes (14 November 2026)

Every open level body of at most 200 bytes (1,154 relocation-masked forms, every
candidate kind) and every open boot interval of at most 200 bytes outside the
sound, wad, camera and mailbox prefixes (265) was attempted once more. **Levels:**
713 forms were exact; 3,951 placements are accepted. 1,165 placements in 89 forms
stay held because a placement declares a callee unlike its accepted definition
(mostly a different argument list) or is defined unlike the declaration of an
accepted caller (mostly an `int` result that the caller declares `void`); one
representative of 71 of these forms is retained under `nonmatching/levels/` with
the disagreement in its header, for a prototype reconciliation that edits the
accepted side. 189 near misses within 30 differing words are retained there too.
**Boot:** 124 bodies were exact; 118 are accepted. Six were held at that point.
`radfsqrt` is now accepted. Its two known Bink audio callers pass a
single-precision transform size, and its complete 20-byte body is
followed by a separate four-byte zero alignment word. In a controlled
GNU EE trial divpad comparison, the default lowering generated hardware
square root with a `sqrtf` fallback. The per-source `-ffast-math` option
removed the fallback and kept the retail hardware-only lowering. The
complete USA boot rebuild is byte-identical with this source linked.

At the time, the aligned-owner and return checks also held the frame
deregistration routine, the wide timer query and three terminal transfers.
The gate now supports direct, named terminal transfers. The executable loader
and SIF reboot notification are accepted under that rule. Frame
deregistration is also accepted, ending exactly at the four-byte-aligned
end of retail `.text`.
The second body from the wider timer label now has its own witness at
`0x01E863A8`. The RTC conversion wrapper remains a retained comparison. The 34 nonmatching bodies of `0x01EC8400`-`0x01ED0EE0`
are kernel system-call stubs that no C reproduces. 51 boot near misses within 30
differing words are retained under `nonmatching/boot/`.

#### USA bodies of 201 to 400 bytes (21 November 2026)

Every open level body of 201 to 400 bytes (875 relocation-masked forms, every
candidate kind; forms held for prototypes were left out) was attempted, in two
passes. 333 forms were exact; 1,633 placements are accepted. 588 placements in 73
forms stay held because a placement declares a callee unlike its accepted
definition or is defined unlike an accepted caller's declaration; one
representative of each is retained under `nonmatching/levels/` with the
disagreement in its header. 235 near misses within 30 differing words are
retained there too. Several entries are tail fragments without a prologue (they
read registers set by the preceding interval) and cannot be compiled alone; they
need a boundary review before any retry. The object hashes of the 20 sources added
with `ps2eeas` were first recorded from a full environment and were refreshed on
22 November 2026 (PR #289; see the `Ps2EeAs` note).

#### USA bodies of 801 to 1,500 bytes and near-miss retries (22 November 2026)

Every open level body of 801 to 1,500 bytes (658 relocation-masked forms, every
candidate kind) was attempted, and 30 forms were exact, about one in twenty. Even
after aligning insertions and deletions, only ten misses are within ten words: most
large bodies differ in block structure, not in registers or schedule, and need the
data flow read before any lever applies. Near misses of up to 800 bytes within ten
aligned words were retried with the earlier attempt as the starting point: 67 of
244 became exact, and 53 are accepted here; the others differ under the route
recorded with them. Several retries needed a callee whose accepted definition was
`void` to return the value its tail call leaves in `$v0`; every accepted caller of
such a callee now declares that return type. 116 placements in 11 forms stay held
for prototype disagreements.

A further pass took 302 near misses: 177 retries that had stayed nonmatching, 24
misses of 801 to 1,500 bytes within 30 aligned words or with the retail instruction
sequence, and 101 misses of 401 to 800 bytes at 11 to 30 aligned words. 77 became
exact (45 of the earlier retries, 26 of the 401-800 byte misses and 6 of the large
bodies), and 74 of them are accepted with 364 address variants. One entry is exact
only with a per-file `-fno-force-mem`, which is not a recorded option; it is left out.

#### USA bodies of 401 to 800 bytes (22 November 2026)

Every open level body of 401 to 800 bytes (1,027 relocation-masked forms, every
candidate kind; forms held for prototypes were left out) was attempted, and 112
forms were exact. In the same batch, 27 byte-exact forms held earlier for a callee
prototype disagreement were settled from the callee's retail body: where the callee
ends in a tail call and leaves that call's `$v0` at its `jr $ra`, its definition
returns the value; where it never reads an argument the caller loads, the caller
takes the accepted prototype in another natural form. Seventeen of them are
accepted; the declaration edits of the other ten were not applied in this batch and
those forms stay held. Four near misses are exact under another qualified route.
150 placements in 34 forms stay held; one representative of each, and 101 near
misses within 30 differing words, are retained under `nonmatching/levels/`.

Positional word counts overstate many misses: one extra instruction shifts every
later word. Aligning insertions and deletions puts 83 of the 915 misses within ten
words (46 positionally), and 33 more have the retail instruction sequence with other
registers or constants. A grid of 36 compiler routes (four `cc1` profiles, three
assemblers, `-fno-gcse` and `-mno-check-zero-division`) made none of the 83 exact;
they need source changes.

#### Sister-decompilation twins (22 November 2026)

A scan of every unmatched USA function against the matched C of OpenRAC/rac1,
rac2, rac3, rac4 and Secret Agent Clank, and against this project's own matched C,
found 63 exact relocation-masked twins in sister projects (16.5 KB) and 51 inside
Size Matters; near twins at 95% of masked words are absent, so the games' own code
differs and the twins are almost all runtime and Sony library code. After leaving
out other contributors' reserved boot entries: **27 boot functions** (8,580
bytes) and **19 level placements** are accepted from these ports. Not accepted:
`sceSifInitCmd` is exact but ends in a tail jump; `__throw` and `__rethrow` in the
boot need `-fexceptions`, which adds a `.data` frame table the boot gate does not
take; `VEC_InverseMat4` is exact only under `gnu-ee-trial-divpad`, which is not a
boot route; `sceCdRead` (23 words) and `atexit` (20 words) differ; `sceGsResetPath`,
`sceGsSyncPath` and `sceSifCallRpc` rely on inline assembly in their sister source.
The retained ones are under `nonmatching/`.

#### Shared GNU saved-register lookup (29 November 2026)

The source-sharing change in [PR #323](https://github.com/OpenRAC/rac5-sm-decomp/pull/323)
moves [`FRONTEND_0248D0.c`](../../src/levels/shared/FRONTEND_0248D0.c) into
`shared/` without changing its GNU `get_reg_addr` C, GPL-2.0-or-later notice and
libgcc linking exception, or existing source/object pins. The complete 136-byte
bodies at `FRONTEND:0x0248D0` and `LEVEL_01:0x1EBB48` agree with the inventory,
hash-pinned full-module Ghidra ranges and relocated unwind records. Both use
`sdk991111`, `as=gnu-ee-trial` and `-fexceptions`; the named call at `+0x74`
remains the `abort` import in each placement.

The strict pinned-tool gate reproduces all 21 complete USA modules across
82,777 body placements from 65,503 sources, with zero differences in 20,240
named import identity checks (`qualifying_tools=true`). The additional 136
physical placement bytes do not create a new deduplicated shape. Other
placements require their own source identity, boundary, import and complete-module
verification before they can be added.

#### GNU exception helper bodies in the USA boot

[PR #326](https://github.com/OpenRAC/rac5-sm-decomp/pull/326) retains four
reconstructions from the accepted USA level definitions, with their public
GNU provenance and original GPL notice and libgcc linking exception. The
boot call bindings differ; their declarations remain provisional pending
semantic review before a shared interface or promotion.

The historical local 987-object integration on `a4d7103c8` reproduced the
856,120-byte ELF with rebuilt tools (`qualifying_tools=false`). It retained
the boot data and excluded the ancillary 56-byte `.data` from `get_reg_addr`
after checking that its text did not reference it. The two four-byte words
after `copy_reg` and `next_stack_level` were reviewed separately as alignment.
That historical next-frame source forced a 64-bit read through a `volatile`
callee return, the same approach already withdrawn for `FRONTEND:0x0249D8`.
Its exact score is not evidence for the corrected ordinary C.

On 30 November 2026, independent SN links with pinned `sdk991111 -O2 -G0`
and the pinned GNU assembler reproduce `get_reg_addr` at `0x01E97760`
(136 bytes, also `-fexceptions`), `copy_reg` at `0x01E977E8` (124) and
`throw_helper` at `0x01E97900` (816). Removing the unsupported qualifier from
`next_stack_level` at `0x01E97868` leaves useful ordinary C: 132/140 bytes,
89 equal positions, first difference +0x28. Recover the natural saved-register
word type/read width and validate it against public GNU source and boot
callers before retrying; do not restore a qualifier just to force that load.
All four files stay in `nonmatching/`. This PR activates no replacement,
changes no compiler route, and grants no C credit or complete-gate claim.

On 9 December 2026, a local SDK 991111 GNU EE replay with `-O2 -G0` and
GNU as emitted the 140-byte `next_stack_level` body exactly. The source
keeps the saved register in an ordinary `long long` local before the
conversion to `int`. The resulting code retains the 64-bit load from the
saved-register slot. The SN link verified all four function symbols in a
complete 856,120-byte USA BOOT replay. The three controls were
`SND_StopATRACInstance`, the callback at `0x01E92D78` and `copy_reg`.
The code remains provisional pending pinned qualification.

### GNU saved-register lookup in all USA modules (30 November 2026)

[PR #325](https://github.com/OpenRAC/rac5-sm-decomp/pull/325) adds the 19 remaining
136-byte placements of the already shared GNU `get_reg_addr` source. All 21
placements agree with the independent call-and-pointer inventory, hash-pinned
full-module Ghidra ranges and relocated unwind extents. Each preserves the
named `abort` import at `+0x74`. The source, GPL-2.0-or-later notice and libgcc
linking exception, `sdk991111` profile, GNU assembler route, `-fexceptions` flag
and source/object pins are unchanged from PR #323.

A fresh strict pinned-tool `tools/level_c_gate.py` run recompiles all 65,503
sources and reproduces all 21 complete USA modules across 82,796 placements,
with zero differences in 20,259 named import identity checks
(`qualifying_tools=true`). Public generators update the accepted shapes and
scoped progress. These placements add 2,584 physical bytes to the accepted
level-body total of 10,416,856 bytes; they add no deduplicated shape. This is
placement qualification of an existing source, not a broader compiler or
runtime-behavior qualification. PAL data and the 864 accepted boot placements
(119,008 bytes) are unchanged; their existing published evidence is retained.

### Retained USA boot attempts and reviews (15–17 November 2026)

These reports stood under blocker 17 until 26 November 2026; their order and wording are
unchanged, so "above" and "below" refer to paragraphs of this section.

**Boot draw dispatch and vector-angle timing, 17 November 2026.**
The retained [DRAW_Render](../../src/boot/DRAW_Render__F10DRAW_LayerT0Ui.c) (accepted 21 December 2026)
reproduces all 316 linked body bytes under rebuilt default GNU, `-O2 -G0`,
GNU assembly and independent SN links. Trial emits 320 bytes, 270 equal
positions in the compared 316-byte prefix, first difference +0x2C. The
following zero word and separate 56-byte initializer are excluded. Separate
original-layer and traversal-cursor lifetimes preserve the helper/callback
order. The partial context view exposes unsigned halfword prefix counts,
20-byte mesh records and callback heads; opaque fields remain opaque.
Observed callers cover layers 0..31 in three ranges, with context zero.
Callback payload is an opaque 32-bit ABI carrier; its historical type,
ignored callback result, helper ignored-argument contracts, live node/storage
and indirect-call domains remain review holds. Local raw equality is not
qualification or accepted C credit.

The retained [VEC_AngleBetweenVectors](../../src/boot/VEC_AngleBetweenVectors__FPC4VEC3T0b.c) (accepted 23 December 2026)
emits 312 FUNC/text bytes under default GNU and ordinary trial: 174/312 equal
positions, first difference +0x34 against its 316-byte retail body. Apart from
three affected branch displacements, the missing word is a square-root
dependency delay. The known division-padding compiler emits 320 bytes,
216/316 equal positions, first +0x34; it changes both division and square-root
spacing. The known SN assembler does not resolve this difference. No dummy C
or edited compiler output is used. Reopen with independently justified
square-root/division scheduling and regression controls, rather than another
arithmetic spelling. The following zero word and 72 orphan bytes are excluded.
The encoded C++ boolean is represented only by a 32-bit ABI carrier in its
valid 0/1 domain; the sole observed caller supplies zero. The original C++
route and indirect callers remain unproved. Zero-length behavior, inclusive
clamps, the normalization bypass and original float operations are retained;
no unit-vector, host IEEE or repaired-domain assumption is added.

**Boot raw-block parsing and shared quaternion source, 17 November 2026.**
The [TJZIP raw-block parser](../../src/boot/TJZIP_ParseRawDataBlock__FPPUcT0PUi.c)
(accepted on 26 November 2026 from a port of OpenRAC/rac-sac-decomp's matched C, which
supersedes the retained attempt described here) reproduces all 444 linked body bytes under rebuilt default GNU and
`gnu-ee-trial`, with `-O2 -G0`, GNU assembly and independent SN links. Both
actual object and linked FUNC/text extents are 444 bytes; the following zero
alignment word is excluded. The source adapts the repository's accepted level
parser, using the boot callback's proven byte-pointer argument and return
type rather than copying an integer-return declaration. The Decompress
symbol's callback type and all three indirect argument/result flows agree.
Only the named callback, threshold and signature-table globals are required.

Independent instruction/state checks cover 353 cases, including all nonzero
short markers, extended lengths through 65,535, null/mutating callbacks,
header-source redirection, overlapping byte buffers and shared cursor cells.
Original reloads and sequential byte/CRC/cursor effects remain; no bulk-copy,
capacity guard or callback-purity assumption is added. Valid live storage,
capacities, callback contracts and the same-array threshold-minus-32 pointer
domain remain obligations. Local raw equality does not qualify tools or
promote the retained source.

The existing [shared Quat_Slerp source](../../src/levels/shared/Quat_Slerp__FP4QUATPC4QUATT1f.c)
was reused unchanged for the 416-byte boot placement. Its existing
`gnu-ee-trial-divpad` level route reproduces all 416 linked boot bytes, with
the complete object equal to the already accepted level object pin. Default
GNU emits 400 bytes, 259/400 equal positions, first difference +0x8; ordinary
trial emits 408 bytes, 279/408 equal positions, first +0xCC. The exact route
retains one named `acosf` and three `sinf` calls and the observed `f12` input.
There is one authored definition: no boot source duplicate, flag override or
accepted-source change is introduced. The compiler route remains level-only;
this standalone boot measurement is not a complete boot gate or qualification.
Keep explicit placement acceptance separate from the source's directory.
Input snapshots, partial-overlap ordering, unclamped dot products and original
floating-point comparisons are preserved; host IEEE edge cases are not a
substitute for EE runtime evidence.

**Further USA boot attempts, 17 November 2026.** Four retained sources use
`-O2 -G0`, rebuilt GNU tools, GNU assembly and independent SN links. These are
local measurements, not qualification or accepted C credit.

| Source | Default GNU result | Remaining condition |
| --- | --- | --- |
| [Ascii2Sjis](https://github.com/OpenRAC/rac5-sm-decomp/blob/1f14de16065f0ccd9b43be4033e0a86a303c0ba8/nonmatching/boot/Ascii2Sjis__FUc.c) | 232/232 body bytes exact; trial agrees | Review the table access views and original caller domain before promotion. |
| [PAR_PostInit](../../src/boot/PAR_PostInit__Fv.c) | 248/248 body bytes exact | Storage/capacity, allocation failure and indirect-caller invariants remain. |
| [SIG_CalcCaseInsensitiveSignature](../../src/boot/SIG_CalcCaseInsensitiveSignature__FPCc.c) (accepted 23 December 2026) | 216 bytes, 121/216 equal positions, first difference +0x6 | Recover cached-control, raw-byte and cursor lifetimes and generated read scheduling. |
| [DRAW_BeginUpdate](../../src/boot/DRAW_BeginUpdate__Fv.c) (accepted 21 December 2026) | 412 bytes, 247/412 equal positions against 420 retail bytes, first difference +0x62 | Reconcile the material-cache word type with its accepted zero writer. |

For ASCII conversion, an effective punctuation-table index base and a used
16-bit result joining the two lookup paths reproduce the body without register
constraints. Only accessed halfword fields and an opaque remainder are exposed;
no conversion-table initializers are imported. Independent checks cover all
256 input bytes and their table-load traces, with additional synthetic tables.

PAR initialization preserves the unconditional setup call, signed count guard,
count reload after allocation, saved count across the pool calls, later byte and
storage reloads, descriptor-page assignment and final lock store. Its second
pool-count multiplication explicitly uses the observed low-32-bit wrap before
target-int conversion. The existing allocator interface is reused and the two
pool views remain opaque. Five thousand private mutable-helper scenarios
corroborate these effects. Trial emits 252 bytes, 200/248 equal positions,
first difference +0x2C; use default GNU for this local candidate.

The signature function retains its separator lookahead quirk: a local cursor
scans ahead, while the main cursor still advances by one byte. Repeated
separators are not collapsed. Generated read scheduling remains different;
result agreement on valid terminated strings is not an exact-body proof.
Its observed 216-byte body excludes the following 16-byte tail containing
nonzero words. Trial emits 224 bytes, 81/216 equal positions, first +0x6.
Closed cursor/classification and iterator forms did not improve the retained C.

DRAW uses the integer space-count views already established by accepted boot
callers and keeps the accepted `DRAW_EndUpdate` int cache declaration. An
unsigned-cache diagnostic reproduces all 420 bytes, but conflicts with that
declaration and is not the retained boot candidate. A private declaration-only
EndUpdate control preserves its complete pinned object; reviewed cache-word
producers use an unsigned material argument and observed reads use equality.
This supports a separate type-reconciliation review, not a silent change to a
frozen interface. Trial leaves the correctly typed attempt at 416 bytes,
249/416 equal positions, first +0x62. The following zero alignment word is
excluded from the 420-byte observed body. Buffer/toggle/capacity and indirect
entry obligations remain; do not add a dead use or register hint to gain bytes.

**Boot memory-card helpers, 15 November 2026.** Four retained USA boot sources replace the
14 November trials of the same names, measured after an independent SN link at their retail
addresses under the rebuilt default GNU route, `gnu-ee-trial` and `sdk991111`, all with
`-O2 -G0` and the same GNU assembler; the three routes agree on every linked text. Trials that
kept one local copy, one pointer or a bitfield came out short: the setters lost a byte mask
that retail keeps, the header updater lost two pointer copies.

The cause is the source shape, not the compiler. Retail matches code that names the stored
object again in each statement. For the
[Dan-skin setter](../../src/boot/MEMCARD_SetDanSkinUnlocked__FUi.c) and
[widescreen setter](../../src/boot/MEMCARD_SetWideScreenToMemcard__FUi.c),
`flags &= ~BIT;` followed by `flags |= (enabled ? BIT : 0);` on the stored byte itself gives
all 36 bytes: the second statement reuses the value the first one stored, the masked value
therefore has two uses, and the byte extension between the two masks cannot be merged away.
For the [header updater](../../src/boot/MEMCARD_SetHeaderDetail__FUiUiUiUiUi.c), four
assignments that each index the header array again give all 52 bytes: the repeated address
computations become register copies that stay separate. These three were exact local witnesses;
all three were accepted on 26 November 2026. When a small accessor keeps a redundant mask, extension or register
copy, try the repeated-object form before suspecting the compiler.

The [hardcore setter](../../src/boot/MEMCARD_SetHardcoreModeBit__FUib.c) has the same
two statements and is 48 compiled bytes, 30 equal positions, first difference at byte 16. Its
mangled name carries a C++ `bool` parameter. Retail keeps a conditional move on the raw
argument; a C `int` argument turns `enabled ? 1 : 0` into a comparison result that is ORed in.
With a real `bool` parameter, the C++ front ends of three locally available SN packages
(2.9-ee-991111, 2.95.2 and ProDG 2.95.3) each produce all 48 retail bytes from those two
statements. The boot gate has no C++ route; this is the first boot body measured to need one,
and `_GLOBAL_$I$SYSTEMS_memcard_ps2.cppBRcaaa` shows the unit was C++. Superseded on 26 November
2026: the pinned C chain gives all 48 bytes when the bit is cleared in memory first and the flag
byte is read back into an `unsigned char` local (`flags &= ~1; f = flags; v = f | 1; if (!enabled)
v = f; flags = v;`), so the conditional move is on the reloaded byte; the body is accepted.

**Boot mailbox, WAD lookup and sound helpers, 16 November 2026.** Six retained USA boot sources
are exact after an independent SN link at their retail addresses under the rebuilt default GNU
route and `gnu-ee-trial` (`-O2 -G0`, default GNU assembler); a seventh stays a measured trial.
They are local witnesses, not accepted matches. Each one was a near miss or a discarded trial
until its source shape changed:

- [`MBOX_Send`](../../src/boot/MBOX_Send__FiP12HigMsgPacket.c) (accepted on 26 November 2026),
  [`MBOX_Poll`](https://github.com/OpenRAC/rac5-sm-decomp/blob/1f14de16065f0ccd9b43be4033e0a86a303c0ba8/nonmatching/boot/MBOX_Poll__FiPP12HigMsgPacket.c): a range test and a
  one-bit signed flag test written as two early returns lose the negation of the flag and move
  the failure return. Written as one condition, `if (index >= 16 || table[index].flag == 0)
  return error;`, the negation stays and the failure return sits in the middle of the body.
- [`MBOX_Create`](https://github.com/OpenRAC/rac5-sm-decomp/blob/463fa515f6734c76ac3d17eb6e45a1909d4e3856/nonmatching/boot/MBOX_Create__FPCcUiPv.c): a signed index, a scan loop
  with an empty body and a comparison with the bound after it. The result is a signed `int`:
  a pointer or unsigned result loads the failure constant before the return instead of in its
  delay slot. The accepted caller declares a pointer result and compiles identically either way.
- [`GLOBALWAD_FindAssetsInWadBySignature`](../../src/boot/GLOBALWAD_FindAssetsInWadBySignature__FP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID.c): when retail copies an
  argument into a scratch register and loads small constants into that register only after each
  call, the source has a second variable that starts as the argument and is assigned again
  after every call, so it never lives across one.
- [`SND_FindVag`](https://github.com/OpenRAC/rac5-sm-decomp/blob/1f14de16065f0ccd9b43be4033e0a86a303c0ba8/nonmatching/boot/SND_FindVag__FPCc.c): a second copy of a failure
  constant at the end of the body, jumped over by the normal return, is a guard that wraps the
  whole body (`if (table != 0) { ...; return found; } return -1;`), not an early return.
- [`SND_Fixup`](../../src/boot/SND_Fixup__FUiPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADER.c): the result is cleared before the call that
  precedes its real assignment, and two adjacent stores are written in the opposite order.
- [`SND_PauseAtrac`](../../src/boot/SND_PauseAtrac__Fbi.c) (accepted 21 December 2026) is still 160 compiled bytes
  against 168: retail keeps its refusal path in line and one store out of a delay slot. Fifteen
  forms of the refusal test did not change that. Its first parameter is a C++ `bool`.

The [saving query](../../src/boot/MEMCARD_Saving__Fv.c) is unchanged: retail computes
the comparison in one register and copies it to the result. About sixty C and C++ spellings of
the same test (conditional expressions, `switch`, `goto`, inline helpers, `bool`, wider or
narrower result types) give either the 48-byte form or an early-return form.
`SND_IsATRACPaused__FP13ATRACInstance` has the same extra copy. Reopen with evidence for a
second use of the comparison value or for the original helper structure.

**Retained USA boot sources, 15 November 2026.** Seven sources under
`nonmatching/boot/` reproduce their complete measured bodies in independent
SN links with rebuilt GNU tools, `-O2 -G0`: `SYSTEM_SetDepthWrite__Fb`
(240 bytes), `HIT_fread__FPvUiUiPi` (212), `TEXMGR_Initialize__Fv` (248),
`VRAM_InitGraphics__Fv` (208), `MCPFONT_RegisterFontTextures__Fv` (216),
`VEC_MakeMatFromYawPitchRoll__FP4VEC3N20fff` (208) and
`Spiral_EmitJoint__FP12Spiral_GroupPC12Spiral_Pointb` (260). The last two
need `gnu-ee-trial` for save order; the others also reproduce under the
default route. `HIT_fread` additionally needs the existing
`-mno-check-zero-division` option. These are retained, unaccepted sources;
rebuilt tools do not qualify the profile or earn C credit.

A temporary integration on master `37b245c6b` passed the complete boot gate:
847 exact objects, 498,900 exact text bytes, 809,872 exact raw load bytes and
the complete 856,120-byte ELF exact. Its 820 accepted bodies (108,824 bytes)
were unchanged. The run used `--unpinned-tools`; the temporary integration
and catalogue changes were removed from the retained-source contribution.
Requalification and semantic review remain necessary before promotion.

Useful source constraints: materializing the returned texture before
publishing it resolves `TEXMGR_Initialize`'s address lifetime; member-store
order resolves `VRAM_InitGraphics` (195/208, then 206/208, then exact).
The original font-width attempts remained different: `MCPFONT_FontStringPixelLength`
emits 216 bytes against 208, 63 equal positions in the compared prefix,
first difference +0x1C (hoisted constant and an extra saved register);
`MCP_FontStringPixelLength` emits 216/216 bytes, 202 equal positions,
first difference +0x31 (index/width register allocation). Reopen with new
evidence of those live ranges, rather than repeating the tested local forms.
`PAR_Reset__Fv` emits 232 bytes under the default route and 236 under
`gnu-ee-trial`, against 240 retail bytes; respectively 101/232 and 104/236
compared positions agree, first difference +0x21. Its next useful experiment
is recovery of the list/end-pointer representation, not a global profile change.

A bounded follow-up on 15 November retained the same `PAR_Reset` attempt:
keeping the block base live through direct field accesses and an explicit
next-block value, then two store-order forms, still emits 232/236 bytes with
first difference +0x21. Store order alone does not explain the missing body
bytes or the extra live list-head value. Do not repeat those three forms.

**Font-width resolution, 16 November 2026.** The retained
[`MCPFONT_FontStringPixelLength`](https://github.com/OpenRAC/rac5-sm-decomp/blob/1f14de16065f0ccd9b43be4033e0a86a303c0ba8/nonmatching/boot/MCPFONT_FontStringPixelLength__FPCcUi.c)
and [`MCP_FontStringPixelLength`](https://github.com/OpenRAC/rac5-sm-decomp/blob/1f14de16065f0ccd9b43be4033e0a86a303c0ba8/nonmatching/boot/MCP_FontStringPixelLength__FPCcUi.c)
now reproduce all 208 and 216 bytes, respectively, with rebuilt default GNU
and `gnu-ee-trial`, `-O2 -G0`, GNU assembly and independent SN links.
MCPFONT's authored inline equality predicate removes the loop-held comparison
constant and extra saved register, first reaching 194/208 equal positions.
The source uses ordinary equality, with no explicit XOR or register constraint;
the predicate is fully inlined and emits no extra function.

Both functions then become locally exact by separating the 16-bit stored total
from a wide per-glyph temporary. The temporary holds total + 1 (at most 65536)
across the helper calls; adding the glyph byte then narrows the final sum.
Neither local is exposed to the calls. This preserves wrapping, byte-prefix
consumption, original out-of-count reads and the reviewed helper ABI.
Allocation dumps explain the change: the wide temporary is allocated locally,
while the narrow stored total does not cross either call and can reuse its
register. The global index receives the other register. The prior single wide
accumulator left both values to global allocation, which prioritized the index
(21 weighted references over 66 instructions versus 10 over 32 for the width).
Declaration/initialization changes and equivalent loop rewrites did not fix it.

Independent checks verify actual object and linked text/FUNC sizes, exact raw
body bytes, normal resolution of the two helper references and no absolute-symbol
masks. Source and preprocessed C policy checks pass. A temporary integration
passed with 842 exact objects, all 809,872 load bytes and the complete
856,120-byte ELF exact. Both symbols were real compiled FUNC owners; all 840
baseline replacement records and 820 accepted bodies stayed unchanged. Its
mechanical audit leaves both ready for semantic review with no mechanical
reason. Metadata was archived then restored; the receipt is historical for that
restored checkout. The tools were unpinned: both sources remain in `nonmatching/`
and no qualification or accepted C credit follows.
This supersedes their earlier differing measurements, not the separate semantic
and qualification obligations. Unchanged-body C/C++ frontend checks did not
resolve either original attempt or identify the original compiler.

For `PAR_Reset`, guarding a `do/while` traversal with the initial empty-list test
still emits 232/236 bytes (default/trial), 87/90 equal positions, first difference
+0x21. A later ordinary iterator-object representation resolves the missing
sentinel lifetime. Address-based comparison examines the current and finishing
iterators, and a value-returned previous iterator snapshots the reverse link
before node reset. Combining this with the previously measured two-link-pair
reset order reproduces all 240 bytes under default GNU. `gnu-ee-trial` instead
emits 244 bytes, 191 equal positions, first difference +0x98 at loop padding.
The helpers are fully inlined list operations, with no extra observable use or
register constraint. Independent semantic review found no new regression;
4,096 private differential scenarios corroborate the preserved traversal,
self-links, free-chain rebuild and callback-visible state. Malformed lists,
arbitrary storage/capacity and indirect-entry boundaries remain open. This new
PAR candidate was not covered by the 842-object font experiment above.

A subsequent integration on 16 November includes all thirteen retained boot
candidates: the previous ten plus both font-width functions and `PAR_Reset`.
It passed with 853 exact objects, 498,900 exact text bytes, 809,872 exact load
bytes and the complete 856,120-byte ELF exact. All thirteen candidates were
attributed to real compiled FUNC symbols (2,884 body bytes), without absolute
symbol masks; the separate quaternion initializer stayed in the baseline.
All 840 previous replacement records and 820 accepted bodies stayed unchanged.
The mechanical audit leaves all thirteen ready for semantic review, with no
mechanical reason. The manifest, audit, attribution and integration patch were
archived and all temporary metadata restored. This used unpinned tools, so
qualification and promotion remain separate and no accepted C credit follows.

Two further retained boot sources reproduce their measured bodies after
independent SN links: [`dlib_displist_set_texture_state`](https://github.com/OpenRAC/rac5-sm-decomp/blob/1f14de16065f0ccd9b43be4033e0a86a303c0ba8/nonmatching/boot/dlib_displist_set_texture_state__FP13DLIB_DISPLISTiUlUlUlUl.c)
(204 bytes plus one zero alignment word, default GNU and `gnu-ee-trial`) and
[`AdjustDLISTSize`](https://github.com/OpenRAC/rac5-sm-decomp/blob/1f14de16065f0ccd9b43be4033e0a86a303c0ba8/nonmatching/boot/AdjustDLISTSize__FUiPP6QWdataPUi.c)
(240 bytes, default GNU). Both use `-O2 -G0` and the default GNU assembler;
`AdjustDLISTSize` under `gnu-ee-trial` emits 244 bytes, 113 equal positions
in the compared 240-byte prefix, first difference +0x58 in loop padding.
The buffer-size fallback, optional outputs and original count expression
are preserved. The direct boot path's capacity is corroborated below;
arbitrary inputs and local prefix types still need review.

**Buffer semantics, reviewed 15 November 2026 ([PR #274](https://github.com/OpenRAC/rac5-sm-decomp/pull/274)).** `g_dlibBufferSize` is a
one-list count N of 16-byte elements. The initializer at `0x01E93A68`
allocates 32N bytes with requested 64-byte alignment; its direct boot
initialization chain passes N=`0x16000`. The two direct cache-allocation
sites (`0x01E65DA4`, `0x01E66BA0`) request `0x200000` bytes.
`UpdateBufferCacheState` selects S=`0x6000` elements per list, leaving
exactly that cache tail in the `0x2C0000`-byte allocation, assuming
successful allocation and normal initialization. The optional count output
is nevertheless `0x260000`, overstating that tail by `0x60000`; the reviewed
caller discards it. Preserve the expression and do not describe its result
as remaining capacity. Arbitrary requests can wrap or yield S=0, which
selects the original N-sized lists. Allocation failure, alias writes and
indirect or imported use remain outside this direct-path proof.

**Texture-state storage, reviewed 15 November 2026.** All five direct boot
sites select mode 1 and pass the same four 64-bit payloads. For a well-formed
16-byte-aligned list, the helper advances its cursor by seven quadwords
(112 bytes): two framing words, four payload pairs and a reserved next-tag
slot. Six new quadwords are written; the old chain tag is separately
copied/backpatched, while the final slot is reserved without a store.
The retail stored template gives a four-pair count, but it resides in
writable data; its runtime value is not proved invariant. The helper chain
does not check capacity or previously open packet state. Valid prior tag
storage, a suitable template and caller headroom remain review obligations.
The combined nine-candidate experiment passed a fresh complete boot gate
on the same master: 849 exact objects, 498,900 exact text bytes, 809,872
exact load bytes and the full 856,120-byte ELF exact. The 820 accepted
bodies stayed unchanged. This used unpinned tools; temporary metadata
and flags were restored after archiving and no body was promoted.

[`Quat_ConvertToMatrixInternal<MATRIX4>`](../../src/boot/Quat_ConvertToMatrixInternal__H1Z7MATRIX4_PX01PC4QUAT_v.c)
is now a **local exact candidate, 15 November 2026**. Adapting the explicit
nine-product order and input snapshot already accepted in
[`LEVEL_06_119B10.c`](../../src/levels/shared/LEVEL_06_119B10.c), with its
packed MATRIX3 outputs mapped to the boot's four-float MATRIX4 stride,
reproduces 184/184 bytes on the first retry. Independent SN links under
rebuilt default GNU and `gnu-ee-trial`, `-O2 -G0`, default GNU assembler,
agree. Both objects and linked ELFs have actual 184-byte text sections and
184-byte non-absolute function symbols; no trimming, relocation or undefined
external is involved. The separately called 56-byte initializer is excluded.

The earlier retained row-order source gave 98/184 equal positions, first
difference at entry; diagonal-first stores gave 81/184, first +2, and
capturing input components alone did not change that object. Those are
superseded measurements, not a reason to alter the compiler. The new
candidate was then included in a temporary complete-boot integration with
the other nine: **850 exact objects, 498,900 exact text bytes, 809,872 exact
load bytes and the complete 856,120-byte ELF exact**. The canonical
quaternion's absolute alias was removed for that experiment; its real
compiled function symbol owns all 184 bytes, while the distinct
`func_1E77FB8` alias and following initializer stay separate. All 840 prior
replacement records and the 820 accepted bodies were unchanged. All ten
candidates passed the mechanical promotion audit as ready for semantic
review. The receipt, manifest, attribution checks and exact integration
patch were archived, then the temporary metadata and flags were restored.
This supersedes the earlier nine-candidate-only gate limit, but still uses
unpinned tools: qualification and promotion remain pending, with no C credit
added.

All four quaternion components are read before the first output store.
The internal body writes slots `0,1,2,4,5,6,8,9,10`; the accepted wrapper
fills the other seven slots, completing all sixteen floats. No normalization
occurs, and this review establishes no unit-norm input invariant. The input
snapshot permits ordinary overlap of valid readable/writable storage at the
machine level; do not invent a disjointness requirement. Storage alignment
and C object-lifetime/effective-type obligations still apply.

Before promotion, review the local prefix types and caller domains.
The seven direct `HIT_fread` callers use nonzero unit sizes, but indirect
callers and extreme size-zero callback results leave division semantics open.
On 23 December 2026 the hold was lifted. The whole executable is built with
`-mno-check-zero-division`, so the missing guard is a property of the build and
makes no statement about a zero unit size. The body divides by it unchecked, as
the game does.

**REL caller follow-up, 16 November 2026.** All 21 USA module hashes were
checked against the catalogue. Their 5,579 named symbols and 85,694 named
relocations contain no `HIT_fread__FPvUiUiPi` symbol or reference, so there
are no named imported calls whose unit-size argument can be classified.
Scans of the catalogued code found no fixed direct jump/call to the boot
entry `0x01E8C858`; aligned payload-word scans found no absolute entry
address either. The twenty numbered modules have separately placed,
accepted local copies; those are not evidence about callers of the boot
body. These bounded pre-relocation scans do not exclude split/constructed
pointers, runtime dispatch or arbitrary indirect use. The divisor-domain
hold therefore remained open; this is not proof that zero is unreachable.

The direct `VRAM_InitGraphics` caller establishes the allocator's initial
state; invalid or indirect entry states remain unproven. `Spiral_EmitJoint`
requires nonempty, sufficiently allocated point storage, whose complete
caller invariant is not yet established. Preserve the one-time font
registration flag and its failed-lookup behavior.

#### USA boot bodies of 112–444 bytes (17 November 2026)

Twenty open boot bodies of 112 to 444 bytes were attempted and are retained
under `nonmatching/boot/`. Twelve reproduce every body byte after an
independent SN link at the retail address: the three transition
`*_StartSound__Fv` bodies, `VID_InitBink__Fv`,
`MCP_FontPrintWindowSetStructDefaults`, `LIGHT_SetupLightsNearPoint`,
`HEROSKIN_Init__Fv`, `TEXMGR_SetColorIndexWithColorTo` and
`MCPTRANS_DREAM_Animate__Ff` under the rebuilt default GNU route and
`gnu-ee-trial`; `WAD_FindAssetsBySignature`, `PS2HEAP_Free__FPv` and (since
26 November) `MCPI_InitializeMcpGlobals__Fv` under the default route only.
Two more became exact on 26 November and are not yet in the gate below:
`PS2HEAP_Malloc__FUi` (both routes) and `UTIL_GS_WRITE_FIFO__FP11DLIB_GIFTAG`
(default route).
On 26 November 2026 a complete boot gate on master `ef75f8a07` with these
twelve bodies linked as provisional owners (default route,
`--unpinned-tools`) passed: 879 exact objects, `.text` and the loaded segment
exact, complete ELF exact; the 847 accepted bodies are unchanged and the
promotion audit lists the twelve as ready for semantic review. The rebuilt
tools are not hash-qualified, so nothing is promoted. A static review of the
retail boot found no direct transfer into the interior of any of the twelve
bodies; the bytes after the shorter bodies are separately called static
initializers or unreachable stack-adjustment fragments, left to the assembly
baseline. Source shapes that mattered:

- `WAD_FindAssetsBySignature`: the entry type is kept in a local that the
  loop exit tests, and the null test after the loop is made on a copy of the
  result pointer; testing the loop pointer directly merges the two exits.
- `MCPTRANS_DREAM_Animate__Ff`: a local pointer assigned only after the
  conditional block, and three adjacent stores written in the reverse of the
  retail order.
- Declarations reconciled on 25 November 2026 (master `ef75f8a07`, all still
  exact on both routes): `VID_InitBink__Fv` returns `int`, and its only direct
  caller, the retained `SND_InitScream__Fv` trial, now declares that result
  and stays 552/552; `HEROSKIN_Init__Fv` stores the byte at `+0x2E0` as
  `signed char`, as the accepted `HEROSKIN_TermSinglePlayer__Fv` does (the
  accepted `HEROSKIN_InitSinglePlayer__Fv` declares that member `int` but
  never accesses it), and places its table pointers at `+0x2D4`/`+0x2D8`
  inside the padding of the accepted layout; the three `*_StartSound__Fv`
  bodies use the callee prototypes of existing sources. The accepted
  `SND_ConstructPositionalSound` definition lists twelve parameters while its
  mangled name and accepted level callers have thirteen (two `bool`); this
  needs its own review.
- Declarations reviewed on 26 November 2026: `MCPI_InitializeMcpGlobals__Fv`
  was parked as a scheduling difference after about twenty source forms, but
  the cause was two declarations. Declaring the callee `HEROSKIN_Init__Fv`
  `void`, as its exact definition is, fixes the order of the table address
  halves (326 to 342 of 344 bytes), and the two remaining bytes were two font
  tables named one 0x10000 page too high (`D_01EEDB20`/`D_01EEDF20` instead of
  the reference symbols `FontTableNormal`/`FontTableJapanNormal`). Before
  calling a difference "scheduling", compare the linked relocation fields and
  the callee declarations with their definitions. `LIGHT_SetupLightsNearPoint`
  is now `void`, as the accepted wrapper declares it (still exact).
  `MCPTRANS_DREAM_Animate__Ff` keeps names only where existing sources or a
  callee give evidence; the other values keep their addresses.
- `UTIL_GS_WRITE_FIFO`: the GIF FIFO at `0x10006000` is a hardware register,
  written through a `volatile` quadword lvalue as accepted boot sources write
  the `0x1000xxxx` registers; that keeps the store out of the loop's delay
  slot, which the compiler then fills with the next load as retail does.
- `PS2HEAP_Malloc__FUi`: register allocation, read from the `.lreg`/`.greg`
  dumps (pass the dump flags one at a time; `-da` overflows a host buffer).
  Global allocation ranks pseudos by references (loop references count
  double) over live length. The size is rounded in place in the argument, and
  the best-fit test records a new best block in two places (first fitting
  block, then any smaller one) instead of one combined condition: the same
  instructions, but the extra references rank the chosen block above the size
  so the two take retail's saved registers. When two values swap saved
  registers, compare their priorities in `.greg` before trying more shapes.
- Remaining differences that point at the compiler rather than the source:
  `SYSTEM_UploadMatrix` needs a 128-bit zero kept in a register (`por`)
  before a quadword store, which our `cc1` always folds into the zero
  register while the `sdk991111` compiler keeps it (that compiler differs
  elsewhere in this body); `MCPFONT_DrawTextureSimpleArea` matches except its
  prologue and epilogue, where retail saves the eight saved registers and the
  register holding the tenth argument as quadwords in ascending order, with
  no 128-bit value in the body.
- `MEMCARD_ProcessClientRequests`: the handler arguments are the same in the
  merged state blocks (the request detail word for the detail handlers,
  none for the others), so differing arguments do not explain why retail keeps
  four flag tests; the flag is the existing `memcard_multiplayer_save`.
- Still open: the update counter `material_current` is compared unsigned in
  `MATERIAL_RegisterForUpdate`, while `MATERIAL_Init` declares it `int`. The
  boot program accesses that word only in these two functions, and
  `MATERIAL_Init` only stores zero, so the unsigned comparison is the only
  evidence of its type; aligning the accepted declaration changes no bytes
  but is left to review of that accepted file.

The six others stay measured trials with their remaining difference in the
header: the quadword-save prologue (`MCPFONT_DrawTextureSimpleArea`), a
128-bit zero kept in a register (`SYSTEM_UploadMatrix`), merged identical
switch states
(`MEMCARD_ProcessClientRequests`), a double comparison constant built in
integer registers by retail but loaded from memory by our output
(`MATERIAL_RegisterForUpdate`), one float register swap
(`MCPTRANS_UpdateStarStreaks`, 264 of 268 bytes under `gnu-ee-trial` since a
flag byte named one 0x10000 page too high was corrected) and division padding
(`dlib_ms_screen_matrix`: exact under `gnu-ee-trial-divpad` since
26 November once its sixteen stores follow the order the dumps require; the
default route lacks only the two nops before the division, blocker 09).

#### USA boot bodies of 164–472 bytes (26 November 2026)

Twenty further boot intervals of 264 to 496 bytes were reserved on
26 November 2026; three of them (`VEC_MultiplyMatrix4`, `MultMatrix`,
`customGsSyncPath`) are original assembly in `config/handwritten_asm.tsv`
(VU0 macro instructions) and were released without C. A fourth,
`dlib_displist_send_dma`, was released too while it was still listed; the
classification below has since removed it, so it is open C work again
(`sync` through `__builtin_rac5_sync` under `sdk991111sync`). A grouped
complete boot gate on master `ef75f8a07` (default
route with the four `gnu-ee-trial` sound bodies selected per file,
`--unpinned-tools`) linked 51 exact retained bodies of this contributor's
reserved scope as provisional owners, including the default-route ones
below and in the previous section: 918 exact objects, `.text`, the loaded
segment and the complete ELF exact, the 847 accepted bodies unchanged, and
the promotion audit lists the 51 as ready for semantic review. It does not
include the bodies exact only under a level profile, nor the two
"extra result copy" bodies. Results after independent SN links at the
retail addresses:

- Exact under the rebuilt default GNU route and `gnu-ee-trial`:
  `MODULE_LoadModule__FPCc` (400), `MODULE_StartModule__FiiPCvi` (456),
  `MCP_UpdateRCPMLoadState__Fi` (a 164-byte body at the start of a 448-byte
  interval), `SYSTEM_ActivateMicrocode__F13PS2_MICROCODE` (460) and
  `VEC_MultiplyMatrix4By3` (432). The last two are the accepted level sources
  of the same functions with their callees and data renamed to the boot
  symbols. `MODULE_LoadModule` stores the address of `lib_main__FiPPc`, which
  the reference symbol table lists as unresolved at address zero, rather than
  a null constant.
- Texture transfer helpers: `readTexPSMCT16__FiiiiiiPv` (444) and
  `writeTexPSMT8__FiiiiiiPv` (456) are exact on both routes;
  `readTexPSMCT32__FiiiiiiPv` is 372 of 408 bytes with the same instructions
  except two swapped argument registers in the inner loop. What mattered: one
  variable per swizzle step (page, offset in the page, block, offset in the
  block, column), each written as a subtraction rather than `%`, so the
  compiler moves the row terms out of the inner loop as retail does; the word
  address accumulated one term at a time (a single expression is regrouped
  and grows by eight bytes); and the last table lookup placed after the word
  address is complete.
- `RIBBON_ClearInactiveJoints` (a 240-byte body in a 384-byte interval) is
  exact under the default route with the existing per-file option
  `-mno-check-zero-division`; the iterator's node is read once into a local
  before the clearing loop. `FOG_Update__FUi` (492) is exact only under
  `gnu-ee-trial-divpad`. `BLOOM_Upsample` (444, two scheduling slots) and the
  two speck emitter updates (456 each, `-fno-gcse`, the order of a dozen
  loads and stores in one block copy) stay measured trials.
- Exact only under `gnu-ee-trial-divpad`: the three `scee::Psp::Gum`
  functions `Perspective` (416), `TexPerspective` (380) and `Ortho` (472).
  Retail pads every float division with two nops, which the default route
  does not do; compiling with the SDK assembler pinned for their accepted Gum
  siblings does not add them, so the padding comes from the compiler. With
  `FOG_Update`, `CAMERA_SetFovX`, `CAMERA_Reset` and `dlib_ms_screen_matrix`
  this makes seven boot bodies that need the division padding of the level
  profiles. `Ortho`
  needed the three reciprocals scaled in place (`ix = ix + ix;` and so on):
  being set twice moves the depth reciprocal from local to global allocation,
  which gives it retail's callee-saved register.
- The "extra result copy" class (`SND_IsATRACPaused`, 72 bytes, and
  `MEMCARD_Saving__Fv`, 52 bytes, previously four bytes short after about
  sixty forms) is exact on both routes when the result is held in a
  one-member struct of one byte. The dumps show why: with any `int`, `char`,
  `short` or enum local, the MIPS target widens the local to a full register
  and CSE merges the comparison into it; a struct local is not widened, so
  the copy from the comparison register survives as in retail. The retail
  boot shows the same comparison-then-copy only in these two bodies and in two
  others that then test the copy as a byte, which fits a one-byte C++ `bool`
  in the original. Whether this plain-C stand-in for `bool` is acceptable is a
  review question; the `int` forms (68 and 48 bytes) are the alternative.
- Declarations to reconcile in review: `MODULE_LoadModule` uses the results
  of `HIT_fseek__FPii9SEEKPARAM` and `HIT_fclose__FPi` (accepted as `void`);
  `MCP_UpdateRCPMLoadState` needs `g_level_index` signed (a signed branch on
  it), while the accepted `MCP_StartLevelModule__Fv` declares it `unsigned`.

### Retained USA boot near misses revisited (28 November 2026)

These are isolated measurements: rebuilt tools, -O2 -G0, an independent link at the
retail address with relocations resolved to retail symbols. They are not a
complete-program gate or a qualification. The sources are in `nonmatching/boot/`.

**Now exact locally (sources updated):**
- `DRAW_BeginUpdate` (420 bytes, default route). The material-cache word is
  `unsigned`: retail resets it with a two-instruction all-ones constant, which this
  route emits only for an `unsigned int` lvalue. The accepted level source declares
  the same object unsigned. Accepted `DRAW_EndUpdate` still declares it `int`; it
  compiles to the same bytes either way, but its declaration must be reconciled
  before promotion.
- `readTexPSMCT32` (408 bytes, default route and `gnu-ee-trial`). The address is
  summed left to right: page, start and block in one statement, then the column
  and the table word in separate statements, with the table word read first. Of 48
  measured splits only this one is exact.
- `MCPTRANS_FALL_SpeckEmitterUpdate` and `MCPTRANS_DREAM_SpeckEmitterUpdate` (456
  bytes each, `gnu-ee-trial`). The rate global is read once into a local; reading
  it three times reloads it. The retained 12-float copy order is required.
- `MATERIAL_RegisterForUpdate` (320 bytes, default route or `gnu-ee-trial`, with the
  per-source `as=ps2eeas` route). The double comparison constant was an assembler
  difference: `cc1` emits `li.d`, and only Ps2EeAs expands it inline as retail does.
  The loop is written `if (!(v > limit)) { reload; if (!(v > limit)) continue; }`.
  A `<=` form is also exact, but it changes the NaN case.

- `MEMCARD_ProcessClientRequests` (372 bytes, default route and `gnu-ee-trial`; the
  15 jump-table words equal the retail table). The four flag-test blocks must all use
  the same positive form in source order 1, 3, 2, 4. Mixing polarities between the
  state pairs lets the compiler cross-jump them into two blocks (324 bytes).

**New retained bodies, exact locally (no C before):**
- `AsciiString2Sjis` (152 bytes, default route and `gnu-ee-trial`). The swapped
  halfword is built from separate low and high `int` temporaries, low first. The
  8 bytes before the next label are not claimed.
- `MCPTRANS_SHRINK_UpdateCamera`, `MCPTRANS_FALL_UpdateCamera` and
  `MCPTRANS_DREAM_UpdateCamera` (168 bytes each, default route). They copy the
  identity matrix and advance a timer, and they return the matrix address, which
  retail leaves in `$v0`. The accepted caller `MCP_UpdateCameraCB` declares them
  `void`, and the SpeckEmitter sources declare two of the matrices `float[]`, so
  the prototypes and declarations need reconciling.
- `Push__t5Stack…tMEMCARD_STATE_NODE` (120 bytes, default route and
  `gnu-ee-trial`), through an inline `IsFull` test. Its count must be `unsigned`
  (a signed count gives 119 of 120), while the accepted `Reset` declares it `int`.
  The following unnamed 56-byte routine is not covered.
- `VRAM_Alloc` (180 bytes, default route and `gnu-ee-trial`). The count is read once
  into a local, the rounding takes two statements, and the offset update is
  `+= 0x2000 + sz`. It reads the per-type totals as `unsigned int`; the accepted
  `VRAM_Initialize` declares them `char[]`.
- `PS2HEAP_Init` (first C attempt, 151 of 184): the loop and store schedule match.
  Four prologue registers are permuted, and the first four stores after the loop are
  in another order.
- `writeTexPSMT4` (592 bytes, default route and `gnu-ee-trial`) is exact in the
  style of its siblings. The block offset is computed after the width is halved.
- `LOAD_CHARACTER_SkinGdeFile` (first attempt, 382 of 440): the control flow, the
  frame and the calls match, but the nested-loop register allocation differs.
- `SpiralSphere_Start` (first attempt, 246 of 364 under `gnu-ee-trial`). The compiler
  output is instruction-identical apart from two `nop` that the GNU assembler puts
  before the loop label: a coprocessor hazard after `mtc1` and the loop alignment.
  Ps2EeAs removes those two but also another one that retail keeps (360 bytes).
- `VRAM_RenderTo` (632 bytes, default route, `gnu-ee-trial` and divpad) is exact.
  Each packet has its own cursor, and the header words are written in order. The VRAM
  address is read through an `unsigned int` view of the target, which keeps the
  global store ahead of the loads as in retail (an ordinary member read gives 477).
  Review whether that access form is justified.
- `RENDEREFFECT_Init` (first attempt, 564 of 588 bytes compiled). Every instruction
  class matches, but retail hoists all four loop constants into saved float
  registers, while this route hoists only two and reloads 17.0 and 0.1 on each
  inner iteration.
- `MCPTRANS_SHRINK_Animate` (696 bytes, default route and `gnu-ee-trial`) is exact
  with a measured closing statement order: one vector computed into z and copied to
  y and x, and the second spiral's height computed first (the natural order gives
  628). It reads the timer and ramp as floats, while the accepted
  `MCPTRANS_SHRINK_Shutdown` declares them `int`.
- `MCPTRANS_UpdateCamera` (612-byte body) is exact only with `gnu-ee-trial-divpad`
  followed by Ps2EeAs: the full 616-byte span, padding word included. With GNU `as`
  it is 611 of 612, because the clamp's join label lands after a hazard `nop`. No
  boot route combines those two today.
- `TJZIP_Decompress` (592 bytes, default route and `gnu-ee-trial`) and
  `moduleThreadContainer` (216 bytes) are exact. `TJZIP` stores `g_pCallbackAt`
  before `g_pCallback`. `moduleThreadContainer` keeps retail's uninitialised
  `argc`, an original bug that review must accept or reject.
- `BLOOM_Downsample` (first attempt, 635 of 644 under `gnu-ee-trial`): only the
  argument setup of one three-constant call differs.
- `TEXMGR_SetActiveTextureFromRenderTarget`: after removing an unsupported unused
  clear array and its `memset`, the retained ordinary C produces 664 of 712 bytes
  with the pinned compiler and Ps2EeAs (`-O2 -G0`, `as=ps2eeas`), with 118 equal
  reference bytes and first difference at +0. The earlier 712-byte frame relied
  on that unsupported storage and is not evidence for this C. Recover the actual
  object/packet ownership behind the clearing stores before revisiting lifetimes.
- `GenerateNewPube` and `JigglePube` (first attempts, `gnu-ee-trial` with
  `-mno-check-zero-division`). Retail has no delay `nop` after `mfc1`, which only
  the level `r5900-mfc1` assembler and Ps2EeAs reproduce. With Ps2EeAs,
  `GenerateNewPube` reaches 686 of 692: three loop constants are loaded in another
  order. `JigglePube` is 600 of 636 at the retail size, and only its register
  allocation differs.
- `main` (452 bytes, `gnu-ee-trial`) is exact with an early return on each failure
  path. The two unnamed routines that follow it in its interval (0x01E65E48 and
  0x01E65EF0) are separate bodies.
- `ClankTransExhaust_EmitParticles`, `SkyboardTransExhaust_EmitParticles` (688 bytes
  each) and `RatchetShipExhaust_EmitParticles` (720), for the overloads taking two
  joint-storage pointers, are exact under `gnu-ee-trial`. The vector steps go through
  small inline pointer helpers, and a `float dist[2] = {0}` initializer produces the
  retail `memset` call. The accepted ship sibling declares its first parameter
  `char *`, whereas the mangled name says `int`.
- The two unnamed routines after `main` are exact under `gnu-ee-trial` and the
  default route: `func_1E65E48` (168 bytes, startup sequence) and `func_1E65EF0`
  (36 bytes plus one zero word, shutdown). `func_1E65E48` copies an `{7, 1}` pool
  constant from `.rodata` at 0x01F1D3A0, so its campaign record needs that pool.
  `func_1E65EF0` cannot fill an 8-byte aligned span (same rule as `func_1E92F40`).
  `func_1E65E48` is in the campaign with that pool; `main.c` uses both names.
- `SYSTEM_BuildMatrixUploadCallList` (first attempt, 465 of 528 with `as=ps2eeas`).
  Its DMA tags are 64-bit bitfield writes, not Blocker 16. The matrix loop differs
  because the compiler turns the cursor increments into induction variables. A
  `const volatile` matrix pointer stops that and makes the body exact, but nothing
  else supports that qualifier, so it is recorded as a diagnostic only.
- `DISPLAY_CalcFovX` (first attempt, 119 of 140 under `gnu-ee-trial-divpad`): retail
  puts one `nop` before its second `div.s`, while the divpad route puts two. A scan
  of every boot `div.s` found 0 to 3 `nop` in front. A multiply right before the
  division appears with 0, 1 and 2 `nop`, an `mtc1` with 1 and 2, and two FP loads
  with 0 and 2. No local rule explains the count, so a division-padding profile
  must be checked per source (Blocker 09).
- `TJZIP_ParseDictionaryCode` (940 bytes, default route and `gnu-ee-trial`) is exact.
  Every byte read uses the sibling's loop form, the deepest form computes the length
  before the distance, and the third byte of the 0xC0 form has its own variable.
- `UMD_ExpandFilename` (668 bytes, default route) is exact: the terminator is stored
  per branch, after the helper call in the project branch. The empty helper at
  0x01E65680 and the eight path strings have no names in `symbols.tsv` yet.
- `TEXMGR_SetCurrent`: after the same unsupported local clear is removed, pinned
  C with `-O2 -G0 -mno-check-zero-division` and `as=ps2eeas` produces 880 of
  896 bytes, with 198 equal reference bytes and first difference at +0. The old
  896-byte frame and its scheduling measurements are superseded. Preserve the
  useful packet construction, recover the real clearing destination, and avoid
  unused locals whose only purpose is to steer stack layout. Neither texture
  attempt is accepted or linked into the provisional boot witness set.
- `SYSTEM_BuildUploadVecs` is blocked like the DMA tags below: its first quadword
  is a 128-bit word-shift chain (46 of 184 bytes through a union).

**Improved, not exact:**
- `SIG_CalcCaseInsensitiveSignature`: 165/216, up from 121. The separator test now
  reuses the loop byte. Retail keeps a separate copy of the cursor for the
  lookahead scan.

- `func_1E92FC0`: 763/792 under `gnu-ee-trial`, up from 492. The camera distance now
  comes from one inline helper. Only the angle conversion differs: retail loads pi
  before 180 and puts one `nop` before the multiply-fed division.

**New constraints:**
- *Padding before square roots only.* A private `cc1` built from the
  `gnu-ee-trial-divpad` tree, padding `sqrt.s` and `rsqrt.s` but not `div.s`, makes
  `VEC_AngleBetweenVectors` (316 bytes) and `CAMERA_SetFovX` (280 bytes) exact
  with their retained sources unchanged. In retail game code most `sqrt.s` sites
  have two `nop`, and many `div.s` sites after `mtc1` have one. There are
  counter-sites (nine `add.s`→`sqrt.s` sites without padding), so such a route
  would be opt-in per source. It is a hypothesis: no public patch, regression
  controls or qualification exist.
- *128-bit zero stores.* `SYSTEM_UploadMatrix` reaches the retail opcode sequence
  except one missing `por`. This happens once its display-list fields are typed
  `int`, so that `dl->cur` is re-read after each store. Retail C code loads a
  128-bit zero into a register (`por`) before `sq`. The default route stores it
  from `$zero`: the expanded RTL is the same, so the cause is the 128-bit move
  pattern. About 20 boot functions use the `por`/`sq` form, among them
  `DRAW_PostUpdate`, `FlushTexTransform`, `MATERIAL_Activate` and
  `UTIL_Draw2DLine`. They are probably blocked the same way.
- *Delayed-branch filling.* `SND_PauseAtrac` already has the retail refusal layout
  before delay-slot filling. The delay-slot pass moves the zero result twice, then
  inverts the branch to the epilogue. A private C++ front end built from the
  pinned sources gives the same 160 bytes with real `bool` types.
- *Quadword callee saves.* `MCPFONT_DrawTextureSimpleArea` differs only in its
  save area: retail stores s0-s7 and fp as quadwords in 16-byte slots. A private
  `gnu-ee-trial` build that restores the R5900 TImode slot anchor for those
  registers, which patch 0000 neutralises, makes it exact with the source
  unchanged. Retail mostly saves with `sd`, so this could only be a per-source
  profile, after regression controls.
- *First-pass scheduling across calls.* In `BLOOM_Upsample` (312 of 444) the loop
  counter decrement sits after the second call before scheduling, but the first
  scheduling pass hoists it ahead of the first call. About twenty loop forms
  leave it there.
- *128-bit DMA tags (Blocker 16).* `dlib_displist_send_dma` (380 bytes) can use
  `__builtin_rac5_sync` under `sdk991111sync` for its `sync`, but its end tag
  (`0xF0000000`) is a 128-bit shift and or chain stored with one `sq`. Every
  available `cc1` refuses such an operation. Union, aligned-struct and initializer
  spellings go through memory: the body is 20 bytes shorter, 64 of 360 bytes equal.
  So the removal from the assembly list does not make it reachable yet.
  `dlib_displist_add_call` (60 bytes) is blocked the same way: 10 to 13 of 60 bytes.
- *Register tie after a block move.* `MCPTRANS_UpdateStarStreaks` stays at
  264/268 after about forty further shapes, including a statement-expression model
  of the C++ constructor and copy.

### USA BOOT compiler and assembler checks (9 December 2026)

The USA BOOT replay paired `gnu-ee-trial-divpad` (`-O2 -G0`)
with the pinned Ps2EeAs assembler. The retained
[`SpiralSphere_Start` C](../../src/boot/SpiralSphere_Start__FP12Spiral_GroupPC4VEC3T1UifT1i.c) (accepted 21 December 2026)
supplied all 364 bytes at `0x01E76268`. The retained
[`MCPTRANS_UpdateCamera` C](../../src/boot/MCPTRANS_UpdateCamera__Ff.c) (accepted 21 December 2026)
reproduced its 612-byte body at `0x01E69F78` on the same route.
[`DISPLAY_CalcFovX`](../../src/boot/DISPLAY_CalcFovX__Ff.c) (accepted 23 December 2026) reproduced
its 140-byte body at `0x01E89518` with `gnu-ee-trial-divpad-mulfeed`,
`-O2 -G0` and GNU `as`. This route retains the one-word division padding
after a multiply produces the dividend. Each body ends at its return delay
slot and has a separate zero alignment word.

A follow-up rebuilt [`sceKernelGetSystemTimeWide`](../../src/boot/sceKernelGetSystemTimeWide__Fv.c) (accepted 21 December 2026)
(136 bytes at `0x01E86320`) and [`PS2HEAP_Init`](../../src/boot/PS2HEAP_Init__Fv.c) (accepted 21 December 2026)
(184 bytes at `0x01E8F970`) with the rebuilt default GNU EE compiler,
`-O2 -G0` and GNU `as`. Both spans end at the return delay slot. The
separate routine after `sceKernelGetSystemTimeWide` stays in the assembly
baseline. The ProDG 2.95.3 compiler with `-O2 -G0` and GNU `as` also
reproduced [`ps2fioOpenPartition`](../../src/boot/ps2fioOpenPartition.c) (accepted 21 December 2026)
(208 bytes at `0x01EBC618`) and [`ps2fioVerifyDir`](../../src/boot/ps2fioVerifyDir.c) (accepted 21 December 2026)
(212 bytes at `0x01EBCD18`).

Compiling and linking all seven functions together reproduced the
entire 856,120-byte USA BOOT ELF, including all 809,872 file-backed load
bytes. All seven replacements had global ELF function symbols with the expected
addresses and body sizes. The full BOOT compiler configuration and
qualified-tool run are pending. The 1,856 compiled bytes are provisional.

On the same ProDG route, `ps2fioRemoveDir` still differs in 14 words, first
at `+0x88`. With `-fno-gcse`, `ps2fioCopyFile` retains a complete 380-byte
extent and differs in 26 words, first at `+0xDC`. The previous retained
sources were used unchanged for both trials.

The focused SN-link checks also reproduced the remaining differences for
the retained `BLOOM_Downsample` (three words at `+0xDC` onwards, with
`gnu-ee-trial` and GNU `as`) and `GenerateNewPube` (four words, first at
`+0x128`, with `gnu-ee-trial`, `-mno-check-zero-division` and Ps2EeAs).
Sharing the random draw before the two turn calculations emitted 672
bytes against the 692-byte `GenerateNewPube` body and increased the
distance to 151 words. The existing constant-load order diagnosis remains.

`JigglePube` still differs in 32 of 159 words after a full SN link using
`gnu-ee-trial`, `-mno-check-zero-division` and `r5900-mfc1`. The retained
`SYSTEM_BuildMatrixUploadCallList` differs in 24 words with the rebuilt
default compiler and Ps2EeAs. Writing each quadword through its own four
float elements keeps the access within the array object but emits 504
bytes and increases the difference to 76 words. The previous loop remains
the closer retained attempt.

For `MCPTRANS_UpdateStarStreaks`, the retained 268-byte body still differs
by four linked words, first at `+0xA0`. Reversing the local vector roles
increased the difference to fourteen words on `gnu-ee-trial-divpad-division-only`
with GNU `as`. Copying three scalar fields and initializing an aggregate
from the three fields emitted 244 and 292 bytes on `gnu-ee-trial`,
respectively, both with a difference in the first word. The remaining
question is how the original aggregate copy kept the destination live in
the scheduling block and changed the floating-point register allocation.

### Original assembly classification (26 November 2026)

`config/handwritten_asm.tsv` now lists retail code by the rule OpenRAC/rac1-decomp
states in `docs/game/asm-classification.md`, which rac2-decomp and rac3-decomp
apply with `ASM_FUNC`: a report unit is original assembly when it is one routine
that holds an instruction no pinned C chain emits, or nothing but syscall
trampolines. Inline assembly is not C evidence here, so these bodies have no C
form. `tools/handwritten_asm.py` checks the table against the catalogues in CI
and, with `--retail`, each row's evidence against the retail bytes;
`tools/progress_status.py` counts the rows in a column of their own. They are
finished work but not C: neither the accepted C totals nor the ByteMatch report
count them. (Since 23 December 2026 the ByteMatch report
[counts them as finished](#original-assembly-counted-as-finished-23-december-2026).)

Listed: **86 boot units (13,120 bytes) and 2 level shapes (596 bytes, 40
placements)**. 49 units are syscall trampolines; 17 access coprocessor 0; 13 use
128-bit MMI operations ee-gcc has no pattern for (the eight string routines,
`memchr`, `memset`, `memcmp` and two YUV converters); 8 use VU0 macro
instructions, two of them the level copies of `VEC_MultiplyMatrix4` and
`customGsSyncPath`; `iSetTimerHandler` stores `$gp` itself. 42 rows have a
relocation-masked identical twin that rac1, rac2 or rac3 keeps as handwritten
assembly, and the row names it.

Removed from the previous list:

- `isceSifSendCmd`: accepted C now covers its 60-byte body; the rest of its
  interval is unlabeled code with no such instruction.
- `dlib_displist_send_dma__FP13DLIB_DISPLISTi`: its only special instruction is
  `sync`, which `__builtin_rac5_sync` emits under `sdk991111sync`. It is open C
  work again.
- `scePadSetDmaCallback`: its `$gp` store is in the first of the two functions
  its interval holds (see below).

Left open for review rather than listed:

- Evidence in one of several functions of an interval: `StartTimerSystemTime`,
  `StartThread`, `scePadInit`, `EIntr`, `asyncPs2fioLseek` and
  `scePowerOffHandler` (one `ei` each), `YUV_16_4x2_even` (MMI in the first of
  two functions), `mixtoflat256format` (MMI in its last function) and
  `scePadSetDmaCallback`. A reviewed boundary split would let the function with
  the evidence be listed alone.
- C and trampolines, or an inline `syscall`, in one interval: `Exit`, `kputs`,
  `_InitSys`, `InitTLBFunctions`, `iWakeupThread` and `_exit`.
- 128-bit moves only (`pcpyld`, `por`): `radmemcpy`, `radmemset`,
  `radmemset16`, and 48 compiled units; ee-gcc emits these moves itself.
- `sync` only: `SYSTEM_EndFrame__FbUi`, `sceGsSetDefClear`,
  `sceSifWriteBackDCache` and four level units. rac1 lists its
  `sceSifWriteBackDCache` from the local labels in the SDK library's symbol table,
  evidence this project does not hold.
- `iGetTimerSystemTime`: rac3 keeps an identical twin as handwritten assembly, but
  its 76 bytes hold no instruction outside ee-gcc's output. List it once a reason
  is recorded (it is recorded and listed since 23 December 2026, see the new rows below).
- The five sound-state bodies with a code-1 `break` (blocker 16) remain a
  maintainer decision.

### Original assembly behind accepted bodies (23 December 2026)

The accepted C bodies divide their label intervals into smaller report units,
so more units are now one routine alone. `tools/handwritten_asm.py` also takes
the unit behind an accepted body, `<symbol>.unlabeled_tail`, when its address
and size agree with the report. The rule for the evidence is unchanged, and
`--retail` confirms it for every row. 12 units with 2,476 bytes are new; the
table now has **98 boot units (15,380 bytes)**.

- Alone in their units since the functions behind them were accepted: `EIntr`
  (`ei`), `YUV_16_4x2_even` (128-bit MMI operations, `pref`, and a stack
  aligned through `$at`) and `scePadSetDmaCallback` (stores `$gp` itself).
- Behind an accepted body: the interrupt handlers `func_01EA3860`,
  `func_01ED3B90` and `func_01ED9728`. Each ends with `ei` and gives its
  callback another `$gp`.
- Behind an accepted body: seven system call stubs in 6 units (112 bytes).

Still open, because the table's rule does not cover them:

- `sceSifAddCmdHandler`, `sceSifExecNotifyHandler`, `sceSdRemote` and
  `sceSifCallRpc` copy `$gp` to another register, and two of them also set it.
  No C chain here emits such a move, but the class `gp-store` asks for a store
  of `$gp` itself. No class was needed: later the same day all four became C with
  [reviewed helpers](#usa-boot-functions-that-call-the-helpers-of-rac1-rac2-and-rac3-23-december-2026).
- `scePowerOffHandler` is two routines in one unit: the first stores `$gp`, the
  second ends with `ei`. `StartThread` and the code behind `InitTLB` have the
  evidence in only one of their routines. Behind `asyncPs2fioLseek`, 136 of 176
  bytes are frame releases that nothing reaches. The two routines of
  `scePowerOffHandler` and the handlers behind `StartThread` and `asyncPs2fioLseek` are
  [C since the same day](#usa-boot-functions-that-call-the-helpers-of-rac1-rac2-and-rac3-23-december-2026).
- Eight more system call stubs share six units with an alignment word or a word
  of other code; the class `syscall` takes nothing but stubs.
- `iWakeupThread` has a system call inside other code, although rac3 keeps an
  identical twin as handwritten assembly. `iGetTimerSystemTime` and
  `GetTimerSystemTime` read the timer with ordinary instructions. Later the same day the
  first two were listed, with the reasons given in the next section.
- `func_01EB2F30` is ordinary code around twelve MMI operations for which the
  SN compiler has builtin functions. `mult64anddiv` and `func_01EA9860` use
  `plzcw`, for which it has one too; the first is [C since the same day](#usa-boot-functions-that-call-the-helpers-of-rac1-rac2-and-rac3-23-december-2026). `radmemset`, `radmemset16` and `radmemcpy`
  only move 128-bit values.
- `memcpy`, `memmove` and the three debugger hooks (`snNotifyDebugger`,
  `snAllBreaksOut`, `snAllBreaksIn`) hold no instruction that a C chain never
  emits.

**Builtin functions for MMI operations.** The GNU chains have no pattern for
the operations that the class `mmi` counts. The SN compiler (GCC 2.95.3 SN
BUILD 1.36, `prodg2953`) has a builtin function for each of the 20 that the
rows name; one small function for each operation confirms it. Quadwords that
are loaded from memory cost nothing there. A 32- or 64-bit operand costs at
least one more `por`: it copies the register or, for a constant or zero, clears
the quadword first. A 64-bit use of the result costs another copy. Each of the
14 routines in the table gives at least one 32- or 64-bit register to an MMI
instruction without that `por`, for example `memset` at `0x01EC6320` (`pcpyh`)
and `memcmp` at `0x01EC60E8` (`pcpyud`). The eleven string and memory routines
hold no `por` at all, and each one in the three video routines joins two
registers. The header of the table says so since 23 December 2026; no row
changed.

### Code that only steers the compiler (23 December 2026)

Since this day such code is accepted as a last resort, with a `FAKEMATCH` mark at every site
([working rule 6](../../AGENTS.md#seven-working-rules)). The project owner took the rule from the
sister projects:

| | RAC1 (`b6d2aad4a`) | RAC2 (`7546499e9`) | RAC3 (`081408d8`) |
| --- | --- | --- | --- |
| Rule | `docs/contributing/style.md`, "Allowed hacks" | `AGENTS.md`, "Fakematch exception" | `AGENTS.md`, "Matching rules" |
| Ordinary forms | `do { } while (0)` groups, no-op expressions, dead branches | the same, after the plain forms have failed | the same |
| Register variable, empty barrier | not allowed | not allowed | a last resort |
| Assembly block inside a C function | not allowed; a shared helper instead | not allowed; a shared helper instead | the very last resort |
| Mark | a comment at every site | a comment at every site | a comment, and a row in `config/fakematch.tsv` |
| Counted as | matched C | matched C | matched C |

This project takes the order, the mark and the table of RAC3. It does not take over that RAC3
accepts a whole function as assembly.

**The accepted sources at commit `b6f2c6a2b`.** Every source was read by a program that parses C,
C++ and macros and follows each local variable. It took each doubtful form away and compiled both
texts with the compiler line of the source. A form that changes nothing gets no mark. When the
lost instructions are the operation itself, retail executes it, and it gets none either. The
others are fakematches: 2,342 sites in 1,273 sources and two shared headers, address copies
included. All are ordinary forms; no accepted source holds a register variable, a barrier or an
assembly block outside the helpers and the `multu` primitive of GCC's own `longlong.h`.

| Form | Sites |
| --- | ---: |
| `do { } while (0)` around plain statements | 1,633 |
| the same inside a macro that holds one statement or has one use | 498 |
| a value, test or branch without an instruction of its own in retail, or a `volatile` without a second writer | 211 |

Not marked, with the reason:

- 703 macros that wrap several statements or an `if` and are used more than once in their
  file. RAC1 and RAC2 write their vertex macros that way too.
- 212 macros of public library sources (newlib, GCC), as upstream has them.
- Sums, differences and products with `0.0f`, a store that is written twice, two equal
  branches, a value that nobody reads after retail has computed it: retail executes them.
- Local variables that only reserve frame space. RAC2 leaves them without a mark; RAC1 marks one
  of two equal cases (`src/game/ui/pause.c`, `overlays/shared/pause_menu.c`).
- 59 groups and macros, with 176 address copies, whose removal changes no instruction. They
  steer nothing. 173 of the copies are gone since the same change, with the same objects. Three
  stay, in `LEVEL_15_123550.c`, `LEVEL_07_1F8B68.c` and `LEVEL_16_06C768.cc`, because the object
  changes outside its code.

### Original assembly counted as finished (23 December 2026)

The ByteMatch report had left the units of `config/handwritten_asm.tsv` open. It now
counts them as finished code, as OpenRAC/rac1-decomp, rac2-decomp and rac3-decomp
count theirs. This matches no function in C and changes no gate. Every place here
that gives the percentage also gives the exact C alone.

| | RAC1 (`b6d2aad4a`) | RAC2 (`7546499e9`) | RAC3 (`081408d8`) |
| --- | --- | --- | --- |
| Rule | `docs/game/asm-classification.md`; `docs/contributing/workflow.md`, "Publish" | `AGENTS.md`, "Handwritten assembly"; `matching-blockers.md`, section 52 | `AGENTS.md`, "Rules"; `docs/contributing/LESSONS.md`, "Hand-written assembly" |
| Evidence | an instruction ee-gcc does not emit (system, VU0, multimedia, trapping `addi`, `$at` as a working register), a return slot no compiler leaves empty, or a source file that the library's debug section names | the same bytes, apart from addresses, as a function longer than 16 bytes that RAC1 lists; or such an instruction, with the agreement of a maintainer | VU0 or COP2 code, instructions the compiler never emits, `$at`, hand-made register saves |
| Report | matched code and matched function; a unit can be complete with it | the same | the same |
| Exact C apart | counted by the build audit, not shown in the report | `tools/progress.py --check` names both kinds while they wait for the report | `tools/progress.py` prints one column for each kind |
| Retail assembly in Git | none; the source holds only the name in `ASM_FUNC` | none | none |

This report keeps the assembly in a category of its own, with the table as the
source of its units. Each row pins its bytes with a SHA-256, which `--retail` compares.
The complete units stay at zero as before, because no unit is linked from source.

**Mixed code.** RAC1 and RAC2 list a compiled function as a whole when it holds a
system instruction: `func_0011D4E0` (500 bytes, two `mtc0`) and `func_00119678` (one
`syscall`) in RAC1, `func_0011F170` and `func_0011B8D8` in RAC2. When a reviewed
shared helper covers the operation, the function can be C instead (`CpuSync`,
`CpuEnableInt`: RAC1 `docs/game/conventions.md`, section 5; RAC2 `AGENTS.md`,
"Follow RAC1's source practices", and `src/game/00350190.c`). Any other inline
assembly makes the C a near miss (RAC2 `AGENTS.md`, "No other steering"). None of
their listed functions with a saved register frame holds a multimedia
instruction: measured on the 285 boot and all level functions of RAC1 and on the
408 boot and 41 level functions of RAC2's USA release.

**New rows:** 14 units with 1,676 bytes. The table then had 112 boot units (17,000
bytes) and 2 level shapes (596 bytes). Since the change of the
[alignment words](#alignment-words-behind-accepted-boot-bodies-23-december-2026)
the same day, six of the units are 64 bytes shorter. Six units left the table
because their C is exact ([four](#usa-boot-functions-that-call-the-helpers-of-rac1-rac2-and-rac3-23-december-2026), [two](#usa-boot-functions-accepted-with-the-rule-of-the-fakematch-mark-23-december-2026)); 106 units with 15,808 bytes remain.

| Unit | Bytes | Evidence |
| --- | ---: | --- |
| Behind `_exit`, `_calloc_r`, `func_01ED8BD8`, `_InitSys`, `InitExecPS2`, `Exit`, `kputs`, `InitTLBFunctions` | 264 | 11 system call stubs and the zero words that align them |
| Behind `InitTLB` | 588 | `func_01EDA550` writes the system register Wired; RAC1, RAC2 and RAC3 list the same function. The exit stub behind it calls through `$at` and ends in a system call; RAC3 lists it |
| `iWakeupThread` | 148 | an inline system call; RAC1, RAC2 and RAC3 list the same function |
| `sceSifWriteBackDCache` | 176 | nine `cache` instructions, and a second return behind the slot of the first; RAC1 lists the routine, RAC3 the same bytes |
| `memcpy`, `memmove` | 424 | the routines that RAC1 lists from newlib's `memcpy.S` and `memmove.S`: with one `nop` more in each byte loop they are RAC1's bytes |
| `iGetTimerSystemTime` | 76 | one unscheduled block on fixed registers with an empty return slot, which eight compiler routes all fill; `GetTimerSystemTime` repeats the block; RAC3 lists the same function, and the programs of RAC1 and RAC2 do not hold it |

Control: at commit `c028b8562`, where GCC's `multu` primitive is the only assembly
that accepted sources hold, the 1,644 accepted boot bodies (449,956 bytes) and the
107,552 accepted level placements (35,505,372 bytes) have no system, VU0, `cache`,
`pref` or trapping `addi` instruction, and no packed multimedia instruction but `por`.

**Left open at first,** because this evidence is missing. All of these functions are [C with marks](#usa-boot-functions-accepted-with-the-rule-of-the-fakematch-mark-23-december-2026) since the same day:

- `StartThread` (376 bytes) and `GetTimerSystemTime` (124 bytes) are compiled code
  around one inline block of ordinary instructions. RAC3 has both as C functions
  with the block in assembly (`func_0011FD40`, `func_0012DCB0`). RAC1 and RAC2 do not
  accept that form as C, and they do not list such a function as assembly.
- Settled the same day: `func_01ED1CB0` behind `StartThread` (40 bytes) and `func_01EBDAE8`
  behind `asyncPs2fioLseek` (36 bytes) are compiled handlers with `sync` and `ei`, and both
  are [C now](#usa-boot-functions-that-call-the-helpers-of-rac1-rac2-and-rac3-23-december-2026). RAC2 (`src/game/00350190.c`) and RAC3
  (`func_0011FEB8`) write such handlers in C with the two helpers. The other
  136 bytes behind `asyncPs2fioLseek` are the last words of 17 removed functions. They left the
  counted code later the same day ([measurements](../research/level-function-inventory.md#words-left-of-removed-functions)).
- `radmemset`, `radmemset16`, `radmemcpy`, `func_01EA9860` and `func_01EB2F30`
  (10,624 bytes together) are compiled code around inline
  multimedia instructions (`pcpyld`, `pref`, `plzcw`, `pextlw` and others). No
  accepted C held these, but RAC1 and RAC2 list no compiled function for that
  reason.
- `snNotifyDebugger`, `snAllBreaksOut` and `snAllBreaksIn` (12 bytes each) are an empty
  function behind one `nop`. A `nop` proves nothing, and 12 bytes are too short for
  RAC2's rule of identity.
- Nothing is open behind `VEC_MakeScaleMat`, `VEC_LookAtUpLeft`, `SetMatrix` and
  `snd_PreAllocReverbWorkArea`: only words of removed functions stood there, and
  they left the counted code before.

### Alignment words behind accepted boot bodies (23 December 2026)

The assembler starts every function at a multiple of 8 bytes, so a body of 8n +
4 bytes has a zero word behind it. The report left that word out only when the
label interval ended there or when the body had no symbol. Inside an interval
the zero words behind the other accepted bodies counted as open code.
`tools/boot_zero_padding.py` now measures every run of zero words behind an
accepted body, up to the next code: 301 runs with 1,272 bytes in
[`config/boot/interior_alignment.tsv`](../../config/boot/interior_alignment.tsv).
The body ends with its return and delay slot, so nothing runs into these words.

With the 18 words of removed functions that are proved [since the same
day](../research/level-function-inventory.md#words-left-of-removed-functions),
524 bytes leave the counted code: 380 bytes of alignment words and 144 bytes at
two places of removed functions. No function is matched by this change. 68 open
report units held nothing else and are gone.

### USA level sources and call contracts (26-27 November 2026)

The source updates cover 1,796 additional placements of 104–284 bytes
(340,996 bytes by placement), carried by 1,574 new C sources.
Independent links cover every new placement and every changed accepted caller.
An additional 107 useful unaccepted C attempts were retained with measured differences
and reopening conditions in `nonmatching/levels/`.

Prototype review must distinguish file-scope declarations from calls inside a
function: `scale * func_026D08()` is an arithmetic expression, not a pointer-return
declaration. Correcting that review error releases candidates whose real float
declarations already agree. Where a declaration changes an ignored return from
`void` to `int`, recompile the caller: even an unused result can change register
allocation. `LEVEL_22:0x0D4738` needs an EE-ABI call-type cast to discard
the result while retaining the callee's correct `int` declaration; an ordinary
`(void)` expression still changes two words.

The further prototype reconciliation releases 86 independently exact placements.
The remaining 133 placements were reconciled on 27 November 2026; none of this
set remains held. GNU runtime typedefs with `__attribute__((mode(DF)))` must be
read as double precision, even when their base token is `float`: the integer-to-double
helpers already agree with their callers. The float packer and `__make_fp`
constructor return `float`; treating their result as an integer is incorrect.

The loader forwarding wrappers take a name pointer and six word arguments,
not seven 64-bit arguments. Their callers now declare those word arguments
consistently, and obsolete matching call-type casts are removed. Node wrappers
forward their three live context arguments. Entry-point float parameters are
also forwarded explicitly to the ring search and update helpers. The vector
rotation and its forwarding wrapper return `void`; their callers consume only
the output vectors. Cache lookups return the record index, and string lookups
return a pointer, with an explicit conversion where an existing caller transports
that pointer as an opaque 64-bit value.

All affected reviewed source-role controls change coherently across their family;
the source-role qualification is regenerated from the disc and the corrected C.
Every changed caller and all 133 new placements reproduce their complete retail
bodies, with no added prototype disagreement. Do not change just one member of a
control family or replace a used float/double return contract by an integer
declaration merely because the isolated body is byte-exact.

The 2 December 2026 USA reconstruction adds four bodies at four distinct
placements, for 1,460 compiled bytes. The pinned GNU EE route reproduces the
120-byte Quodrona predicate and the 576-byte multiplayer target selector.
The GNU EE trial route reproduces the 448-byte multiplayer state update and
the 316-byte switcher callback. For the state update, the pinned compiler
differs in eight words starting at byte 8 in the floating-point save order.
The trial route needs no per-source flag change.
[Quodrona predicate](../../src/levels/10_quodrona/LEVEL_10_08C210.c),
[multiplayer target selector](../../src/levels/17_multiplayer_02/LEVEL_17_170938.c),
[multiplayer state update](../../src/levels/16_multiplayer_01/LEVEL_16_139310.c),
[switcher callback](../../src/levels/18_multiplayer_03/LEVEL_18_157EB8.c)

The Quodrona caller and the switcher mode dispatcher now describe the
subrecord and switcher layouts used by their respective bodies. Both
accepted objects kept their pins after the corrections. The switcher
callback ends before one zero alignment word. The pinned reconstruction
reproduces the 21 USA modules with 82,802 body placements and 20,259 named
import sites checked, all exact.
[Quodrona caller](../../src/levels/10_quodrona/LEVEL_10_173718.c),
[switcher mode dispatcher](../../src/levels/18_multiplayer_03/LEVEL_18_158018.c)

Three further class callbacks reproduce 1,212 compiled bytes at three USA
placements. The Kalidon initializer uses the pinned compiler with
`-fno-gcse`, the route measured for the neighboring platform callback.
With the default flags, the same source links 320 bytes against the
308-byte body, with 75 different words starting at byte 20. The packed
class descriptor and the initializer dispatch corroborate its object
argument and consumed success result.
[Kalidon initializer](../../src/levels/03_kalidon/LEVEL_03_1970F0.c),
[neighboring platform callback](../../src/levels/03_kalidon/LEVEL_03_197308.c)

The 376-byte Inside Clank damage callback uses the GNU EE trial route.
Its registered slot consumes six integer-class arguments and floating-point
damage. The 528-byte multiplayer proxy update uses the pinned route and
records the selected marker through its two-player search. The related
single-player helper only tests the current point. The complete pinned
reconstruction verifies 82,805 placements in all 21 USA modules and
20,259 named import sites, with zero differences.
[Inside Clank damage callback](../../src/levels/09_inside_clank/LEVEL_09_15EAB8.c),
[multiplayer proxy update](../../src/levels/16_multiplayer_01/LEVEL_16_138C98.c),
[single-player helper](../../src/levels/01_pokitaru/LEVEL_01_15D2C0.c)

The Giant Clank camera rig stores three double components per position and
converts the current position and its delta through the same helper as the
accepted reset. Its contact query and notification loop share the callback
table layout. The query updates the caller's point, normal and range. The
notification loop forwards the live floating-point range to the collector and
predicate before delivering the label and argument.
[Camera rig](../../src/levels/15_giant_clank_metalis/LEVEL_15_133040.c),
[contact query](../../src/levels/15_giant_clank_metalis/LEVEL_15_1339B8.c),
[notification loop](../../src/levels/15_giant_clank_metalis/LEVEL_15_133AC8.c)

The Bomber, Lancer, Maxi and Mini grid initializers trace to separate original
class files and clone their respective state layouts. The group record producer
stores the object pointer at offset 8. The initializer dispatcher loads the
object and state as arguments and discards the return register. The accepted
dispatcher, Corvette initializer and camera reset retain their pinned objects
after the declaration corrections.
[Group initializer dispatch](../../src/levels/15_giant_clank_metalis/LEVEL_15_0F5650.c),
[camera reset](../../src/levels/15_giant_clank_metalis/LEVEL_15_1324A0.c),
[Corvette initializer](../../src/levels/15_giant_clank_metalis/MOBYS/GCS_WaveCorvetteGrid/GCS_WaveCorvetteGrid/LEVEL_15_138B80.c)

The full pinned reconstruction reproduces all 21 USA modules. The seven
distinct bodies cover 14 placements and 3,344 unique compiled bytes.
The complete comparison checks 82,819 body placements and 20,267 named
import sites with zero differences.

The 2 December 2026 object callbacks cover eight distinct bodies and ten
USA placements, totaling 4,020 unique compiled bytes. The Pokitaru Help
Manager, Ryllus column, Medical Outpost platform and Challax controller
use the object initializer slots in their relocated descriptors. Their
factories consume the success result. The source preserves the order of
reference fixups and the original failure paths.
[Help Manager](../../src/levels/01_pokitaru/LEVEL_01_18AD90.c),
[column](../../src/levels/02_ryllus/LEVEL_02_1A0928.c),
[platform](../../src/levels/05_medical_outpost/LEVEL_05_188988.c),
[controller](../../src/levels/06_challax/LEVEL_06_17C570.c)

The Ryllus event dispatcher supplies a live floating-point damage
argument after the six integer-class arguments. The default compiler
differs in 17 entry words. The Kalidon update receives one object
pointer, and the accepted audio helper corroborates its mixed-bank
arguments. The default differs in three entry save words. The division-
padding GNU EE route reproduces each complete body, including both named
sine calls in the Kalidon update.
[Ryllus event](../../src/levels/02_ryllus/LEVEL_02_1B3B08.c),
[Kalidon update](../../src/levels/03_kalidon/LEVEL_03_194EB8.c)

Two distinct Giant Clank state-entry slots cover the alternate launch
and the heading update. The launch indexes the preset table through a
fixed divisor of three. The unchanged source differs in 102 words from
byte 48 with the default flags. It links exactly at both placements with
the established `-mno-check-zero-division` option used by the queue
helpers. The heading entry retains all five named import sites in both
modules.
[Alternate launch](../../src/levels/15_giant_clank_metalis/LEVEL_15_107C20.c),
[heading entry](../../src/levels/15_giant_clank_metalis/LEVEL_15_10BB20.c)

The full pinned reconstruction reproduces all 21 USA modules.
The complete comparison checks 82,829 body placements and
20,281 named import sites with zero differences.

Seven sources cover 52 USA placements and 2,156 unique compiled bytes.
The two Metalis actor updates share their sources with Dayni Moon. Their
location-specific calls are resolved through independent accepted helper
placements. The multiplayer options callback uses two data roles confirmed
by accepted controls before the packed HI16/LO16 references are applied.
The linker checks each recorded call or data reference and keeps the
named-import checks in force.
[Actor floor update](../../src/levels/shared/LEVEL_04_16F990.c),
[predictive sweep](../../src/levels/shared/LEVEL_04_1DD8C0.c),
[options callback](../../src/levels/shared/LEVEL_16_125030.c)

The two ray projection wrappers use the same slab test at twenty placements
each. An independent accepted caller identifies the slab-test entry at each
placement. Its call consumes eight pointer arguments and a live floating-point
distance. Passing that distance explicitly in the twenty accepted callers
keeps their compiled objects unchanged. The second wrapper scales the box
extents before the call.
[Ray projection](../../src/levels/shared/LEVEL_01_11BFC8.c),
[projection with scaled extents](../../src/levels/shared/LEVEL_01_11C068.c),
[accepted caller](../../src/levels/01_pokitaru/LEVEL_01_11C280.c)

The 348-byte Ryllus contact callback uses the verified positional-sound
preset pointer and voice-handle contract. The accepted positional-sound
helper and preset fallback retain their pinned objects after updating
their declarations. The 868-byte Giant Clank contact body uses the
compact transform and its callers inspect the low byte of the result.
The unchanged source links 844 bytes under the default and GNU EE trial
routes. The established division-padding route reproduces the complete body at both placements,
including the two named square-root calls in each placement.
[Ryllus callback](../../src/levels/02_ryllus/LEVEL_02_0380B8.c),
[positional-sound helper](../../src/levels/02_ryllus/LEVEL_02_0872A0.c),
[Giant Clank contact](../../src/levels/15_giant_clank_metalis/LEVEL_15_0D7930.c)

The full pinned reconstruction reproduces all 21 USA modules.
The complete comparison checks 82,881 body placements and
20,285 named import sites with zero differences.

The Pokitaru vector update projects a direction off the actor axis.
It keeps the previous components below the original squared-length
threshold and preserves the fourth element during normalization.
Twenty independently linked placements use the same four-float
constant and check the named square-root call. The measured GNU EE
division-padding and block-move profile reproduces the 344-byte body.
[Vector update](../../src/levels/shared/LEVEL_01_03B210.c)

The multiplayer callback advances the attack counter and delivers the
contact event once. It consumes the target supplied by the existing
state selectors and uses the measured cone and animation interfaces.
The receiver slot agrees with the independently reviewed event ABI.
The pinned route reproduces all 304 bytes at the corroborated placement.
[Attack callback](../../src/levels/16_multiplayer_01/LEVEL_16_1390C8.c),
[state selector](../../src/levels/16_multiplayer_01/LEVEL_16_139310.c)

Three shorter routines use independently called, closed ranges. In Ryllus,
the angle-record wrapper passes the caller's leading matrix and the static
three-component point through the accepted transform and record helpers.
Updating the accepted caller's declaration keeps its object pinned. The other
Ryllus routine initializes distinct motion and runtime records, using the
same direction constant that the accepted vector controls identify. In
Challax, three callers supply the two effect fields to the accepted setter.
[Angle-record wrapper](../../src/levels/02_ryllus/LEVEL_02_0EEFF8.c),
[motion initialization](../../src/levels/02_ryllus/LEVEL_02_15F968.c),
[effect update](../../src/levels/06_challax/LEVEL_06_1827A0.c)

The full pinned reconstruction reproduces all 21 USA modules.
The complete comparison checks 82,905 body placements and
20,305 named import sites with zero differences.

The reviewed scene routines have separate entries and corroborated
callers across six USA modules. The Challax turret update walks its
eight-entry list and preserves the two distance thresholds. The Ryllus
crate routine checks the absent-handle value before updating the
16-bit part flags. The Dayni Moon matrix-state callback checks all
three named imports at their original call sites.
[Turret update](../../src/levels/06_challax/LEVEL_06_181FA0.c),
[crate flags](../../src/levels/02_ryllus/LEVEL_02_1BEC38.c),
[matrix-state callback](../../src/levels/08_dayni_moon/LEVEL_08_1B3100.c)

The linked-record transform receives the node and matrix from the
accepted forwarding chain. Its point and direction helpers use the
full matrix and the three leading rows respectively. Four accepted
Pokitaru callers now describe the object supplied to the state
selector. All six accepted objects keep their pins.
[Record transform](../../src/levels/08_dayni_moon/LEVEL_08_0F5B40.c),
[state selector](../../src/levels/01_pokitaru/LEVEL_01_15C960.c)

The TubeController slot at offset 0x30 receives the class record from
the accepted loader. The Medical Outpost callback changes six model
colors and two part colors before the accepted teardown. With unchanged
C, the default assembler links 228 bytes against the 220-byte body,
with 30 different words starting at byte 104. The existing mfc1 route
reproduces its move and loop layout.
[TubeController callback](../../src/levels/10_quodrona/LEVEL_10_1CA230.c),
[opacity callback](../../src/levels/05_medical_outpost/LEVEL_05_18CC60.c)

The full pinned reconstruction reproduces all 21 USA modules.
The complete comparison checks 82,912 body placements and
20,308 named import sites with zero differences.

Seven multiplayer class descriptors independently register an update at
slot 0x50. The pinned USA module catalogue contains one corresponding
registration for each of CrabMP, TMRobotTorsoB, RobotHeadMP, SumoNinjaMP,
ElectroSoldierMP, ShockSoldierMP, and MonsterRamMP. Each body walks
128-byte group records, checks flag bit zero, and passes a class-specific
linked draw object and zero-extended entry index to its local helper.
The object and index fields differ by class.

[CrabMP](../../src/levels/16_multiplayer_01/LEVEL_16_139C00.c),
[TMRobotTorsoB](../../src/levels/16_multiplayer_01/LEVEL_16_157510.c),
[RobotHeadMP](../../src/levels/16_multiplayer_01/LEVEL_16_1707F8.c),
[SumoNinjaMP](../../src/levels/17_multiplayer_02/LEVEL_17_170720.c),
[ElectroSoldierMP](../../src/levels/18_multiplayer_03/LEVEL_18_145B90.c),
[ShockSoldierMP](../../src/levels/18_multiplayer_03/LEVEL_18_17ABD0.c),
[MonsterRamMP](../../src/levels/19_multiplayer_04/LEVEL_19_1565F8.c)

The helpers update flags and alpha in the selected draw entry. Two
accepted callers now describe the linked value as a draw-object pointer.
Their complete object hashes and independent links remain identical.
[Multiplayer 01 caller](../../src/levels/16_multiplayer_01/LEVEL_16_171F30.c),
[Multiplayer 03 caller](../../src/levels/18_multiplayer_03/LEVEL_18_1750B8.c)

The separate Dayni Moon MonsterRam descriptor supplies the guarded amount
callback at slot 0x54. It returns zero for the suppressed state and
otherwise forwards the calculated integer amount. Two accepted callers
now express the return type and preserve their object hashes.
[MonsterRam amount callback](../../src/levels/08_dayni_moon/LEVEL_08_1C2758.c),
[amount wrapper](../../src/levels/08_dayni_moon/LEVEL_08_21D900.c)

The related Giant Clank helpers have identical retail ranges in LEVEL_15
and LEVEL_21. Three initialize or attach ring entries from presets or
targets. The handler allocator installs the independently observed
kind-3 update, and the render-state helper captures the first back-buffer
word. The transform callback forwards three matrix addresses and scales
only the leading basis. A fade helper writes two weights using the existing
GNU division-padding profile. The particle helper uses the same count
and pointer results as the accepted emitter.

[Ring preset](../../src/levels/15_giant_clank_metalis/LEVEL_15_0FD100.c),
[ring range](../../src/levels/15_giant_clank_metalis/LEVEL_15_0FD520.c),
[ring target](../../src/levels/15_giant_clank_metalis/LEVEL_15_0FDC68.c),
[handler](../../src/levels/15_giant_clank_metalis/MOBYS/GCS/GCS/LEVEL_15_0F6040.c),
[back buffer](../../src/levels/15_giant_clank_metalis/LEVEL_15_0F78B8.c),
[transform](../../src/levels/15_giant_clank_metalis/LEVEL_15_103498.c),
[fade weights](../../src/levels/15_giant_clank_metalis/LEVEL_15_128A48.c),
[particle emitter](../../src/levels/15_giant_clank_metalis/LEVEL_15_123FA0.c)

The full pinned reconstruction reproduces all 21 USA modules.
The complete comparison checks 82,936 body placements and
20,308 named import sites with zero differences.

The actor helpers reproduce their complete USA ranges and preserve the
roles observed in the calling programs. The owner predicate tests six
signed class values. The trail reader copies three consecutive floats.
The state initializer clears both fixed-length tables, and its three
accepted callers explicitly provide the live object.

[Owner predicate](../../src/levels/shared/LEVEL_01_194440.c),
[trail position](../../src/levels/shared/LEVEL_01_1D5FF0.c),
[state table reset](../../src/levels/shared/LEVEL_04_1B2148.c)

The expiry helper reads the actor's own state pointer. Twelve accepted
countdown callers use its single object parameter and keep their pinned
objects. The sound helper stops the positional handle with the same
named import at 17 placements, then clears the handle. Two Quodrona
callers now describe the matching pointer type with identical objects.

[Actor expiry](../../src/levels/shared/LEVEL_01_13C060.c),
[positional sound cleanup](../../src/levels/shared/LEVEL_01_130058.c)

The remaining helpers read the visit flag, propagate an entry flag,
test the actor-state range and select a draw color from the class
identifier. Their caller contexts and complete returning boundaries
agree at the listed placements.

[Visit flag](../../src/levels/shared/LEVEL_01_07A7B8.c),
[entry flags](../../src/levels/shared/LEVEL_01_174B98.c),
[actor-state predicate](../../src/levels/shared/LEVEL_04_1C5EB8.c),
[class draw color](../../src/levels/shared/LEVEL_04_1D74E0.c)

The shared record query masks a single byte at offset 0x8c0. It links
at all 21 USA placements using independently accepted references to
the same local data role. The wider mask parameter moved its low
relocation from byte eight to byte four with the same compiler. The
unsigned-byte parameter retains the retail relocation sites.

All 301 old caller objects and their independent links are unchanged.
Twenty threshold callers now make the unsigned comparisons explicit
in the constants. The original comparisons differed in three words
from byte 20 when compiled with signed constants.

[Record byte query](../../src/levels/shared/FRONTEND_0032C0.c),
[unsigned comparisons](../../src/levels/01_pokitaru/LEVEL_01_027B50.c)

The Kalidon record selector uses two adjacent four-slot banks. Both
callers check that the slot is below four. One supplies the slot byte,
and the other supplies its loop index. The emitted body matches with
an integer bank selector received from the byte field.

[Kalidon record selector](../../src/levels/03_kalidon/LEVEL_03_193920.c)

The full pinned reconstruction reproduces all 21 USA modules.
The complete comparison checks 83,063 body placements and
20,331 named import sites with zero differences.

Three state predicates use compiler-generated jump tables. Packed HI16/LO16
relocations identify the single owned table for each placement, and
each packed case target stays inside its validated function. The same
object supplies both the text and the table. The pinned compiler and
SN linker reproduce the 35 predicate placements and 6,688 linked
table bytes. Only the 220 unique compiled function bytes count as C code.

A panel-slot predicate and the FRONTEND startup mode dispatcher extend this
check to 21 placements and 860 additional table bytes. Both tables have a
single owner and all packed case pointers stay within their function.
The dispatcher returns the saved mode result, which its original caller
discards. Correcting the caller's declaration preserves its accepted object
hash. The complete USA gate compares all 21 modules and their named import
calls. The two new bodies contribute 668 unique C bytes.

The full pinned reconstruction reproduces all 21 USA modules.
The complete comparison checks 83,098 body placements and
20,331 named import sites with zero differences.

The USA class initialization and removal callbacks cover six distinct
registered roles. BoltController resets its resource state. ClankRamTorso,
EnemySawTorso and ClankSpikeTorso call their own resource setup routines and
the shared torso initializer in the original order. BlitzGunShot releases
its initialized particle record, and CrossbowGun clears its linked object's
field through the accepted setter.

The reviewed registration slots establish 48 placements. The isolated links
check the packed callback pointers, the called C functions and the original
named imports. The six C definitions cover 216 distinct compiled bytes.

The full pinned reconstruction reproduces all 21 USA modules.
The complete comparison checks 83,146 body placements and
20,331 named import sites with zero differences.

Boundary and source-method cases remain separate:

- `LEVEL_01:0x096BE0` was measured at 124 compiled bytes against a 116-byte
  inventory entry. On 27 November 2026, independent flow review established
  the complete `[0x096BE0, 0x096C5C)` loop: four internal mismatch branches
  reach its trailing back edge and delay slot. A fresh, unforced Ghidra function
  recovers all 124 bytes. The module has a direct call to its entry, no observed
  external direct or relocated entry into its interior/tail, and a separate
  called function at `0x096C60`. The intervening four zero alignment bytes are
  excluded. The unchanged retained C reproduces all 124 bytes; the old
  116-byte prefix was not a complete function. Static scans do not establish
  the absence of every possible computed indirect entry. The body is accepted
  in [`LEVEL_01_096BE0`](../../src/levels/01_pokitaru/ENGINE/par/LEVEL_01_096BE0.c).
  Since 22 December 2026 its thirteen other USA copies are accepted too, at
  124 bytes and with the same boundary evidence, for example
  [`LEVEL_02_09D2B0`](../../src/levels/02_ryllus/ENGINE/par/LEVEL_02_09D2B0.c).
- `LEVEL_16:0x1167A0` produces 280 bytes for a 276-byte body. The extra alignment
  word is not accepted by widening the body. The qualified per-source
  `-malign-functions=2` option resolves the separate 252-byte
  `LEVEL_01:0x049A88` case, but does not resolve this one.
- The ordinary C attempts at `LEVEL_10:0x176738` and `LEVEL_01:0x059840`, with
  unused frame arrays removed, differ by 8 and 16 words respectively. Recover
  the original frame ownership instead of adding artificial storage.
- The ordinary typed byte-loop endpoint at `LEVEL_03:0x18C090` differs by
  11 words, first at byte 40 (0x28). Reusing an unrelated float pointer only to alter
  alias analysis is retained privately for source-method review, not credited.
  On 21 December 2026, passing the position array to inline subtraction and dot
  product helpers reproduces the body without that reuse.

### Context-assisted structural search (27 November 2026)

The improved shared [OpenRAC permuter](https://github.com/OpenRAC/OpenRAC/pull/1002)
enumerates applicable C transformations and stops when their sites are exhausted.
The [backend guide](permuter.md) describes its bounds and acceptance limits.
A measured use on twenty new USA level bodies produced two exact sources
under the existing `pinned` / `gnu-ee-trial` route, without changing compiler flags.
Full-program qualification passed across all 21 pinned USA modules, including
both additions and their corrected callers.

- `LEVEL_02:0x0CA3B8` (180 bytes) needs the flag word as the second argument
  of `0BFFB8` and the loaded field as the second argument of `13A420`.
  Restoring those values and the accepted local return contracts makes the C
  exact without a permutation. Its complete boundary is unchanged.
- `LEVEL_16:0x022C28` (48 bytes) forwards its live column argument to the
  accepted `0220C8(unsigned int, int)` getter. That correction leaves six
  differing words; a returning-branch guard makes it exact. Eight accepted
  callers also need the same `int(unsigned int, int)` declaration, including
  explicit forwarding in `021F10` and address/word conversions in `022238`.
  Their corrected objects remain identical to the eight original object pins.
  This reconciles the getter contract; unrelated historical declarations in
  these callers remain outside this change.
  The reviewed `getter(mode, field) > 1` proxy family also includes controls in
  levels 17–20. Their getter declarations must change coherently with the level
  16 control, even though signedness alone changes none of their object bytes.
  Regenerating the pinned source-role audit from the disc preserves all 3,385
  reviewed placements and updates only this family's normalized C identity.
  Four other multiplayer getters have the same shape, but different local
  callees and separate inconsistent callers. They remain uncredited: the
  current resolver cannot reuse the literal `func_0220C8` binding there.
- Retained sound callers need eight general-purpose arguments, four float
  arguments and the accepted `Voice **` handle slot. The mixed event helper
  uses `(Obj *, unsigned int, float, int, int, float)`, with the integer values
  zero then one. Correct declarations alone do not resolve their scheduling
  differences. The earlier review kept the flags of `LEVEL_01:0x031268` as
  64-bit `unsigned long`. On 21 December 2026 the body matched at its five
  USA placements, and only when the call passes the flags as 32 bits. The
  accepted callee at `LEVEL_01:0x02FFC0` links to the same bytes with either
  width, so its definition does not decide the question.
- The retained `LEVEL_02:0x1156C8` path hash needs separate lookahead and main
  cursors. The main cursor resumes at its old position plus one even after
  scanning separators. The first recovered C was 220 of 200 bytes, with 53
  differing words; [`LEVEL_02_1156C8`](../../src/levels/02_ryllus/LEVEL_02_1156C8.c)
  is accepted since 22 December 2026. Host checks cover 97,657 finite inputs at
  each of `-O0` and `-O2`; they do not establish EE-runtime correctness or a
  byte match. Preserve this control flow before revisiting register lifetimes.

The twenty-source search compiled 57 distinct normalized C inputs within three
per body; all searches terminated with receipts. One exact required both Ghidra
context and a real structural mutation. The other eighteen remain nonmatching,
with nine contextually improved attempts retained in `nonmatching/levels/`.
Constructor normalization can change code generation, so compare the actual
compiled C rather than treating an older source comment as a fresh baseline.
The earlier twenty-source evaluation used a different corpus and does not
provide a controlled performance comparison.

Before the complete-program gate, check the affected source-role controls as a
family, not just the changed function's callers. The family checker includes
declarations in its C identity: a caller can keep its exact object and still
invalidate that evidence if only one member is retyped. Reconcile and measure
the complete control set, regenerate its evidence, then freeze the sources and
placement/source tables for the program build.

For the USA window layout, separating the packed table check from the text
comparison narrowed the search to the startup guard and the two bounds
passes. Initializing the fit result after the optional draw and restoring the
order of independent state assignments resolves the final text differences.
The same C implementation covers twenty level placements and a frontend
placement with its own setup call. Independent accepted callers establish
the graphics call roles, and accepted window-state references establish the
data bindings. The isolated pinned links reproduce the 984-byte body and all
seven packed case targets at each placement.
[Shared implementation](../../src/levels/shared/window_layout.h),
[level bindings](../../src/levels/shared/LEVEL_01_0D6FF0.c),
[frontend bindings](../../src/levels/frontend/FRONTEND_014180.c).

### Retained USA boot heap, timing and file helpers (30 November 2026)

[PR #324](https://github.com/OpenRAC/rac5-sm-decomp/pull/324) retains eleven
sources or source annotations in `nonmatching/boot/`. Independent SN links
with the hash-pinned tools reproduce five complete candidate bodies:
`PS2HEAP_Init__Fv` (184 bytes), `sceKernelGetSystemTimeWide__Fv` (136),
`func_1E863A8` (56), `ps2fioOpenPartition` (208) and `ps2fioVerifyDir` (212).
The first three use the default pinned GNU chain, `-O2 -G0`; the last two use
`prodg2953 -O2 -G0` and the pinned GNU assembler. The accepted `ps2fioClose`
control also reproduces all 124 bytes under the same ProDG route. Function
symbols supply their measured bounds; absolute linker aliases do not replace
the compiled definitions. These 796 locally exact bytes remain unaccepted:
the PR changes no route, witness record, accepted source or progress claim.

The pinned replay retains the following nonmatches (compiled/reference bytes,
equal reference positions, first difference): `RENDEREFFECT_Init` 588/588,
415, +0x20; `SYSTEM_BuildUploadVecs` 168/184, 30, +0;
`dlib_displist_add_call` 44/60, 7, +2; `ps2fioRemoveDir` 236/236, 198, +0x88;
`ps2fioCopyFile` 372/380, 246, +8. The last result is the actual compiled
function size under the pinned GNU assembler; it supersedes the earlier
380-byte unqualified measurement for that route. Packet cases still need a
natural computed 128-bit header; the render loop needs its observed invariant
motion, and the file cases need their original result/register lifetimes.
The retained headers describe the next hypotheses. The `LOAD_CHARACTER`
change only records the observed loop-pass/CSE diagnosis; its C is unchanged.
Complete-program integration, boundary/type review and explicit promotion
remain separate work. No complete boot reconstruction was rerun for this
retention-only change; the qualified accepted boot inputs are unchanged.

### Shared USA dictionary and ship-exhaust bodies (3 December 2026)

The [TJZIP dictionary decoder](../../src/levels/shared/TJZIP_ParseDictionaryCode__FPPUcT0PUi.c) uses the pinned GNU route.
The twenty accepted raw-data decoders identify the callback, its cursor and
the signature table in their own modules. The callback returns a pointer in
both decoders. Recompiling the raw-data controls with that declaration
preserves their original object hashes.

The [ship-exhaust update](../../src/levels/shared/RatchetShipExhaust_EmitParticles__FiUiP31RatchetShipExhaust_JointStorageT2f.c) uses the pinned GNU EE trial
route. Its eight level placements preserve the named `sqrtf` and `memset`
imports and call the accepted emission overload in each module. The overload
declarations agree on the joint layout and the existing objects retain their
hashes. Each shared source also links into the pinned USA boot.

### Shared USA render-target update (3 December 2026)

The [render-target update](../../src/levels/shared/VRAM_RenderTo__FP12RenderTargetUi.c) uses the pinned GNU route for
the USA boot and all twenty-one REL modules. Each local call has an
independent accepted callee or caller. The drawing helper is identified
from an accepted caller in each module. The repeated scissor stub follows
the last texture-coordinate routine in each module, `TexScale` in the front
end and `TexOffset` in the numbered levels. The pinned objects are unchanged
after aligning the control declarations. The named display-list imports
retain their original symbols and offsets, including the `db_dlist` field
at offset `0x54`.

### Shared USA record allocation and cleanup (3 December 2026)

The [allocator](../../src/levels/shared/MOBYS/GrindrailBomb/GrindrailBomb/LEVEL_03_177C60.c) and [cleanup](../../src/levels/shared/LEVEL_03_178300.c) link at seven
placements each under the pinned GNU route. The allocator's parameter and
record layout agree with its accepted setup caller. The cleanup indexes the
table entries only when the count permits it. The table's entry pointer is
loaded after the empty-count branch, as in retail.

An independently accepted setup routine in each module references the list
header eight bytes after the record pointer. The data resolver checks that
displacement and both compiled anchor references, alongside the original
packed HI16/LO16 references to the record pointer.

### Division padding in the USA record consumer (3 December 2026)

The [record consumer](../../src/levels/shared/LEVEL_03_177A98.c) uses the division-only GNU route at
all seven of its 384-byte placements. The baseline GNU trial omits two
padding words before its reciprocal. The broader divider route additionally
pads both square roots and yields 400 bytes. The division-only route matches
all seven bodies while preserving the named `sqrtf` calls, independently
reviewed local calls and the record pointer derived from accepted setup code.

The [movement-history update](../../src/levels/shared/LEVEL_01_03EEE0.c) also retains an
unpadded square root following a padded division. The new route reproduces
all twenty 244-byte bodies. The already accepted timing controls identify
the per-module frame-time value, and the packed import retains the named
`sqrtf` fallback.

### Shared USA surface response (3 December 2026)

The [surface response](../../src/levels/shared/surface_response.h) has one
C implementation for two observed object layouts. The motion pointer is at
`0x54` in [fourteen placements](../../src/levels/shared/LEVEL_01_19C1F8.c)
and at `0x58` in [two placements](../../src/levels/shared/LEVEL_04_170180.c).
Accepted callers establish the four input arguments and use the returned
integer. Both wrappers pin the implementation header and have their own
compiled object pins. The division-only GNU profile matches all sixteen
916-byte bodies while preserving the named `rand` and `sqrtf` imports.

### Medical Outpost object initialization (3 December 2026)

The [initializer](../../src/levels/05_medical_outpost/LEVEL_05_18B168.c) has a 432-byte body under the measured
division-only GNU route. It clears the flags after the owner test and keeps
the displacement base live across the speed update, with the X component
loaded directly from the object. A relocated callback-table entry identifies
its start. The neighboring accepted callbacks corroborate the settings
pointer, list links and nested state fields. Its named `rand` and `sqrtf`
imports are preserved.

### USA particle cache initialization

The [shared initializer](../../src/levels/shared/LEVEL_01_1AE6F8.c) stores three integer
indices returned by the particle record cache. The last result slot is one
word before the first result slot at every reviewed placement. Accepted
readers and return paths establish the storage types and the local bindings.
The readers convert the indices explicitly when passing them through
existing pointer-typed declarations. All 35 retyped wrappers and 24 index
readers preserve their object pins. Pinned GNU EE and SN ld reproduce the
144-byte initializer at all twelve USA placements.

### USA sound-test and bounded-scan source checks (14 December 2026)

Isolated SN links against SCUS_976.15, based on master `0ceb048f0`. The
following bodies remain in `nonmatching/` pending review (the first two are
accepted since 22 December 2026). These checks
cover individual linked bodies, including the names at imported call
sites. They do not promote sources or change the published totals.

- [Sound-test matrix update](../../src/levels/01_pokitaru/LEVEL_01_02CEF8.c) (accepted 22 December 2026).
  Declaring the two-variant row table read-only lets pinned GNU EE keep
  the second coordinate load after both stores. The linked body improves
  from 11 different words to an exact 564 bytes in each of twenty levels.
  The sibling menu-open source also reproduced its accepted object hash
  with the read-only declaration at LEVEL_01. Review the table type across
  the other readers before promotion.
- [Sound-test frame update](../../src/levels/01_pokitaru/LEVEL_01_02C330.c) (accepted 22 December 2026).
  Reload the unsigned frame from the menu, compare the converted frame
  first, use a post-tested loop over the 32 active slots, and keep the
  adjusted owner local to the pre-transition path. Read the preview
  pointer through a read-only slot parameter, preserving the scalar
  declaration used by the initializer. With GNU as, `pinned` leaves four
  prologue differences while `gnu-ee-trial` pads the short loop.
  `gnu-ee-trial-divpad` reproduces all 892 bytes at each of twenty sites.
  All 80 named import calls agree. The two sound-test bodies still need
  reviewed bindings in the shared-placement tables. The isolated probes
  used corresponding controls and relative offsets, including inferred
  callees that require independent review. Settled on 22 December 2026: each
  of the twenty modules has its own source for both bodies, with its own
  local names and call declarations, so no shared-placement binding is
  needed. The frame update does not need the read-only row table; the matrix
  update keeps it.
- [Seven-entry scan](../../src/levels/02_ryllus/LEVEL_02_1D9570.c) (accepted 22 December 2026). Pinned
  GNU EE with GNU as emits 96 bytes instead of 80 when the bounded loop
  advances the byte cursor before breaking on a non-null result. The
  single Ryllus placement links exactly. Review the structure fields
  against callers before accepting the source.

### USA sound-test initialization

The [shared initializer](../../src/levels/shared/LEVEL_01_02D130.c) stores two resource-cache
indices and resolves two sound asset IDs. Accepted readers and return
paths establish the integer and sound-pointer types. The same result slots
and independently checked nearby state preserve their offsets in each level.
The sound lookup returns a sound pointer. Callers that hold that pointer in
an integer slot explicitly convert it after the lookup when instruction
scheduling requires a separate source statement. All 681 corrected sources
preserve their accepted objects. Pinned GNU EE and SN ld reproduce the full
148-byte body at all twenty USA placements.

### USA effect record initialization

The [initializer](../../src/levels/shared/LEVEL_01_17D708.c) feeds the local texture IDs into
the effect records. Its twelve full bodies link exactly with pinned GNU EE
and SN ld. The envelopes have identical unrelocated code in these modules,
and accepted callers independently establish each local call target.
Numbered level callers also establish a nearby anchor for the state
records, whose displacements agree at every placement. The texture
helper accepts the observed packed word without changing its object.

The earlier position-copy and effect-wrapper C trials retained their recovered call
types and the four remaining instruction differences in each body.
[Position copy](../../src/levels/05_medical_outpost/LEVEL_05_17E828.c),
[effect wrapper](../../src/levels/10_quodrona/LEVEL_10_1E0320.c).

### USA effect color envelope

Writing each base channel beside its delta reproduces the register
lifetimes and store order of the 612-byte effect envelope on the pinned GNU EE
division-padding route. The body contains no relocations. The twenty complete
level placements have identical retail code and link exactly. The pointer
declarations at the 32 corrected callers preserve all existing object pins.
[Shared color envelope](../../src/levels/shared/LEVEL_01_0FDE28.c).

### USA extent projection

Computing the partial X projection before loading the remaining basis
components reproduces the original ordering of the float operations.
The pinned GNU EE compiler and SN ld reproduce all fourteen complete
160-byte placements. The code has no relocations and the recorded direct
calls independently establish the entries.
[Shared extent projection](../../src/levels/shared/LEVEL_01_11B348.c).

### USA segment endpoints and matrix translation

The segment endpoint routine reproduces all thirteen 184-byte placements
when the final positive scaled component uses separate local operands.
The matrix translation reproduces all twenty 196-byte placements when the
three translated components are computed before the basis is copied and the
homogeneous zero stores follow the measured order. The pinned GNU EE
compiler and SN linker reproduce the complete bodies with no relocations.
Direct calls establish the entries for both routines.
[Segment endpoints](../../src/levels/shared/LEVEL_01_141690.c) and
[matrix translation](../../src/levels/shared/LEVEL_01_128A88.c).

### USA word test and guarded store placements

The existing word test at object offset 0x5C0 now covers all twenty
verified placements. Three guarded stores of zero or one reproduce the
two packed address sites for their destination word. The 36 callers
with corrected declarations recompile to the same complete object bytes.
These are additional placements of shapes already represented in USA.
[Word test](../../src/levels/shared/LEVEL_02_03EB90.c) and
[guarded store](../../src/levels/15_giant_clank_metalis/LEVEL_15_0AA950.c).

### Boot placements of three matched USA level routines

The camera pre-update loop, quaternion conversion with the MATRIX4 stride,
and WAD signature lookup keep the previously reviewed boot witnesses
released for maintainer review by Linkinito. Their return boundaries,
direct entries and relevant call contracts agree with the USA boot. The
quaternion and WAD entries end before separately owned initializer code.
The pinned complete ELF rebuild verifies the three unchanged C objects at
their boot addresses. The same roles already have accepted level coverage,
so these placements add boot coverage without a second identity.

### USA multiplayer frame dispatcher

The pinned GNU EE compiler and SN ld reproduce 116 bytes in each of the
five USA multiplayer modules. [The shared dispatcher](../../src/levels/shared/multiplayer_frame.h)
keeps the three guards, the first call's float input and the six subsequent
updates in the same order. The small module sources name their own data
and function addresses. The packed relocation sites, direct entries and
fifteen accepted caller declarations were checked for the five placements.

### USA callback registration relay

The pinned GNU EE compiler and SN ld reproduce all 72 bytes at the
thirteen pointer-table entries. [The shared relay](../../src/levels/shared/registered_update.h) registers
the local callback with key 1 and preserves the object pointer and original
float argument across that call. The accepted registration functions corroborate
the callback prototype. Each module names its own callback and next update routine.
The latter's LEVEL_19 body has a different extent, so its entry and arguments
were checked independently of the other twelve modules.

### USA Metalis settings coefficients

The existing GNU EE division load-feed profile reproduces the complete
152-byte body in LEVEL_15 and LEVEL_21. The two reciprocal calculations and
the product and difference stores retain their original order. The caller
declarations, direct entries and relocation-free bodies were checked
before promotion. [The shared settings helper](../../src/levels/15_giant_clank_metalis/LEVEL_15_1203D8.c).

### USA Metalis forward vector and basis update

The [shared helper](../../src/levels/15_giant_clank_metalis/LEVEL_15_104A40.c) smooths the forward vector, then refreshes
the right and up vectors. Both USA Metalis placements reproduce their complete
120-byte bodies. The source uses the typed vector fields and the accepted
smoothing and basis-building callees. The accepted callers pass the object
pointer through the same interface. The compiler trace puts the static
reference-vector address and the other outgoing arguments in the same ready
list. The opted-in compiler preserves their dependencies and prefers the
static address when their scheduling priorities tie.

### Particle cleanup callbacks in the USA class registries

The class registry establishes the callback entries for
[AgentsRocket](../../src/levels/01_pokitaru/LEVEL_01_141FB0.c),
[Dart](../../src/levels/02_ryllus/LEVEL_02_17A808.c) and
[Flamethrower](../../src/levels/01_pokitaru/LEVEL_01_1724C8.c).
Each entry has an independent function boundary, closed control flow and
no external transfer into its interior. A search of the pinned modules
found 12, one and 16 placements respectively, with no USA boot counterpart.
All 29 link exactly with the pinned compiler and assembler, using the
measured module-local active-particle record and particle destructor.

The accepted five-slot cleanup at
[`LEVEL_01:0x1413E8`](../../src/levels/01_pokitaru/LEVEL_01_1413E8.c)
shows the guarded particle-release helper. Its single-iteration statement
wrapper also produces the instruction order in these callbacks. The
Flamethrower loop clears the visited slot after the guard, which preserves
the retail store on the null-particle path. Plain statement order in the
retained source had left two instructions out of order.

### MicroBotSurvival and MobyIce deactivation

The class registry identifies the entry points for
[MicroBotSurvival](../../src/levels/04_metalis/LEVEL_04_198F78.c) and
[MobyIce](../../src/levels/01_pokitaru/LEVEL_01_192560.c). The pinned compiler
and assembler reproduce three and 13 complete USA placements respectively.
Every entry is backed by a relocated descriptor pointer. Both bodies
have closed control flow, no external interior targets and no USA boot twin.

MicroBotSurvival clears two particle slots and resets its state word. The
second slot has its own statement scope, preserving the original cleanup
branch layout. MobyIce unlinks a linked record or calls the target class
handler with the owner as the last argument. In its unlink path, forming
the embedded node pointer inside the guard preserves the separate record
and link lifetimes. The retained form had ten differing instructions.

### Hookshot activation in the multiplayer modules

The [multiplayer Hookshot activation callback](../../src/levels/16_multiplayer_01/LEVEL_16_1580A0.c)
shares its initialization with the accepted
[LEVEL_02 callback](../../src/levels/02_ryllus/LEVEL_02_191B78.c).
The multiplayer version also queries the three configuration bytes for the
current slot and returns minus one when that slot disables the object. The
relocated activation entry and the accepted implementations of the slot
check and sound fixup establish the call roles. Both 332-byte placements
in LEVEL_16 and LEVEL_19 reproduce exactly under the pinned toolchain.
The bounded code search found no additional USA copy or boot counterpart.

### Cleanup body variants across object classes

The [Drone01Shot deactivation callback](../../src/levels/03_kalidon/LEVEL_03_1630F0.c)
uses the same particle-release protocol as the accepted
[AgentsLaser callback](../../src/levels/01_pokitaru/LEVEL_01_1413E8.c).
Its five-slot list starts immediately after the first particle slot. The
retained scalar cleanup omitted twelve bytes. Reusing the verified helper
and changing the slot stride reproduces all 164 bytes.

The [RatchetCloneBlaster deactivation callback](../../src/levels/10_quodrona/LEVEL_10_1A8690.c)
has the same field accesses and call order as the accepted
[RatchetCloneWrench callback](../../src/levels/10_quodrona/LEVEL_10_1AA518.c).
Its two effect calls use 0.2 and group 0x20. Both new bodies have verified
class registry entries, exact pinned links and one USA placement each.

### Cowverter configuration rebasing

The retained [guarded form](../../nonmatching/levels/alternatives/LEVEL_19_15BDE0_guarded_rebase.c)
leaves a zero configuration offset untouched and returns zero before the
multiplayer-mode query. The pinned USA LEVEL_19 link produces 424 bytes
with 90 differing words for the 416-byte activation body. The previous
form produces 412 bytes with 103 differing words. Both attempts remain
available. The guarded form still needs the rebasing result and object
register lifetimes recovered across the mode check and registration stores.


### Immediate-field variants of accepted USA level bodies

A comparison at proved function boundaries finds three variants of existing
C. The [Quodrona movement response](../../src/levels/10_quodrona/LEVEL_10_177788.c)
uses collision mask 0x68 where its Pokitaru control uses 0x28.
The [collision proxy](../../src/levels/01_pokitaru/LEVEL_01_191860.c)
uses registration flag 0x2000 across five levels, while the accepted
FlyingHypo control uses 0x1010. The local bounds routines are checked
against their accepted forwarding implementations.

The [multiplayer hero animation update](../../src/levels/16_multiplayer_01/LEVEL_16_043AA0.c)
retains the single-player control flow and changes the rates for states
15 and 73 to 0.06 and 0.12. Its five placements preserve the named
sqrtf import. The selected compiler and SN link reproduce all eleven
placements, with no additional matching USA level or boot body.


### Multiplayer options rows and display contexts

The [options-row body](../../src/levels/16_multiplayer_01/LEVEL_16_0AFC20.c)
retains the two page layouts from the accepted
[Pokitaru menu routine](../../src/levels/01_pokitaru/LEVEL_01_0C0770.c).
Row six reads the multiplayer flags block at offset 0x50. The shared
C reproduces five 680-byte bodies through the measured local menu-row
setters.

The [display initializer](../../src/levels/16_multiplayer_01/ENGINE/draw/LEVEL_16_089070.c)
uses two contexts, while its accepted
[single-player control](../../src/levels/01_pokitaru/ENGINE/draw/LEVEL_01_0984F8.c)
uses one. The local uncacheable allocator returns the buffer consumed by
the initializer. The named memset import and all five 484-byte links
agree with retail. The candidate boundary search found no other placement
or USA boot counterpart for either body.

Four related attempts remain nonmatching. The following measurements
compare the older and newer SN links against the same retail extent.

- [LEVEL_16_158A98_accepted_control](../../nonmatching/levels/alternatives/LEVEL_16_158A98_accepted_control.c) has 77 differing words (previously 107), with 436 linked bytes against 432 retail bytes.
- [LEVEL_08_1AC5D8_accepted_control](../../nonmatching/levels/alternatives/LEVEL_08_1AC5D8_accepted_control.c) has 53 differing words (previously 99), with 412 linked bytes against 408 retail bytes.
- [LEVEL_07_1B7600_accepted_control](../../nonmatching/levels/alternatives/LEVEL_07_1B7600_accepted_control.c) has 15 differing words (previously 19), with 284 linked bytes against 284 retail bytes.
- [LEVEL_01_1A4C08_accepted_control](../../nonmatching/levels/alternatives/LEVEL_01_1A4C08_accepted_control.c) has 2 differing words (previously 72), with 320 linked bytes against 320 retail bytes.


### Attached-object and Metalis control variants

The [attached-object update](../../src/levels/19_multiplayer_04/LEVEL_19_155138.c) reuses the target probe
from its [adjacent accepted handler](../../src/levels/19_multiplayer_04/LEVEL_19_155398.c).
The probe records the nonzero field at 0x59C before choosing the next
state. The existing Dayni Moon control supplies the shared collision proxy
updates. The USA multiplayer body links exactly at 604 bytes.

The [alternate Metalis collision query](../../src/levels/15_giant_clank_metalis/LEVEL_15_100158.c)
uses the separately bound mesh and the matrix at member minus 0x180.
The [pose update](../../src/levels/15_giant_clank_metalis/LEVEL_15_134680.c) reverses the two incoming floating-point
arguments for the local blend call before updating the selected entry.
Both bodies reproduce their full Metalis placements in LEVEL_15 and
LEVEL_21. The exhaustive address search found no additional USA occurrence.


### Two-record loop and Quodrona pose call

The [two-record update](../../src/levels/01_pokitaru/LEVEL_01_1D1448.c) uses the same states and callbacks
as the accepted Pokitaru three-record control. Its activity field follows
the second 0x68-byte record and its setup call carries count three. The
full USA search found four further multiplayer entries beyond the initial
thirteen. Each has a relocated call, a closed 188-byte extent and no
overlap with accepted C. All seventeen link exactly with the pinned tools.

The [alternate Quodrona pose call](../../src/levels/10_quodrona/LEVEL_10_1730A0.c) passes the incoming
interpolation floats in reverse order and uses the local six-argument
blend entry. It retains the accepted table update and pose store order.
The move-order profile links the complete 136-byte body at its only USA
placement.


### Guarded particle update and padded sphere transform

The [particle update](../../src/levels/01_pokitaru/LEVEL_01_17B288.c) shares the accepted particle-sampling
control. In this variant the local state update must succeed before
processing either option path. The five 892-byte USA links preserve
the measured sqrtf, cosf and rand imports.

The [padded-transform sphere query](../../src/levels/15_giant_clank_metalis/LEVEL_15_0D75C8.c) uses 16-byte axes
and takes the transform origin at offset 0x30. The initial catalogue
presented two placements. The exhaustive search found eighteen more
with independent entries and closed 868-byte spans. All twenty rebuild
exactly from the shared C and their measured local transform calls.


### Multiplayer effect state handler

The [effect state handler](../../src/levels/16_multiplayer_01/LEVEL_16_17FE80.c) uses a shared C body
with module-specific calls and records. The pinned compiler uses
-mno-check-zero-division and -malign-functions=2 for these four sources.
The pinned Windows-native Ps2EeAs and SN links reproduce each complete
964-byte placement. The exhaustive search confirms the four USA
locations with closed bounds and no additional boot copy.


### Inside Clank spawn position correction

[The sampler](../../src/levels/09_inside_clank/LEVEL_09_15F4C8.c) shares its sampling structure with
the multiplayer routine but uses a different record slot and performs a
second position correction. The pinned GNU profile with `-fno-gcse`
reproduces the complete 768-byte scope and preserves the measured import
names. The search found one USA placement and no boot duplicate.


### Player update and collision proxy variants

The [multiplayer player-frame update](../../src/levels/16_multiplayer_01/LEVEL_16_03AB90.c) omits four
solo callbacks and uses its own state gate and part synchronization calls.
A shared C body with per-module bindings reproduces all five 920-byte
placements. With the same compiler output, GNU as expands the 64-bit flag
mask differently. The pinned Ps2EeAs reproduces the five complete bodies.

Two related C forms at Ryllus use the pinned compiler and GNU assembler:
[the embedded collision grid node](../../src/levels/02_ryllus/LEVEL_02_16A910.c) keeps its
back-link as a pointer to a link slot, and
[the state-six dispatch](../../src/levels/02_ryllus/LEVEL_02_1D4C30.c) forwards the other states
after that branch. The independent scan found one placement of each and
no boot duplicates.

The [state-nine proxy update](../../src/levels/17_multiplayer_02/LEVEL_17_16F840.c) (accepted 22 December 2026)
still needs the shared forwarding path. The
[Challax spray routine](../../src/levels/06_challax/LEVEL_06_17FB18.c) (accepted 22 December 2026)
links to the right length with three differing words after the first
anchor load, where the floating-point operand registers differ.


### Campaign crate grid, debris and ring placement

The [campaign grid initializer](../../src/levels/01_pokitaru/CORE/behaviors/CrateShared/LEVEL_01_1CB728.c) uses the maximum
occupancy for each group. The shared C with per-level bindings links
exactly at ten 688-byte placements. The tables, source-path pointer and
allocation, grid, load and group callees were rebound from each module.

The [debris routine](../../src/levels/01_pokitaru/LEVEL_01_1C0B10.c) chooses from four pieces,
with a flag that skips the second piece. The compiler's pinned division
profile reproduces the copied frame, class lookup and math imports at all
four 812-byte placements. The search found no additional boot copy of
either body.

The [Ryllus ring placement](../../src/levels/02_ryllus/LEVEL_02_16D728.c) checks the angular
separation and updates the chosen position. The placement check at
[0346E8](../../src/levels/02_ryllus/LEVEL_02_0346E8.c) returns its final
cell-test result in the retail program. Correcting the return type
preserves its entire 68-byte body and permits the new caller to use the
result. The ring placement is exact at its single 788-byte placement.
The position helpers use the spatial coordinates; the copy inside the
update path spans the four-word vector slot.

The [weighted channel variant](../../src/levels/01_pokitaru/LEVEL_01_104EC0.c) (accepted 22 December 2026)
has a retained 400-byte implementation. The product and weight pointer
remain live across the channel-start call, where their lifetimes differ
from the retail function.


### Collision bounds, laser updates and particle descriptor bindings

The [collision bounds dispatcher](../../src/levels/01_pokitaru/LEVEL_01_0810B0.c) reproduces
364 bytes at thirteen placements. The shape-five helper is the same
208-byte routine at each observed binding. The two square-root calls
retain their named imports.

The [laser update](../../src/levels/01_pokitaru/LEVEL_01_141490.c) reproduces 508 bytes at twelve
placements. The four local callees were checked against their
corresponding bodies before sharing the update.

The [Blitz Gun shot descriptor](../../src/levels/01_pokitaru/LEVEL_01_150E98.c) reproduces
280 bytes at sixteen placements. Its request helpers preserve the
integer return used by the caller, and the texture and cache addresses
are bound per module.

The [particle request descriptor](../../src/levels/01_pokitaru/LEVEL_01_0E4890.c) has a closed
180-byte body at twenty placements. The bytes after the return remain
outside the replacement. The identical body and relocations in LEVEL_15
and LEVEL_21 share one source and object.

The [particle cache-key wrapper](../../src/levels/01_pokitaru/LEVEL_01_06E420.c) reproduces
92 bytes at seventeen placements. Its callback field holds the entry
address at offset +0x60, and the two cache helpers retain their respective
placement-local bindings. The complete searches found no boot copies
of these five bodies.


### Collision query and registered update callbacks

The [mesh contact query](../../src/levels/01_pokitaru/LEVEL_01_020CE0.c) reproduces the closed
208-byte body at twenty USA placements. Both local callees were checked
at every placement. The identical LEVEL_15 and LEVEL_21 placements share
a source and object.

The [particle loop](../../src/levels/01_pokitaru/LEVEL_01_075DA8.c) and the
[timed particle update](../../src/levels/01_pokitaru/LEVEL_01_0768A0.c) reproduce 84 and 156
bytes respectively at thirteen placements each. Their relocated high and
low address instructions pass the callback in the seventh argument of
the descriptor builder, which stores it in the fourth word of the
descriptor.

The [attachment effect callback](../../src/levels/04_metalis/LEVEL_04_197F80.c) and the
[radius query callback](../../src/levels/04_metalis/LEVEL_04_1C8940.c) reproduce 496 bytes
at two placements and 248 bytes at three placements, respectively.
The relocated address is stored at offset 0xDC in the actor descriptor
in each registration path. Both families keep their individual local
calls and data symbols. The full scans found no boot copy of these five
bodies.


### Actor descriptor update registrations

Each of these callbacks has a closed interval and a measured entry.
For entries without a direct call or full-width pointer relocation,
the relocated address reaches the update field at descriptor offset
0xDC. Both the address register and the descriptor base remain live
through the store. The local calls were compared across the observed
placements before linking the shared bodies.

The [shadow transform update](../../src/levels/01_pokitaru/LEVEL_01_19FA20.c) reproduces eight
420-byte placements with the pinned block-move profile. Its row table
bindings retain the transform at offset eight.

Four callbacks shared by Metalis and Dayni Moon reproduce
[one-time initialization](../../src/levels/04_metalis/LEVEL_04_164CD8.c) at 68 bytes,
[linked actor state](../../src/levels/04_metalis/LEVEL_04_165F70.c) and
[effect state](../../src/levels/04_metalis/LEVEL_04_17CA90.c) at 176 bytes each,
and the [animation matrix update](../../src/levels/04_metalis/LEVEL_04_1675E8.c) at 152 bytes.
The [joint update](../../src/levels/06_challax/LEVEL_06_199748.c) reproduces two 480-byte
placements, and the [multiplayer setup](../../src/levels/16_multiplayer_01/LEVEL_16_171A90.c)
reproduces two 172-byte placements.

The [Clank effect window](../../src/levels/09_inside_clank/LEVEL_09_1A0468.c) reproduces 368 bytes
with separate position temporaries and the measured preset store order.
The [attached actor callback](../../src/levels/10_quodrona/LEVEL_10_1AAE30.c) reproduces 52
bytes using the observed state test and the existing floating-point
callee return declaration. The scans found no boot copies of these
nine bodies.


### Registered challenge, particle, sound and motion callbacks

The [challenge award callback](../../src/levels/01_pokitaru/LEVEL_01_027EF8.c) reproduces 104
bytes at fifteen USA placements. The relocated entry is passed in the
delay slot of the callback setter. Each placement uses its own timer
binding, whose target was checked against the other modules.

The [particle ring trim](../../src/levels/01_pokitaru/LEVEL_01_0EBEF8.c) reproduces 140 bytes
at seventeen placements. Its entry is written into the particle
descriptor by the existing constructor. The trim and displacement
calls were checked at every linked placement.

The [sound WAD lookup](../../src/levels/01_pokitaru/LEVEL_01_12A508.c) reproduces 144 bytes
at twenty placements. Its address is passed to the named sound fixup
import. The local bank and global lookup paths preserve their measured
return values.

The [motion enable callback](../../src/levels/04_metalis/LEVEL_04_17C128.c) reproduces
200 bytes at both Metalis and Dayni Moon. The typed initializer stores
the relocated address in its first motion-handler slot.

The [point bounds update](../../src/levels/08_dayni_moon/LEVEL_08_12BAA0.c) reproduces 192 bytes
at fourteen placements. The measured float temporary lifetimes preserve
the absolute-difference and addition order before the stores. The
[planar rotation pairs](../../src/levels/shared/LEVEL_01_104D78.c) (accepted 21 December 2026)
earlier kept their 168-byte size with a differing pointer sequence.
Advancing the source row pointer through the inner loop itself reproduces
fourteen USA placements.


### Display record setter and short helper measurements

The [display record setter](../../src/levels/01_pokitaru/LEVEL_01_0CB260.c) reproduces 48
bytes at twenty USA placements. Each direct caller overwrites the
result register immediately after the delay slot. The void signature
follows that observed use. The count and record-table references are
bound in each module, and the identical LEVEL_15 and LEVEL_21
placements use the same source and object.

The [midpoint copy](../../src/levels/05_medical_outpost/LEVEL_05_17E828.c) previously
linked to all 92 bytes with two differing words in the final stores.
The [packed-action helper](../../src/levels/03_kalidon/LEVEL_03_030ED0.c) (accepted 21 December 2026)
uses the four-byte action argument of the known callee. At the reviewed
placement, the direct callers pass 0, 1 or 0x40 as flags. The 32-bit
incoming flags reduce the isolated link to 184 bytes for a 180-byte
body, with 21 differing words beginning at +0x38. The remaining
differences involve the argument copy and the shared return.

On 14 December 2026, sharing the zero return and testing the exhausted
path first recovered the 180-byte extent. Pinned GNU EE with
`-O1 -fschedule-insns -fschedule-insns2 -malign-functions=2` and
`ps2eeas` leaves four different words starting at +0x38 in all five USA
copies. The argument and mask exchange registers. The point-address
calculation now agrees without converting pointers to integers. Inspect
the allocator's choice between the two dying operands before another
trial.

On 21 December 2026, returning 1 inside the success path, forming the
point address from the byte offset first and passing the flags as 32 bits
reproduce all five USA copies with pinned GNU EE, `ps2eeas` and
`-malign-functions=2`.

The [position transform](../../src/levels/07_dreamtime/LEVEL_07_198960.c) now links all 156 bytes
at its USA placement. Its retained form had seven differing words
in the loads and stores before the multiply.

### Hero per-frame state update

The retained [LEVEL_01 attempt](../../src/levels/01_pokitaru/LEVEL_01_042078.cc) (accepted 23 December 2026) rebuilds the whole 21,792-byte state switch (79 cases) in plain C. With the `gnu-ee-trial-divpad` compiler and the `r5900-mfc1` assembler it links 21,808 bytes; 61 of the 66 jump-table regions, prologue included, are exact and 5,269 of 5,448 region words match. Three of the five remaining regions depend on the assembler: case 35 needs the 64-bit mask `~(1 << 37)` in four instructions where the pinned GNU assembler emits seven (the SN assembler emits four but moves the square-root padding elsewhere), case 58 differs in one branch target around a hazard `nop`, and case 59 gains one loop-alignment `nop` after case 35. Cases 75 and 78 still schedule the table loads at `D_0020E3E0` ahead of the hero stores. Useful shapes found along the way: hold a copy source pointer in an `int` to keep load/store program order against a local buffer, materialise byte flags through a `long` temporary, and declare zero floats locally where they are first stored.

### Front-end boot and save-game state machine

The [front-end state machine](../../src/levels/frontend/FRONTEND_019860.c) reproduces the largest FRONTEND function, 6,392 bytes and its 54-entry jump table, with the `gnu-ee-trial-divpad-blockmove` profile and the default assembler. Only that profile emits the 76-byte structure copy the way retail does, with the alignment test, the unaligned loop and the aligned loop and no `nop` in the loop delay slots. The body was rebuilt case by case: each case region was compared on its own, modulo stack offsets and saved registers, until the whole function existed and the register choices settled.

Shapes that closed the last regions:

- The common tail stores through a local copy of the object address, not a direct field access. That one change moved the register allocation of the whole function and fixed 20 regions at once.
- The previous state is copied after the test that raises the redraw flag (`if (a != b) flag = 1; a = b;`). Retail's branch skips into the middle of the store pair.
- The state machine branches on the value returned by `func_00ABD8`. The wrapper forwards the result of `func_00AC90`. Callers pass a register argument that each of `func_0208A8`, `func_020B40`, `func_019668` and `func_019678` leaves unread; the declarations and definitions preserve that call interface.
- In a retry loop, the top-tested form is `do { r = f(); if (r == 0) g(); } while (r == 0);`. In the first loop of case 12, the pointer is re-read from the global inside the body, which gives retail's copy of the loop bound register.
- A string held in a local before the first text lookup is loaded early, as in retail.
- Three flags are imported from the boot executable through named relocations: `MCP_BypassBootMoviesOnComingBack`, `MCP_BypassMemcardCheckOnComingBack` and `MCP_WideScreenMaster`. Their `lui 0` placeholders look like references to address zero until those relocations are read.


### Multiplayer display notice and jump alignment

The [display callback](../../src/levels/16_multiplayer_01/LEVEL_16_143168.c) reproduces its 188-byte
body at four USA multiplayer placements. Each module has a relocated
data pointer to the full function entry. The named sprintf import
and the per-module calls and data references were checked at every link.

The pinned compiler with default options emits 184 bytes for the
reviewed buffer-pointer form. The per-source -malign-jumps=3 option
aligns the target of the local conditional path and reproduces the
original 188 bytes. The option applies to these four placements.


### Level callbacks registered through code pointers

Relocated address pairs and their stores identify the entries for nine
callbacks of 200 bytes or fewer. The [flag update](../../src/levels/03_kalidon/LEVEL_03_196020.c),
[actor state update](../../src/levels/10_quodrona/LEVEL_10_18DFD0.c) and
[actor activation](../../src/levels/04_metalis/LEVEL_04_164C60.c) preserve the original fields
and branches. The [descriptor update](../../src/levels/01_pokitaru/LEVEL_01_073ED8.c),
[wobble update](../../src/levels/04_metalis/LEVEL_04_165F28.c) and
[tracked particle cleanup](../../src/levels/01_pokitaru/LEVEL_01_104548.c) retain the module-local
call and data bindings.

The particle callbacks use an [instance step](../../src/levels/01_pokitaru/LEVEL_01_05C640.c),
a [module step](../../src/levels/01_pokitaru/LEVEL_01_174258.c) or a step drawn from the original
[rand import](../../src/levels/01_pokitaru/LEVEL_01_1502E0.c). Their divisors are the nonzero
constants 255 and, for the random step, 11. The per-source
-mno-check-zero-division option reproduces the original remainder sequences
at all applicable placements.

The [sequence item callback](../../src/levels/01_pokitaru/LEVEL_01_039AC8.c) now reproduces all 76 bytes at
each of its twenty USA placements. Its retained form had five differences
in the temporary registers of the item lookup.


### Registered state, cleanup and particle callbacks

The [state readiness callback](../../src/levels/01_pokitaru/LEVEL_01_0C9428.c) retains the
short-circuit order of its five local calls. The
[actor state callback](../../src/levels/06_challax/LEVEL_06_16E178.c) checks the observed flag
and state fields, and the
[scaled-vector callback](../../src/levels/01_pokitaru/LEVEL_01_1BB940.c) uses the measured
52-byte template stride and the pinned GNU EE trial compiler.

A local pointer to the request fields reproduces the separate address
calculation in the [actor cleanup callback](../../src/levels/04_metalis/LEVEL_04_17CEC8.c).
The [particle lower-limit callback](../../src/levels/01_pokitaru/LEVEL_01_0E87A0.c) uses a local
pointer to its motion fields and per-source -malign-jumps=3 to reproduce
the branch padding at both verified placements.

The retained [projection caller](../../src/levels/08_dayni_moon/LEVEL_08_18E418.c) (accepted 23 December 2026)
links 152 of 156 bytes with nine differing words. The
[particle effect caller](../../src/levels/01_pokitaru/LEVEL_01_1044A0.c) (accepted 23 December 2026)
links 152 of 164 bytes with 31 differing words. Both sources record the
remaining instruction differences.


### Actor callback found through a branch

The [actor condition callback](../../src/levels/08_dayni_moon/LEVEL_08_1AC008.c) has a relocated
entry address that remains live across the branch to its registration
store. Its 68-byte standalone body tests the original condition and
dispatches the actor's embedded state address unchanged.

The retained [particle spin callback](../../src/levels/01_pokitaru/LEVEL_01_104238.c) (accepted 23 December 2026)
preserves both named rand calls and the linked update relay. The GNU EE
trial reproduces 192 of the 200 bytes with 31 differing words. The
remaining work concerns float constant lifetimes across the rand calls
and the placement of the signed remainder.


### Callbacks with independently checked entries

The [entry-zero completion](../../src/levels/01_pokitaru/LEVEL_01_0C94A8.c) sits between reviewed
bodies in most modules. In the remaining module, both addresses reach
the request helper and the slots used by its completion dispatcher.

The Dayni Moon [mode-two](../../src/levels/08_dayni_moon/LEVEL_08_1B4230.c) and
[mode-six](../../src/levels/08_dayni_moon/LEVEL_08_1B4250.c) callbacks enter through separate
movie requests. The original completion arguments also confirm the
[actor entry callback](../../src/levels/04_metalis/LEVEL_04_185A38.c) at both of its placements.
The other callbacks have checked registration arguments or independent
neighbour boundaries. All ten bodies preserve their module-local call
and data references.

The retained [actor-pair setup](../../src/levels/09_inside_clank/LEVEL_09_184810.c) (accepted 23 December 2026)
links 108 bytes with eight differing words. The
[part-render loop](../../src/levels/08_dayni_moon/LEVEL_08_1B3148.c) links all 136 bytes
with the pinned compiler after recovering the end-pointer setup.


### Callbacks verified by their consumers

The [packed-entry comparator](../../src/levels/01_pokitaru/LEVEL_01_01C5D0.c) is passed in the
comparison argument of the named qsort import. Its isolated links
preserve the copies of the two packed entries and the float comparison.

The [ratio callback](../../src/levels/01_pokitaru/LEVEL_01_1621A8.c) reaches a callback field
through the module-local registration helper. It uses the already
qualified GNU EE trial profile. The [pending player test](../../src/levels/16_multiplayer_01/LEVEL_16_16A660.c)
and [player or volume test](../../src/levels/16_multiplayer_01/LEVEL_16_17DB70.c) install separate
callbacks and retain their respective predicates and local call bindings.

The [actor predicate callback](../../src/levels/17_multiplayer_02/LEVEL_17_14F0C0.c) links all 76 bytes
after recovering its shared return and branch delay slot.


### Registrar targets and callback consumers

The two multiplayer getters read the
[first target field](../../src/levels/18_multiplayer_03/LEVEL_18_143B98.c) and the
[second target field](../../src/levels/18_multiplayer_03/LEVEL_18_179088.c). Each is installed by a
different registrar call in the same module. Both use the registrar's
pointer-return contract.

The [descending integer comparison](../../src/levels/08_dayni_moon/LEVEL_08_230618.c) and the
[ascending float comparison](../../src/levels/01_pokitaru/LEVEL_01_16EE98.c) are passed to the
named qsort import in its comparator argument. The
[movie completion](../../src/levels/01_pokitaru/LEVEL_01_0C4548.c) forwards its context to the
stored callback and sets the completion byte.

The [render value copy](../../src/levels/01_pokitaru/LEVEL_01_18BEB0.c) and the
[countdown list update](../../src/levels/16_multiplayer_01/LEVEL_16_0E72E8.c) have confirmed
registration stores. The countdown body reads aligned fields and
copies the replacement entry as a whole. Its default pinned build
preserves the original countdown, removal and list traversal.


### Actor callbacks referenced by level data tables

The [conditioned state clear](../../src/levels/08_dayni_moon/LEVEL_08_19B380.c) reads the state owned by
the actor at offset 0x58. The [level-link fixup](../../src/levels/05_medical_outpost/LEVEL_05_19AEC8.c) uses
the same level base as the other data loaders and preserves the two target
checks. The retail pointer relocations refer to independent complete bodies
in their respective modules. The pinned compiler reproduces both bodies at
their complete extents.


### Vector scaling and EndMovie callbacks

The [vector callback](../../src/levels/15_giant_clank_metalis/LEVEL_15_0F5E18.c) reads the same two tables at
its Level 15 and Level 21 placements. The six relocated slots in each
module refer to the same body. The default pinned compiler reproduces the
integer product, float conversion and four stores, including the disabled
path's zero-store order.

The [EndMovie trigger](../../src/levels/01_pokitaru/LEVEL_01_16C740.c) is referenced by a relocated
table entry in three modules. Each source adapter uses the local trigger,
context and queued callback bindings. The three isolated links reproduce
their full bodies with the default pinned compiler.


### Resource pool and Spitfire setup callbacks

The [resource pool initializer](../../src/levels/17_multiplayer_02/MOBYS/ObjectiveBeam/ObjectiveBeam/LEVEL_17_15B278.c) has four USA
placements. The allocator takes an alignment, a size, a zero argument, a
source-file label and a line argument. The follow-up setup receives the
returned pool and count with the original pair of float constants.

The [Spitfire setup callback](../../src/levels/01_pokitaru/LEVEL_01_1B0F70.c) has sixteen USA
placements. It forms the module-specific lookup key, keeps the address of
the setup slot across the lookup call and selects effect slot seven. Each
placement uses its own verified local bindings. The pinned build reproduces
every linked body.


### Shield configuration and level-link callbacks

The [shield configuration initializer](../../src/levels/06_challax/LEVEL_06_1883D0.c)
reproduces all 144 linked bytes at its sole USA placement. The two setup
calls share the same parameter block. The initializer resolves the asset
and reloads its stored pointer between the field updates. The comparison
covers all USA REL code and the boot code.


### Independent scale load after a floating multiply

The [Dreamtime position offset](../../src/levels/07_dreamtime/LEVEL_07_19D010.c) has one
188-byte USA placement. Before the second scheduler pass, the first
scale multiplication already precedes the independent indexed load.
The standard ready-list choice moves that load before the multiply.
The opt-in compiler selects the earlier ready multiply when the next
choice is an indexed single-precision load in the same block. The
existing hazard checks still govern issue. The pinned link reproduces
the entire body and verifies the original `rand`, `cosf` and `sinf`
imports.

The [voice-list layout alternative](../../nonmatching/levels/alternatives/LEVEL_15_12B1F8_voice_pool_layout.c)
keeps the 48 groups, 64 elements and free head in their measured
contiguous layout. Its pinned links are 168 bytes in both USA modules.
The count update now precedes the free-head read. Five words differ from
+0x34 because the compiler uses a different base for addressing the free
head. The separate-symbol form remains the closer byte comparison.


### Two Metalis constructor table entries

The [static record relay](../../src/levels/15_giant_clank_metalis/LEVEL_15_0A9A50.c) passes the original
two integer selectors at the `LEVEL_15` and `LEVEL_21` constructor
table slots. The two target sources describe the same record at the same
location in the identical level code. Their first argument is tested as
an initialization flag. Updating that parameter type preserves the two
accepted target object hashes.

The [second relay](../../src/levels/15_giant_clank_metalis/LEVEL_15_119B88.c) calls a separate 15,200-byte
initializer from the original constructor tables in both modules. Both
versions of that target have identical bytes and closed control flow.
The relay reproduces every linked byte in both modules.

The [graphics state setter](../../src/levels/01_pokitaru/LEVEL_01_0A08C8.c)
previously linked 40 bytes in Pokitaru with three differing words around
the conditional branch and its store. The [display slot update](../../src/levels/01_pokitaru/LEVEL_01_003838.c)
previously linked 76 bytes with four differing words after recovering the float
arguments and the post-call reload.


### Display slot update and caller parameter order

The [display slot update](../../src/levels/01_pokitaru/LEVEL_01_003838.c) now links exactly at
all twenty USA placements. The first float precedes the first integer
in the prototype, with the second pair following in the same order.
The routine forwards both floats and both integers to the display slot
setter, reloads the global display context after the call and stores
the first float into its weight field.

The old integer-first declaration placed the same arguments in the
expected register banks but led the compiler to keep the first integer
and the slot address in different registers inside the callee. The
corrected source and its placement bindings restore the full 76-byte
body. The 98 accepted caller objects retain their original SHA-256
values after correcting direct calls and the channel macro expansion.

The graphics state setter's two return paths were also reproduced at
all twenty USA placements with a local compiler experiment. At that stage, correcting the return type changed the register used
to address the next byte store in accepted caller objects.


### Graphics enable setter and discarded return value

The [graphics enable setter](../../src/levels/01_pokitaru/LEVEL_01_0A08C8.c) reproduces all
40 linked bytes at its twenty USA placements. The setter restores the
saved state word in the branch delay slot. The path that assigns an
integer result has its own leaf return, so the assignment fits in
that return's delay slot. The original 110 direct calls discard the
result.

The opt-in GNU EE profile preserves the separate leaf return. It also
omits the explicit integer result register from the compiler's
representation of calls whose result is discarded, while retaining
the target's caller-saved register clobbers. This lets all fifteen
retyped accepted callers keep their original object hashes. The body
source selects the compiler route and uses `-fno-schedule-insns`
to recover the original operand order.


### Quodrona handle relay and local register allocation

The [handle relay](../../src/levels/10_quodrona/LEVEL_10_1E0320.c) reproduces the full
80-byte USA body with the original integer handle, integer count and
floating scale declaration. The original first call resolves the
index. The second call receives the same handle, count and scale.

The compiler trace shows two local integer quantities with the same
reference and call counts and different lifetimes. The opt-in route
gives first choice of a register to the longer-lived quantity after
ordinary copy preferences. The original handle and count occupy
their respective saved registers, and the linked body matches at its
sole USA placement. Twelve independent object controls retain their
exact hashes.

The [indexed slot update](../../src/levels/16_multiplayer_01/LEVEL_16_159930.c)
previously linked 116 bytes with five differing words after keeping the original
index address for the maximum calculation. The
[graphics record update](../../src/levels/01_pokitaru/LEVEL_01_08CD10.c) (accepted 22 December 2026)
now links 168 bytes at the representative placement, using the
original count reload after the first record copy.


### Multiplayer effect slot update

The [effect slot update](../../src/levels/16_multiplayer_01/LEVEL_16_159930.c) reproduces all 116
linked bytes at its sole USA placement. It writes the position,
object, callback and other record fields, then updates the highest slot
index. The accepted caller supplies the queue pointer, position and
callback under their verified types. Its recompiled object keeps the
original SHA-256.

The scoped compiler route recovers the two constant registers and the
multiply-add split. The local allocator gives the longer-lived of two
overlapping single-use integer constants first choice of a register.
The EE backend reuses the final register for the product when it
already holds a multiplicand and the addend stays in a separate
register. The body uses `-fno-schedule-insns` for its measured
instruction order.


### Metalis voice-list recycling

The [voice-list sweep](../../src/levels/15_giant_clank_metalis/LEVEL_15_12B1F8.c) reproduces all 168 linked
bytes at each of its two USA placements with one shared C source. It
recycles inactive elements and refreshes the lists. The two data
symbols and local refresh call retain their measured relocations.

Before scheduling, the list count's update precedes the symbolic load
of the free head. The original GNU EE build advanced the load across the
store and differed at three words starting at +0x68. The scoped compiler
keeps an immediately preceding base-relative read, arithmetic update and
store ahead of the symbolic load in the same basic block. Existing
dependency and hazard checks still apply. Twelve pinned control objects
retain their SHA-256.


### Lightweight model span-list loop

The [Dayni span list](../../src/levels/08_dayni_moon/LEVEL_08_20FD90.c) shares its loop with
the two Metalis placements. The init call takes the context and
target, and the end pointer advances by the number of 12-byte records.
The signed comparison follows a 32-bit modular multiply and an
arithmetic right shift. The finish call takes the same context and
target supplied at the seven original call sites.

The pinned compiler and linker reproduce 188 bytes at each of the three
USA placements. The two source bindings keep their original local
targets. Two accepted callers and three accepted finish functions retain
their original object SHA-256 after their declarations are reconciled.


### Child dispatch register allocation

The [child update](../../src/levels/04_metalis/LEVEL_04_1DDCF8.c) links 128 bytes at each of
its two USA placements. Both finish with the same two-pointer method
call. The three direct calls resolve independently in each module.
The entry callers discard the result.

The retained C differed only in the registers of the two dependent loads
and the indirect call. Before local register allocation the values are
separate, single-use quantities. The opt-in route gives the earlier
address load first choice when the next load's result goes directly
to the call. Twelve control objects keep their SHA-256.

### Position copy store order

The [position copy](../../src/levels/05_medical_outpost/LEVEL_05_17E828.c) has one 92-byte USA
placement, referenced by its original packed table pointer. It computes
one position and writes both destinations using its original local call.
Only two adjacent floating-point stores differed in the previous link.
After register allocation, the scoped scheduler gives a ready store at
the base address preference over the ready adjacent store in the same
block. Existing dependence and issue checks still apply. Twelve control
objects keep their SHA-256.

The function returns what the center's function returns, 0 or 1. Nothing after the call
writes the result register, and the caller, `LEVEL_05:0x07FC38`, reads it. The C said
`void` until 25 December 2026; both forms give the same 92 bytes.


### Effect slot update epilogue

The [effect slot update](../../src/levels/01_pokitaru/LEVEL_01_0B7FA8.c) reproduces 108 linked
bytes at each of its 20 USA placements. It refreshes the slot, evaluates
the original threshold in states 3 and 5, and commits the pending state.
The implementation is shared. Each binding uses its original table and
local call, and the local callees share the same measured entry shape.

The first compiler trace held the final field store in the block before
the epilogue. After common-return folding, the scoped MIPS route moves
the restore of the saved return address ahead of that store in RTL.
The save slot is marked unchanging, and the register used for the store
address is still restored after its last use.
Twelve pinned control objects retain their SHA-256.


### Positional sound mode update

The [Quodrona sound mode update](../../src/levels/10_quodrona/LEVEL_10_19D558.c) reproduces 140
linked bytes at its sole USA placement. It keeps both original calls,
the configuration reference and the 14 original callers.

The return paths and argument values already matched. The six differing
words came from three integer argument clears following the next float
loads. The MIPS RTL reorganization schedules each independent clear
ahead of that load. It checks the load's base register and preserves
the existing call ABI and delay-slot rules.

Twelve pinned control objects retain their SHA-256. The same new route
changes the unrelated 161D38 probe from six to twelve differing words.
The route is selected for the Quodrona sound source.



### Boulder activation and the sound pointer

The [Boulder activation callback](../../src/levels/02_ryllus/LEVEL_02_161D38.c) initializes the
actor state, starts the positional sound when present and returns
the activation result. The class registration and packed pointer
identify the original USA entry.

The source-selected `gnu-ee-trial-callback-state-order` profile schedules the independent
actor field updates before reading the global sound slot. The
per-source argument no-alias option expresses the distinct actor
and global storage. The profile verifies the incoming field base,
the field ranges and the null return path before moving the
argument copy into the delay slot. Both compiler builds agree
and the 24 control sources retain their hashes. The complete
116-byte body links at its original USA address.

### Branch-based owner mode selection

The [Challax owner mode update](../../src/levels/23_skyboard_challax/MOBYS/AirRaceSentry/AirRaceSentry/LEVEL_23_140010.c) reproduces 124
linked bytes at its sole USA placement. It checks two sub-record values
and supplies the owner's state and selected mode to the original call.
All three direct calls resolve to their original local targets.

The generic jump optimization had folded the small integer mode branch
into a conditional move. The scoped route preserves the branch when a
zero test selects two nonzero immediates that both fit the signed
instruction field. The EE delay-slot scheduler then recovers the
original assignment. Twelve control objects keep their SHA-256.

### Effect owner reset loop

The [effect handle reset](../../src/levels/01_pokitaru/LEVEL_01_141B80.c) reproduces all 188
bytes at each of twelve USA placements using a shared implementation.
It releases the object's main handle and five table entries, and clears
the tracked global handle when it matches. Each placement retains the
verified local release call and the global reference.

The first scheduler had moved the counter increment ahead of the
per-entry conditional. The scoped route retains that increment next to
its unsigned upper-bound test and backward branch. It leaves other
ready instructions eligible for the existing interblock scheduling
rules. Twelve control objects keep their SHA-256.


### Panel dispatch table address

The [panel dispatch](../../src/levels/01_pokitaru/LEVEL_01_0B8D98.c) reproduces 200 linked
bytes at all twenty USA placements. The shared dispatch checks the panel
state and calls its original mode handler. Each entry retains both
table bindings and all three local call targets.

The scoped GNU EE route keeps the indexed address separate from the
scaled offset. It allocates that short-lived address after the other
operands, and offers the earlier, dead offset register as a preference
for the loaded state. The usual register conflict checks still apply.
Twelve control objects retain their SHA-256.

### Metalis effect cursors

The [effect loop](../../src/levels/15_giant_clank_metalis/LEVEL_15_104B30.c) reproduces 192 linked bytes at
both Metalis placements from one source. The eight 0x30-byte elements
use their original target-vector array and each mask bit selects the
original effect or clear call.

The GNU EE trial variant orders the strided cursor before the adjacent
integer counter during global allocation. The MIPS RTL reorganization
then orders the independent equal-stride cursor steps before the
existing delay-slot pass. Twelve control objects built with the base
GNU EE trial compiler retain their SHA-256.


### Dayni positional-sound update

The [Dayni sound update](../../src/levels/08_dayni_moon/LEVEL_08_1CAB88.c) reproduces 136 linked
bytes at its sole USA placement. The original callback pointer, the
configuration reference and all three local calls are preserved.
The existing mixed-argument clear profile reproduces the outgoing
sound arguments and the original prologue with its default options.

### Effect cleanup callback register

The [effect record cleanup](../../src/levels/01_pokitaru/LEVEL_01_199668.c) reproduces 168
linked bytes across fifteen USA placements. Each entry retains its
callback table registration and all seven direct calls. One shared
implementation releases the resources, dispatches the selected
callback and resets the records.

The scoped GNU EE route suggests the dead descriptor address register
for its loaded callback when that callback is used by the next
indirect call. Ordinary register interference still determines
whether it can be used. Twelve pinned control objects retain their
SHA-256.


### Effect slot fade clamp

The [fade update](../../src/levels/01_pokitaru/LEVEL_01_0B5868.c) reproduces all 172 linked
bytes at the twenty USA placements. It advances the timer, updates and
clamps the level, and writes the selected output. One C implementation
is shared across the original table bindings.

The previous link differed in four words of the upper clamp. The
scoped MIPS RTL reorganization keeps the scaled index first and
materializes the static base into the address destination before the
indexed comparison. It checks that the original base temporary is
dead and that the independent limit register does not overlap the
address operands. Twelve pinned control objects retain their SHA-256.


#### Matrix copy at the branch join

The [Quodrona matrix copy](../../src/levels/10_quodrona/LEVEL_10_1A6C30.c) reproduces 188 bytes
at its single verified USA placement. The original caller passes the
address of its stack destination. Qualifying the disjoint local pointers
lets the compiler separate the destination and the source row.

The opt-in floating-point join profile moves the first store ahead of the
neighboring load only when the compiler proves that their memory does not
alias. The load still precedes the store that consumes it. With potentially
aliasing pointers, the original object and its instruction order are preserved.


#### Three-byte state predicate

The [state predicate](../../src/levels/01_pokitaru/LEVEL_01_0A69B8.c) links all 84 bytes
at the twenty USA placements. One C body uses each module's original
helper and byte addresses. The test produces an integer zero or one;
the 64-bit result reproduces the register transfers before return.

The original direct calls lead to 146 accepted caller sources. The
62 adjusted declarations agree on the result and on the absence of
arguments, and all 62 recompiled objects retain their pinned hashes.


#### Relocation table, child lookup and distance predicate

The [relocation table loop](../../src/levels/01_pokitaru/LEVEL_01_014978.c) rebases populated
entries and returns the number processed. Placing the zero test before
the nonzero store reproduces all 80 bytes at sixteen USA placements.
Its seventeen caller declarations are now consistent with the pointer
and limit arguments, and each caller object retains its pinned hash.

The [child lookup](../../src/levels/01_pokitaru/LEVEL_01_0C0EB8.c) uses the two integer keys
already supplied by accepted callers. An early return for a null outer
key and the separate child-exhaustion return reproduce all 148 bytes
at sixty USA placements.

The [distance predicate](../../src/levels/02_ryllus/LEVEL_02_1654C0.c) compares the two flags
in the observed order. The per-source `-fno-expensive-optimizations`
setting preserves the conditional returns, with 188 exact linked bytes
at its three USA placements.


#### Record offset callback

The [Ryllus callback](../../src/levels/02_ryllus/LEVEL_02_162928.c) rebases the populated
record fields using the original local base address. An empty first
field is left at zero and causes an immediate zero result. Keeping the
check and adjustment together in an inline helper reproduces the
136-byte body at its reviewed USA placement.


#### Checked record links

The [Quodrona callback](../../src/levels/10_quodrona/LEVEL_10_1C7D30.c) adjusts populated record
offsets by the original local base. It clears a checked link when its
target is unavailable. An inline helper that handles the unavailable
target first reproduces all 184 bytes and ten original relocation sites
at the pointer-backed USA placement.

The [Dreamtime callback](../../src/levels/07_dreamtime/LEVEL_07_1B7500.c) reuses the record cursor
for the first four links and retains the original integer loop count.
Its checked link updates reproduce all 192 bytes at the original
pointer-backed USA placement.


### USA list unlink and render mode callbacks

The [list callback](../../src/levels/shared/LEVEL_22_115E18.c) keeps the two null tests
of the previous link. The unsigned-byte return type of the inlined
linked-state test reproduces the decision sequence with the pinned GNU
compiler and assembler at both 68-byte placements.

The [draw mode callback](../../src/levels/16_multiplayer_01/LEVEL_16_14B018.c) shares one C body
across four multiplayer placements, with local bindings for the mode
index. Its prototype agrees with all nine direct call sites. The pinned
GNU compiler with `-fno-expensive-optimizations` and the qualified
`r5900-mfc1` assembler reproduce all 196 bytes at each placement.

### Small front-end bodies and the software double routines

Four retained FRONTEND attempts became exact once each was measured under every accepted profile and assembler rather than only the default pair. The [software double divide](../../src/levels/frontend/FRONTEND_023B70.c) needs the `sdk991111` profile: its retail frame is the 16-byte aligned layout with the return address saved high, which the pinned and `gnu-ee-trial` profiles never emit. The [software double pack](../../src/levels/shared/FRONTEND_0233F8.c) is the GCC 2.95 `fp-bit.c` routine already matched in the boot executable; its C was exact all along but only links 300 bytes with the `ee-frozen` assembler (304 bytes, 15 differing words, with the default one), so the source is listed under that assembler's accepted sources. The [float-to-double conversion](../../src/levels/shared/FRONTEND_024140.c) also needs `sdk991111`: under the pinned profile the same C keeps 14 of 16 words, with the float argument stored to the stack after the argument moves instead of before them. The [colour blend](../../src/levels/shared/FRONTEND_011FD8.c) and the [memory card menu setup](../../src/levels/frontend/FRONTEND_018F68.c) link with `gnu-ee-trial` and the pinned profile respectively.

The software double pack body contains no relocations and matches at its
21 byte-identical USA placements from the one shared source. The frontend
callers now declare the pack's typed pointer and double result consistently.
The other newly accepted bodies in these changes use the frontend placement;
relocation-masked siblings keep their existing status until their local
bindings and complete linked bodies are verified. The twenty level copies of
the memory card menu setup are accepted since 22 December 2026, each in its
own source ([`LEVEL_01_0C8EF8`](../../src/levels/01_pokitaru/LEVEL_01_0C8EF8.c)
is the Pokitaru one).

A sweep of every profile and assembler over a retained attempt costs about a minute and should come before any source change.

The [range lookup](../../src/levels/frontend/FRONTEND_014838.c) at 0x014838 reads the loop bound from memory rather than from a cached local, which lets the compiler hoist the load and keep the copy of the bound that retail has. Inside the loop the next item address is computed before the lower index is incremented; that order gives retail's branch-likely compare with the item assignment in its delay slot.

The [memory card menu setup](../../src/levels/frontend/FRONTEND_016988.c) at 0x016988 needed two source changes. Its mode test is a switch on the mode cast to `unsigned`, which removes the range check and gives the retail compare chain 1, 0, 3 with no jump table. One arm stores the constant 1 through a block-scoped `int one = 1;`: the constant then lives in one register for both the compare and the store, as in retail, instead of being loaded again.

The public GCC 2.95.3 `fp-bit.c` adaptations retain the original licence and
linking exception. The frontend pack uses the unpacked double pointer layout,
and the frontend `__make_dp` caller returns the pack result consumed by the
float-to-double conversion. Caller changes are checked against the original
linked bytes along with the newly accepted functions.

### Front-end menus, module loading and the class dynamic cast

Five more FRONTEND functions link exactly. Each started from a retained attempt that was far off; the shapes that closed them are worth reusing in the same module.

- The [menu input dispatch](../../src/levels/frontend/FRONTEND_0175F8.c) at 0x0175F8 tests two helper results that retail does not merge: writing `!a() || !b()` as one condition shares the failure block, so the source repeats the block for each test. Its page counter wraps against a named constant (`int three = 3;`), which keeps the bound in a register and gives retail's `slt` instead of `slti`.
- The [entry-stack update](../../src/levels/shared/FRONTEND_022C68.c) at 0x022C68 dispatches on `switch ((unsigned int)action)`. The unsigned operand removes the range check, and the compiler emits the linear compare chain 1, 0, 2, 3 that retail has, reusing a register that already holds 1. A small inline helper (`return st->depth != 8;`) gives the `xori` form of the depth test, and each method call reads its entry into a block-local variable, which settles the argument registers.
- The [progress meters](../../src/levels/frontend/FRONTEND_01BFE8.c) at 0x01BFE8 draw both sprites through a small inline wrapper. Retail copies the first and third float arguments into the second and fourth argument registers; only the inlined wrapper's separate parameters reproduce those copies. It needs the `gnu-ee-trial-divpad` profile and the `r5900-mfc1` assembler, and is listed among that assembler's accepted sources.
- The [module header check](../../src/levels/shared/FRONTEND_00FC88.c) at 0x00FC88 relocates a loaded module. Its second loop is written with an index over a pointer advanced past the count word, which gives retail's separate pointer increment and copy. It links exactly with the `ps2eeas` assembler, at 732 body bytes. The following verified zero alignment word earns no credit, and is listed among that assembler's accepted sources. A C declaration with the retail assembler name `memset` preserves the real call and its unsigned size.
- The [class dynamic cast](../../src/levels/shared/FRONTEND_0269E8.c) at 0x0269E8 is the C++ runtime's `__class_type_info::dcast` adapted from public GCC 2.95.3 `gcc/cp/tinfo.cc`. The plain loop over the base table matches under `sdk991111`: the compiler derives the stride-8 offset itself and keeps the object and the index on the stack because it runs out of saved registers. An earlier attempt emulated those stack slots with `volatile` and a hand-stepped offset; neither is needed. The LEVEL_21 copy, the last of its 21 USA placements, is accepted since 22 December 2026 in [`LEVEL_21_142B30`](../../src/levels/15_giant_clank_metalis/LEVEL_21_142B30.c).

### Texture transform stack saves and display-list bindings

[`FlushTexTransform`](../../src/boot/FlushTexTransform__Q34scee3Psp2Guv.c) uses a tag structure assignment
and scalar 128-bit assignments for the aligned display-list data. In the
184-byte USA body the pinned ProDG 2.95.3 compiler's default frame differs in
six words. The source-specific `-fopt-stack` option produces the original
16-byte frame and register saves. One shared C implementation reproduces
the boot entry and [all twenty level bodies](../../src/levels/01_pokitaru/LEVEL_01_0A0AC0.c).
The level objects preserve `db_dlist+0x54` and `g_cntTag` as named imports
alongside their local state, flag and matrix update.

### Exhaust particle registration argument preparation

The three 112-byte USA boot registrations share the sequence for packing
the fields passed to the particle descriptor constructor. Applying the
step-by-step flag calculations from the [matched level registration](../../src/levels/01_pokitaru/LEVEL_01_10E0E0.c)
preserves the order of the independent stride and mode preparations under
the pinned ProDG compiler. Both inputs are unchanged and the boot callers
retain the registered system index.

The ship callback uses a 68-byte stride and has corresponding level
placements. The Clank and Skyboard registrations use a 64-byte stride
and bind identical update code at two addresses.

### File-request cleanup descriptor address

The [file-request cleanup](../../src/levels/frontend/FRONTEND_000478.c) cancels an active
request and closes its descriptor when the close flag is set. The pinned
compiler folds the descriptor field displacement into a symbolic load
inside the call's delay slot. The per-source `gnu-ee-trial-call-field-base` route computes
the object address first and keeps the original field load in the slot.
This reproduces all 88 bytes at each of the 21 USA placements and preserves
each module's flag, descriptor and call bindings. The 24 accepted control
objects from Ryllus retain their original SHA-256 under the trial.

### Waiting for the asynchronous state change

The [state wait](../../src/levels/frontend/FRONTEND_002D50.c) polls state 3, calling the
named `DelayThread(800)` import between reads, then publishes state 4.
The pinned compiler assigns the same symbolic page to its return scratch,
giving three different register fields with otherwise identical code.
Selecting a free argument register after delay-slot scheduling preserves
the retail schedule. Applying the same choice earlier lets the scheduler
move the saved copy and increases the difference. The per-source
`gnu-ee-trial-entry-address` profile links all 104 bytes at 21 USA placements.
The 24 accepted Ryllus control objects retain their original hashes.

### Arrival-state mode change

The [arrival mode setter](../../src/levels/04_metalis/LEVEL_04_1E7520.c) logs a state change,
updates the byte flag at +0x29 and adjusts the per-level count. The Metalis
and Dayni Moon callers supply a state pointer and a signed mode argument.
The logging adapters take a message pointer, a signed code and an unsigned
tag, including the null-message call sites.

The typed C already generates an unsigned byte load. Under the pinned
compiler with `-fno-schedule-insns2`, four words differ: an independent
argument move and return-address save appear in reverse order, and the
byte test uses a different scratch register. The opt-in
`gnu-ee-trial-byte-branch-frame` profile preserves the retail order and
chooses the register overwritten by the non-annulled branch delay slot.
Both 116-byte USA placements link without masking. Twenty-four base
control objects retain the same hashes under the new profile.

### Dayni Moon parent-state reconfiguration

The [Dayni Moon dispatch](../../src/levels/08_dayni_moon/LEVEL_08_199740.c) reads the object's record before
testing the two early-exit states. It either forwards the object's state
or uses the parent's configuration for reinitialization. This form
preserves the record's lifetime across the state calls and the argument
order of the final reinitialization. The unmodified pinned compiler
and GNU EE assembler reproduce all 140 bytes at the single USA placement.

### Multiplayer player binding and a mode-dependent flag update

The [multiplayer binding resolver](../../src/levels/18_multiplayer_03/LEVEL_18_158100.c)
checks whether the current record is still valid and selects a player
record for the same owner when the binding is empty. Its tag predicate
takes the record pointer, which is now explicit in the existing wrapper.
The pinned compiler reverses the roles of the saved registers s2 and s3.
The source-selected `gnu-ee-trial-saved-register-order` profile chooses the
retail allocation order and reproduces the 196-byte USA placement.

The [mode-dependent update](../../src/levels/01_pokitaru/LEVEL_01_04AC48.c) tests and
clears state flags using the current rules and updates the countdown when
the transition does not occur. The source-selected
`gnu-ee-trial-mode-mask-update` profile preserves the retail order of the
two comparison loads and keeps the result of the final mask in the
register used by the store. Both changes rely on the original temporary
registers being dead after their final use. Its twenty USA placements
link all 180 bytes through one shared C body and local rule bindings.

### Indexed gadget slot check

The [indexed slot check](../../src/levels/01_pokitaru/LEVEL_01_024B08.c) compares the
pointer at the selected gadget slot with the statistic lookup result.
Its 148-byte stock build differs in eleven words. The source-selected
`gnu-ee-trial-indexed-call-result` profile prefers an independent
argument move in the branch delay slot and an independent address
calculation in the call delay slot. The original resource and liveness
checks still apply. A dead input register holds the comparison result
until it is copied to the saved return value. Two compiler builds produced
the same binary, all 24 stock control objects remained unchanged, and
the resulting function links exactly in all twenty USA placements.

The retained form of the [timer guard](../../src/levels/01_pokitaru/LEVEL_01_04AA58.c) linked its complete
196-byte interval with the standard profile, with thirteen differing
words beginning at +0x8. Revisit the timer-base lifetime and the shared
zero-return path before retrying it.

### Free-list initialization with a scaled record extent

The [free-list initializer](../../src/levels/shared/LEVEL_01_0F0998.c) and the
[alternate link field](../../src/levels/08_dayni_moon/LEVEL_08_203390.c) share a C implementation with
a layout-specific next-pointer offset. The original near matches covered
all 88 bytes while still differing in nine words. Splitting the layout
reads from count adjustment and pointer arithmetic left seven differing
words near the entry.

The source-selected `gnu-ee-trial-affine-preheader` compiler lets the independent
layout reads precede the address calculations and reuses the dead
offset register for the product. The transformation checks ordinary
non-volatile loads, distinct registers and their last uses. The first
instruction scheduler is disabled only for these two C sources. Two
compiler builds produced the same binary, and 24 unchanged source
controls matched with the transformation both disabled and enabled.
The normal link reproduces 98 placements of the first layout and one
of the alternate layout in the USA release.

### ASCII lowercase copy

The [lowercase copy](../../src/levels/shared/FRONTEND_01C9C0.c) lowers ASCII capitals while
copying up to the measured string bound, writes the terminating NUL,
and returns the following address. Linkinito's retained length-limit
form recovered the loop. Addressing the terminator as `dst[n - 1]`
and returning `&dst[n]` with the first instruction scheduler disabled
reproduces the exit using the pinned GNU EE compiler. All 21 USA
placements link exactly with their `strlen` import. Existing callers
now declare the pointer return type, with identical pinned objects.

### Scaled table index in the sequence callback

The [sequence item callback](../../src/levels/01_pokitaru/LEVEL_01_039AC8.c) reads the selected entry,
looks up its current item and forwards the item with the actor handle.
A relocated function address stored in the sequence owner identifies
each callback placement. Its local call still binds to the original
consumer.

The source-selected `gnu-ee-trial-scaled-table-base` profile changes the scratch
registers of the scaled index and reuses one for the table base after
its last use. The original resource lifetimes and instruction order
are preserved. The first scheduler is disabled only for these sources.
Two independent compiler builds produced the same binary and all 24
control sources retained their object hashes. All twenty USA placements
link the original 76 bytes.

### Giant Clank prompt timer

The [kind-4 callback](../../src/levels/15_giant_clank_metalis/MOBYS/GCS/GCS/LEVEL_15_0F6088.c) starts the prompt timer,
queues a message and clears the prompt flag. The original handler
registration identifies both USA placements. The prompt wrapper
uses the message, signed code and unsigned duration contract of its
existing callers and retains its original object hash.

The source-selected `gnu-ee-trial-static-float-store` profile orders the independent
address calculations around the floating-point store and uses the
alternate scratch register for the final byte clear after the void
call. It preserves the dependency on the symbolic address and the
stack save. Two compiler builds produced the same binary and the 24
control objects remained unchanged. Both USA placements link exactly.

### Typed render and predicate callbacks

The [Dayni Moon render callback](../../src/levels/08_dayni_moon/LEVEL_08_1B3148.c) sets up render
state, draws the enabled parts and restores the original state. Computing
the end pointer before the iteration pointer gives the retail loop under
the pinned compiler.

The [multiplayer predicate](../../src/levels/17_multiplayer_02/LEVEL_17_14F0C0.c) rejects an actor if either
rejection test succeeds. The source-selected `gnu-ee-trial-predicate-return`
profile keeps the saved boolean result across its shared exit. It moves
the zero result into the short-circuit branch's delay slot and replaces
the redundant wide truncation on the path where the second test returns
a boolean. The caller still consumes an `int` predicate.
Two compiler builds produced identical binaries and 24 control objects
kept their pinned hashes.

Both callback addresses are recovered from their original typed
registration calls. Each caller keeps its original relocation name
and object hash with the corrected function-pointer declaration.

### Registered termination relay

The [termination relay](../../src/levels/frontend/FRONTEND_0233F0.c) transfers control to the
accepted local termination entry. A packed data reference identifies
its start in every USA module. The terminal transfer and its delay
slot occupy the entire eight-byte body, and each local target is
the original accepted termination implementation.

The pinned GNU EE compiler reproduces this body with its existing
`-mastra-sibcall` option selected only for the relay sources.
All 21 USA placements link exactly through the shared C implementation.

### Phase-2 timer guard and returned slot address

The [timer guard](../../src/levels/01_pokitaru/LEVEL_01_04AA58.c) ticks the timer after the
initial phase and timer checks. Using the observed phase in the mode
comparison and keeping the mask tests in separate branches reproduces
all 196 bytes at its twenty USA placements with the pinned compiler.

The [slot initializer](../../src/levels/01_pokitaru/LEVEL_01_0B4BB8.c) checks the indexed slot,
writes its value, amount and level, and returns the slot address.
The source-selected `gnu-ee-trial-returned-slot-address` compiler uses the result register
for the static base until both equivalent addresses are computed, then
reuses the second address for the floating store and the pointer result.
The three stores keep their original order. Both compiler builds
produced the same binary, 24 GNU EE trial controls were unchanged and
all sixteen USA placements link exactly. Their C callers now declare
the common pointer result and parameter types with identical objects.

### Local vector field order

The [Dreamtime position transform](../../src/levels/07_dreamtime/LEVEL_07_198960.c) translates the
X and Z coordinates to the origin, transforms that vector and
translates the result back. The local matrix helper and the named
`memset` import retain their original bindings.

The source-selected `gnu-ee-trial-vector-field-order` compiler schedules the two
component calculations in field order and places the final local
store in the call delay slot. It checks the call's register use,
the distinct local stack fields, and the origin of the incoming
vector address before moving a read across a store. Two compiler
builds produced identical binaries and 24 control objects retained
their hashes. The existing caller's declaration now matches the
recovered interface, with the same object hash for both calls.

### Front-end menu branches with exceptions enabled

The USA [memory card menu](../../src/levels/frontend/FRONTEND_0187E8.c) and [save prompt](../../src/levels/frontend/FRONTEND_018CA0.c) reproduce with the pinned GNU EE compiler and per-source `-fexceptions`. With the default flags, the compiler merges the single-predecessor default block into the compare chain. The exception setting keeps that block late in the function, as in retail. Try it when an otherwise matching switch reaches a late default block by a separate branch. The twenty level copies of both bodies are accepted with the same option since 22 December 2026 ([`LEVEL_01_0C87B0`](../../src/levels/01_pokitaru/LEVEL_01_0C87B0.c) and [`LEVEL_01_0C8C28`](../../src/levels/01_pokitaru/LEVEL_01_0C8C28.c) at Pokitaru).

### TargetManager activation and split type checks

The Ryllus [TargetManager activation callback](../../src/levels/02_ryllus/LEVEL_02_1D94A8.c) scans the pool for the first entry with kind type 3. Its class registration and relocated pointer identify the complete 84-byte USA body. Rejecting other non-null kinds before checking whether to store the entry preserves the separate loop branches and delay slots with the pinned profile. The linked result also verifies the pool pointer.

### Shared packet clamp and unsigned byte scan prologue

The [basic packet control helper](../../src/levels/02_ryllus/LEVEL_02_0E28D8.c) uses the same signed clamp as the flagged packet helper. Passing the level and table fields in the measured order reproduces the original 156-byte C body with the pinned profile at twenty USA placements. The address fields and initializer are rebound independently for each module.

The [bounded input scan](../../src/levels/02_ryllus/LEVEL_02_13B290.c) retains the byte accumulator and exits the loop when the two-byte probe reports a repeat. With the measured optimization and scheduling options, its last three differing words only reflect the cap calculation in the prologue. The source-specific unsigned cap profile selects the equivalent immediate comparison and schedules it before the cap's load. Two compiler builds agree, and 24 comparison objects retain their hashes under the same options. Each of the fifteen USA links reproduces its 136-byte body with the original local call.

### Register preference for a loaded indirect call target

The USA [melee hit dispatch](../../src/levels/10_quodrona/LEVEL_10_1738C8.c) passes the damage float and level used by the matching caller. Reversing the equality operands reproduces the duplicate-target check. The only remaining differences with the default compiler were the two scratch registers in the callback-table load and indirect call. The source-specific GNU EE profile gives the single-use call target priority over its single-use table address. Two compiler builds agree, and 24 accepted indirect-call control objects keep their hashes. The original 180-byte USA placement matches.

The [path signature](../../src/levels/03_kalidon/LEVEL_03_10D048.c) (accepted 22 December 2026) is a separate retained witness. The reference and linked C hash each separator as a backslash even when the independent cursor scans ahead over a run. The verified table, null and empty guards, and 132 distinct inputs agree at all twenty USA placements. The pinned GNU EE body with its measured option still differs by 45 words.

### Reloads entering the shared multiplayer flag test

The USA [multiplayer state callback](../../src/levels/17_multiplayer_02/LEVEL_17_150EF0.c) reloads its flag word after the notification call. Two earlier branches also reload the same word in annulled delay slots and enter the shared test. The source-specific GNU EE profile aligns that test and places the first integer argument in the final call guard's delay slot. Both argument registers are unused along the return path. The compiler was rebuilt twice and reproduced the same binary. All 24 accepted comparison objects kept their hashes with the new compiler. The complete 172-byte body matches at the registered USA entry.

### Floating-point padding at the rotation join

The USA [wrapped rotation update](../../src/levels/08_dayni_moon/LEVEL_08_220348.c) calculates the phase in each period branch before joining at the common wrap. The GNU EE assembler links 188 bytes at both placements with one differing branch word at +0x30. With the existing Ps2EeAs route, the join label includes the floating-point hazard nop and all 188 body bytes match. The extra zero word is unreferenced alignment at each placement and is excluded from the body size.

### Slot resets and packet control fields

The USA [slot reset](../../src/levels/16_multiplayer_01/LEVEL_16_0A2450.c) takes the addresses of five state arrays before writing the slot record. Declaring those pointers in their original lifetime order lets the pinned profile reproduce the 156-byte body at all twenty placements.

The USA [packet control helper](../../src/levels/01_pokitaru/LEVEL_01_0E8118.c) calculates its flag first and expresses the second clamp as a signed comparison against minus one. It uses unsigned shifts for the packed fields. The pinned profile reproduces its 180-byte body at all fifteen placements with the original tables and initializer for each module.

### Periodic notification and call argument order

The USA [periodic notification](../../src/levels/01_pokitaru/LEVEL_01_01ACD0.c) toggles the update phase, advances the operation and posts the completion message. The status clear is independent of the argument construction. The measured profile keeps the clear before the first call's argument setup and completes the split immediate in its delay slot. It also schedules the next call's constant argument before the independent halfword load. The compiler checks the argument uses and the status address in RTL before moving instructions. Both compilers agree and 24 control objects retain their hashes. The linked 196-byte body reproduces all twenty USA placements.

### Native shift count in the Bink multiply helper

The USA boot [mult64andshift](../../src/boot/mult64andshift.c) multiplies two unsigned words, shifts the product by the low six count bits, and returns the signed low word. The source retains the mask. The measured `gnu-ee-trial-leaf-multiply-shift` profile folds that mask only for a closed native multiply-and-shift leaf and uses the spare caller-saved return-bank register for the low product. The body reproduces all 48 bytes and both compiler builds and the existing control objects were checked.

### Row-first indexing in the packed bit grid

The USA [packed grid query](../../src/levels/01_pokitaru/LEVEL_01_0A7B30.c) keeps the coordinates and row offset at their original widths and tests a byte mask after checking the bounds. Materializing the grid base before the index calculation preserves its register lifetime. Adding the row offset before the column preserves the operand order. The pinned profile links the complete 136-byte body with its original availability call and grid data at all fifteen placements.

### Loop alignment at a continuation reached after a call

The USA [VisibleObjective update callback](../../src/levels/16_multiplayer_01/LEVEL_16_17DAC8.c) has a
continuation reached by the player and trigger guards and by fallthrough
from the update call. The pinned compiler reaches the same continuation
four bytes early because jump alignment normally applies after a barrier.
The measured, per-source `gnu-ee-trial-fallthrough-latch` profile extends eight-byte
jump alignment to a real loop continuation when a comparison feeds a
conditional backward branch. It skips non-emitting RTL use markers when
checking the preceding call. Two compiler builds agree. The 164-byte
body matches at its original USA entry, and 24 controls retain their
object hashes with both default and eight-byte jump alignment.

### Giant Clank target direction and saved-register order

Both observed callers of the [targeting helper](../../src/levels/15_giant_clank_metalis/LEVEL_15_10D440.c) pass
the actor and a target vector. Forwarding both arguments preserves the
direction calculation before smoothing and rebuilding the right and up
vectors. The existing static-address argument scheduling leaves the
basis and forward pointers allocated to the opposite saved registers.
The source-selected `gnu-ee-trial-static-arg-save-order` profile keeps that scheduler and changes
the allocation preference for the two saved registers. The resulting
128-byte source links exactly in both USA module copies. Both tool
builds agree, and the parent profile keeps its original accepted object.

### Dayni Moon search and update relay boundaries

The 152-byte [search and notification attempt](../../src/levels/08_dayni_moon/LEVEL_08_1AE3A8.c) (accepted 23 December 2026) ends before the separate 28-byte [update relay](../../src/levels/08_dayni_moon/LEVEL_08_1AE440.c). The initializer passes the relay's address to the registration helper through a relocated address pair. The relay links exactly with the pinned tools. Its callee is the level's empty callback, a behavior already covered by equivalent relays. The search attempt retains its separately measured first difference and remains in nonmatching.

### Small USA boot bodies checked in a complete replay (6 December 2026)

A local replay of `SCUS_976.15` at `cc44059b9` linked 17 provisional C
bodies in place of their assembly counterparts. The 2,028 body bytes, the
remaining load bytes and the complete 856,120-byte ELF matched retail.
The boot boundary checker verified each linked symbol and its extent. The
replay used local compiler builds and keeps these bodies provisional pending
the pinned-tool gate.

| Local route | BOOT entries and body sizes |
| --- | --- |
| Rebuilt default GNU EE and GNU assembler | `0x01E644A8` (8), `0x01E65680` (8), `0x01E65EF0` (36), `0x01E66F78` (8), `0x01E7A3E0` (180), `0x01E98B98` (136), `0x01ED4270` (76) |
| Rebuilt default GNU EE with `-mno-check-zero-division` and GNU assembler | `0x01E81690` (108) |
| Rebuilt default GNU EE and Ps2EeAs | `0x01E678A0` and `0x01E67D40` (216 each) |
| Rebuilt `gnu-ee-trial` and GNU assembler | `0x01E70280` and `0x01E720D0` (208 each) |
| `sdk991111` and GNU assembler | `0x01E9CD10` (112), `0x01EA43A0` (100), `0x01EC2800` (120), `0x01ED5680` (140) |
| Rebuilt `sdk991111sq` and GNU assembler | `0x01EBED98` (148) |

Rebuilt `sdk991111loopconstants` locally. Its driver, preprocessor and
compiler hashes differ from the pinned values. Recheck the proposed owners
with the pinned chain and regenerate the boot witness catalogue before
promotion.

### USA BOOT near misses measured on 9 December 2026

These measurements compile one source in isolation and compare it with the retail boot words, masking only the fields that carry a relocation. None of them is gated in a complete-program link yet.

- [`SND_PauseAtrac`](../../src/boot/SND_PauseAtrac__Fbi.c) (accepted 21 December 2026) (0x01E92910, 168 bytes) is exact with the pinned route and no extra flag. The lock test has to be written as "take the lock if it is free, else refuse unless it is ours" (`if (lock < 0) lock = id; else if (lock != id) return 0;`). One combined refusal condition makes the compiler invert the branch and drop the jump to the epilogue, eight bytes short.
- `__sjthrow` (0x01E97258, 376 bytes, [new retained source](../../src/boot/__sjthrow.c) (accepted 23 December 2026)) and the retained [`__sjpopnthrow`](../../src/boot/__sjpopnthrow.c) (accepted 23 December 2026) (0x01E973D0, 280 bytes, unchanged) are exact with `sdk991111` and `-fexceptions`, the route of their 21 accepted REL placements. Declaring `__terminate` `noreturn` in `__sjthrow` costs 16 bytes, so it stays an ordinary declaration there.
- [`YUV_init`](../../src/boot/YUV_init.c) (accepted 21 December 2026) (0x01EACB10, 1,544 bytes) is exact with the pinned route and no extra flag. Three shapes mattered: the table pointers are read through one-member structures aliased to their symbols, so the loops reload them after each store as retail does; the shared shift value and the clamp-table luma index go through one function-wide variable, which gives retail's register choice; and the format 8/9 shifts are written through a local pointer to the first channel slot, with the red left zero store between the red right and green right stores, so that green right is the store left for the branch delay slot.
- [`SIG_CalcCaseInsensitiveSignature`](../../nonmatching/boot/alternatives/SIG_CalcCaseInsensitiveSignature__FPCc_cursor_copy.c) (0x01E8D2E8, 216 bytes): with a separator cursor copied from the text pointer at the top of each iteration, every scheduled instruction, register and branch matches retail. The pinned compiler then adds two short-loop padding nops before the outer branch-likely of the separator scan (224 bytes). Its `mips_r5900_pad_loops` pass counts that loop from the label after the scan load and does not count the three nops it has just inserted for the inner loop, so it sees four words where retail's code has seven. Deleting the two nops gives 216 bytes and 54 of 54 equal words; a pass that counts its own inserted nops should match this function.
- `BLOOM_Upsample` (0x01E7D960, 448 bytes) stays at 73 of 112 words (`gnu-ee-trial`, `ps2eeas`, `-mno-check-zero-division`). The loop counter's decrement follows the second call in the RTL through combine; the first scheduling pass (or, with `-fno-schedule-insns`, the second) moves it above both calls. Moving that one instruction back in the generated assembly makes all 111 body words equal, so the remaining difference is scheduler behaviour across calls rather than source shape.
- `MCPTRANS_UpdateStarStreaks` (0x01E6A1E0, 272 bytes) reaches the size with `ps2eeas` and 64 of 68 words; the 0.698 constant and the x component take each other's float registers. In the allocator both live three instructions with two references, and the constant wins the tie because it is created first.
- `dlib_displist_add_call` (0x01E93E78, 72 bytes) builds a 128-bit tag in registers with 64-bit shifts and ors and stores it with one `sq`. Every available `cc1` rejects the TImode operations needed to express that in C ("unsupported wide integer operation").
- `MCPFONT_DrawTextureSimpleArea` (0x01E676A8, 248 bytes) saves nine registers with `sq`; the pinned route uses `sd`, and `sdk991111sq` emits `sq` with a different slot order and allocation (25 of 62 words).

### USA BOOT `ddct` checked in a complete replay (11 December 2026)

The retained [`ddct`](../../src/boot/ddct.c) (accepted 21 December 2026) source (0x01EB5A78,
588 bytes including the return delay slot) compiles to the exact body with
the rebuilt default GNU EE, `-O2 -G0` and the GNU assembler, with no
per-source flag. The four-byte word that follows is zero alignment before
the first helper at 0x01EB5CC8; no other replacement owns that interval.
Reusing one edge value in both directions of the transform gives the forward
butterfly's register allocation and schedule.

An SN link of this object alone, on master `c0d67ebf7`, reproduces boot
`.text` (498,900 bytes), the file-backed load (809,872 bytes) and the complete
856,120-byte USA BOOT ELF. The linked ELF has a global `ddct` function symbol
at its address and size. The replay used local compiler builds
(`qualifying_tools=false`), so the body stays provisional and earns no C
credit until the pinned-tool gate qualifies it.

### USA level call-graph frontier retries (11 December 2026)

Measured with `tools/level_call_frontier.py` on master `c0d67ebf7`, local
unpinned tools, one placement per masked body:

- [`LEVEL_01.REL:0x18D3A8`](../../src/levels/shared/LEVEL_01_18D3A8.c),
  244 bytes at 19 USA placements, is exact under the pinned compiler. The
  retained attempt stored both volumes in a two-element array (57 of 61
  words). Two separate floats, addressed through two pointer locals, keep the
  first pointer in `$a0` and the retail schedule.
- [`LEVEL_01.REL:0x038E78`](../../src/levels/01_pokitaru/LEVEL_01_038E78.c) (accepted 22 December 2026),
  480 bytes: under `sdk991111` every word after the prologue matches. The
  loop keeps the stride, the compared index and one high half in saved
  registers. That profile spaces the saves 16 bytes apart where retail uses
  doubleword slots, and the pinned profile, with the retail frame, hoists the
  other two high halves instead (18 of 118 words). This is a compiler-route
  question, not a source shape. Settled on 22 December 2026, and by the
  source after all: with `gnu-ee-trial`, a slot pointer that advances with the
  counter replaces the indexed access. Exact at eighteen USA placements.
- [`LEVEL_01.REL:0x07A5C8`](../../src/levels/01_pokitaru/LEVEL_01_07A5C8.c) (accepted 22 December 2026),
  492 bytes, is a [blocker 09](matching-blockers.md#blocker-09) mixed-padding
  case: two nops before the inline square root and the first reciprocal, none
  before the second reciprocal. `gnu-ee-trial-divpad` with `r5900-mfc1`
  reaches 96 of 125 words; the pinned route reaches 90 of 123. Settled on
  22 December 2026 with `gnu-ee-trial`, `r5900-mfc1`,
  `-mno-check-zero-division` and `-g`
  ([debug line labels](#debug-line-labels-and-floating-point-padding-22-december-2026)).
  Exact at twenty USA placements.
- [`LEVEL_01.REL:0x12BF28`](../../src/levels/01_pokitaru/LEVEL_01_12BF28.c) (accepted 22 December 2026),
  464 bytes: 101 of 116 words; only the register assignment of the six-list
  relocation loop differs. Settled on 22 December 2026: the innermost loop
  loads the list base into a typed item pointer, then adds the index. Exact
  at twenty USA placements.
- `LEVEL_01.REL:0x0782C8` is listed as a 100-byte function but is the tail of
  the jump-table body that starts at `0x0781D8`: it uses that body's copies
  of `$a0` and `$a3` without a frame. Treat the two inventory rows as one
  body before attempting either.
- `LEVEL_01.REL:0x0346E8` builds 128-bit constants with `dsll32` and stores
  them with `sq` ([blocker 16](matching-blockers.md#blocker-16)).
- The retained near misses at `0x1394D0`, `0x1842C8` and `0x07C8C0` were
  retried with new forms and did not improve. At `0x07C8C0`, assigning the
  0x100 base before the level test gives the retail instruction order but
  merges the base, the constant 13 and the result into one register
  (67 of 74 words against 72). Two of the three were settled on
  22 December 2026.
  [`LEVEL_01_1842C8`](../../src/levels/01_pokitaru/LEVEL_01_1842C8.c)
  reads the owner pointer before the three clears and passes the table entry
  to `func_183EC8`; it is exact at twelve USA placements.
  [`LEVEL_01_07C8C0`](../../src/levels/01_pokitaru/LEVEL_01_07C8C0.c)
  uses one variable for the converted product and then for the result of
  `func_07C820`, and computes the scale factor in a `do { ... } while (0)`
  macro; it is exact at fifteen.
  [`LEVEL_01_1394D0`](../../src/levels/01_pokitaru/LEVEL_01_1394D0.c) followed
  on the same day: its loop names the slot array and the slot separately.

### USA FRONTEND switch bodies and their level copies (11 December 2026)

Five byte-exact FRONTEND witnesses retained in #462 are accepted at their
FRONTEND placement: `0x0022C0`, `0x00B0A0`, `0x01DAC0`, `0x021D18` and
[`0x0260C0`](../../src/levels/shared/FRONTEND_0260C0.c). Each also occurs
unchanged in all twenty USA level modules. Only `0x0260C0` is placed in the
levels so far: its one local callee is the same shared source in every
module. The others wait for a binding route:

- `0x0022C0` and `0x01DAC0` call helpers whose accepted FRONTEND and level
  sources are written differently, so the callee-control signatures differ.
  Their string constants can already be bound by content.
- `0x00B0A0` calls `0x00AF50` and `0x00EA70`, which are not accepted.
- `0x021D18` reads mutable globals that no accepted control references.

The retained [`FRONTEND_01FDD0`](../../src/levels/frontend/FRONTEND_01FDD0.c) (accepted 22 December 2026)
witness is the same body as the accepted
[`LEVEL_01_131E80`](../../src/levels/01_pokitaru/LEVEL_01_131E80.c). Placing
that one source at the other twenty copies needs controls for its two table
globals, which no accepted body references.

### USA level frontier bodies without a previous attempt (11 December 2026)

Taken from `tools/level_call_frontier.py` on master `c0d67ebf7`, keeping
only bodies with no earlier recorded attempt; local unpinned tools:

- [`LEVEL_17.REL:0x15B820`](../../src/levels/shared/LEVEL_17_15B820.c),
  212 bytes, is exact under the pinned compiler and placed at LEVEL_17 and
  LEVEL_19. Retail reloads the timer after storing the zero bound of the
  clamp; that happens only when the countdown goes through a local
  `float *`, not through a member access. The same body at
  `LEVEL_18.REL:0x167E90` is not placed: the accepted idle-state callee
  there (`LEVEL_18_168EA8`) is written with other data names than its
  LEVEL_17 control, and LEVEL_18 has no other accepted caller to serve as a
  call control. Reconciling the two callee sources would make it placeable.
  Settled on 22 December 2026: the callee is now written in the same form as
  its LEVEL_17 control, and the body is accepted in
  [`LEVEL_18_167E90`](../../src/levels/18_multiplayer_03/LEVEL_18_167E90.c).
- [`LEVEL_06.REL:0x17E108`](../../src/levels/06_challax/LEVEL_06_17E108.c),
  216 bytes, a single placement without calls, is exact under the pinned
  compiler once a dead entry is cleared and fails the call before a live
  one is stored.
- [`LEVEL_17.REL:0x11C7D8`](../../src/levels/17_multiplayer_02/LEVEL_17_11C7D8.c) (accepted 22 December 2026),
  276 bytes: with `r5900-mfc1` (no nop after `mfc1`) and an unsigned loop
  index, 47 of 69 words; only the fade floor differs. Retail compares the
  decremented value with a zero kept in a register from before the loop.
  A conditional expression produces that register but then a conditional
  move; plain and boolean forms test the sign directly. Settled on
  22 December 2026 with `-fno-gcse`: an inline comparison receives pointers to
  the value and to a local zero. Exact at five USA placements.
- [`LEVEL_17.REL:0x153070`](../../src/levels/17_multiplayer_02/LEVEL_17_153070.c) (accepted 22 December 2026),
  400 bytes, reuses the key-search helper of the accepted `LEVEL_17_150C60`
  four times (14 of 100 words). Retail enters the publishing code straight
  from the first three loops and copies through a return register only in
  the fourth; no helper form tried reproduces that mixture. Settled on
  22 December 2026: the inline search sets an entry pointer in each
  iteration, each search has its own result local, and the eight result
  globals are declared as one-element arrays.
- Three short frontier rows are tails of the preceding function, not
  functions: `LEVEL_01.REL:0x0A79BC` (16 bytes), `LEVEL_01.REL:0x1847A8`
  (36 bytes) and `LEVEL_04.REL:0x1C621C` (36 bytes). Each continues its
  predecessor without a prologue. Merge them with that body before any
  attempt.
- [`LEVEL_01.REL:0x15F9B0`](../../src/levels/shared/LEVEL_01_15F9B0.c),
  408 bytes, is exact under the pinned compiler at its LEVEL_01 placement.
  Three source facts decide it. The 20-entry id table is `const`; without it,
  the first entry is no longer kept loaded across the item loop (42 of 102
  words). The id is read into a local before the search. The 20 slots are a
  field at +0x34 of the group passed to the last call. Its 13 other USA
  copies wait for data controls: no accepted body in those modules
  references the id tables or the group. Placing the copies of the
  neighbouring `LEVEL_01_15F8D0`, `15F910` and `15F940`, which use the group,
  would supply one of them.
- [`LEVEL_01.REL:0x039B58`](../../src/levels/01_pokitaru/LEVEL_01_039B58.c) (accepted 23 December 2026),
  376 bytes: control flow and calls match, but retail keeps three induction
  pointers to the same matrix block where ee-gcc combines them, so the frame
  and every saved register differ.
- [`LEVEL_01.REL:0x108B78`](../../src/levels/01_pokitaru/LEVEL_01_108B78.c) (accepted 22 December 2026),
  440 bytes, is another [blocker 09](matching-blockers.md#blocker-09)
  mixed-padding case: two nops before the inline square root and the first
  reciprocal, none before the step division (84 of 110 words on
  `gnu-ee-trial-divpad` with `r5900-mfc1`). Settled on 22 December 2026 with
  `gnu-ee-trial`, `r5900-mfc1` and `-g`. Exact at sixteen USA placements.
- [`LEVEL_01.REL:0x1D7958`](../../src/levels/01_pokitaru/LEVEL_01_1D7958.c) (accepted 22 December 2026),
  472 bytes, 16 of 118 words: the loop constants and store schedule differ.
  Settled on 22 December 2026 with the pinned compiler and `r5900-mfc1`: the
  limits are locals passed to an inline wrap helper that reads the stored
  value back. Exact at thirteen USA placements.
- `FRONTEND.REL:0x006748` is original assembly already classified in
  `config/handwritten_asm.tsv` (the level copy of `customGsSyncPath`, VU0
  macro instructions); `tools/level_call_frontier.py` marks such rows `asm`
  in its screen column. Filter on that column before choosing C work.

A second set of twelve frontier bodies without a previous attempt was
measured the same day:

- Exact and accepted at their single reference placement:
  [`LEVEL_15.REL:0x109AA8`](../../src/levels/15_giant_clank_metalis/LEVEL_15_109AA8.c)
  (368 bytes) and
  [`LEVEL_03.REL:0x19C9F8`](../../src/levels/03_kalidon/LEVEL_03_19C9F8.c)
  (308 bytes) on `gnu-ee-trial`;
  [`LEVEL_02.REL:0x0F0B70`](../../src/levels/02_ryllus/LEVEL_02_0F0B70.c)
  (380 bytes),
  [`LEVEL_06.REL:0x183968`](../../src/levels/06_challax/LEVEL_06_183968.c)
  (220 bytes),
  [`LEVEL_08.REL:0x1E3378`](../../src/levels/08_dayni_moon/LEVEL_08_1E3378.c)
  (316 bytes) and
  [`LEVEL_17.REL:0x150D40`](../../src/levels/17_multiplayer_02/LEVEL_17_150D40.c)
  (428 bytes) on the pinned compiler; and
  [`LEVEL_15.REL:0x0F6D20`](../../src/levels/15_giant_clank_metalis/LEVEL_15_0F6D20.c)
  (364 bytes) on the pinned compiler with `-malign-jumps=3`. The LEVEL_21
  copies of the two LEVEL_15 bodies, at the same offsets, are placed with
  anchored data rows: each unbound symbol sits at the same displacement
  from a symbol referenced by an accepted source placed once in each of
  LEVEL_15 and LEVEL_21.
- A nop before a call after a barrier is an 8-byte label alignment. On the
  pinned compiler it comes from `-malign-jumps=3`, or from the loop-begin
  note of a non-empty `do { ... } while (0)` statement group, which aligns
  the next label. `LEVEL_02_0F0B70`, `LEVEL_06_183968` and `LEVEL_15_0F6D20`
  need the group form; the flag alone pads every such label (81 of 95 and
  46 of 55 words). In `LEVEL_06_183968` the group also stops each slot's
  load from moving above the previous slot's clear.
- `LEVEL_08_1E3378`: the switch tests 2 first only when the machine's
  terminal states 0x40 and 0x80 are listed as empty cases.
- [`LEVEL_10.REL:0x1B1F68`](../../src/levels/10_quodrona/LEVEL_10_1B1F68.c) (accepted 21 December 2026),
  308 bytes, is byte-exact only when `D_00211A74` is read as the first field
  of an aggregate, which keeps its load after the stores of a vector copy;
  as a scalar it is 66 of 77 words. Accepted `LEVEL_10_1B3650` declared it
  as a scalar `int`, so the body stayed retained until 21 December 2026.
  The class callback table names the two bodies as the update and the level
  setup of `ShieldBubble`. Both, and their LEVEL_04 and LEVEL_08 copies,
  link exactly with the global declared as an array of `int`.
- [`LEVEL_04.REL:0x07A640`](../../src/levels/04_metalis/LEVEL_04_07A640.c) (accepted 22 December 2026),
  348 bytes, is a [blocker 09](matching-blockers.md#blocker-09) case: one
  nop before the first division and two before the second; 57 of 87 words
  pinned, 59 on `gnu-ee-trial-divpad`. The same source is exact on the
  unaccepted load-feed and load-writeback padding trials, a regression
  witness for qualifying such a rule. Settled on 22 December 2026: the body is
  accepted at thirteen USA placements on the `gnu-ee-trial-divpad-loadfeed`
  route, which other accepted sources already select.
- [`LEVEL_17.REL:0x151390`](../../src/levels/17_multiplayer_02/LEVEL_17_151390.c),
  412 bytes, was 81 of 103 words with the `ps2eeas` assembler: GCC moves the
  not-found return block next to the epilogue. Resolved on 12 December 2026,
  see below.
- [`LEVEL_06.REL:0x02ED90`](../../src/levels/06_challax/LEVEL_06_02ED90.c) (accepted 22 December 2026),
  420 bytes, 41 of 105 words: retail keeps loads through the actor pointer
  after stores to stack vectors. Only `ps2eeas` expands the 32-bit mask as
  retail does. Settled on 22 December 2026 with `gnu-ee-trial-divpad`,
  `ps2eeas` and `-malign-functions=2`: the position copy, the flat difference
  and the normalization are inline helpers that take float pointers. Exact at
  four USA placements.
- [`LEVEL_15.REL:0x12FE08`](../../src/levels/15_giant_clank_metalis/LEVEL_15_12FE08.c) (accepted 23 December 2026),
  404 bytes, 25 of 101 words: the exit region of the forward walk sits at
  the 20-instruction copy limit of jump threading and is duplicated.

A third set of twelve frontier bodies, of 448 to 564 bytes, was measured the
same day:

- [`LEVEL_01.REL:0x078388`](../../src/levels/shared/LEVEL_01_078388.c),
  536 bytes, is exact under the pinned compiler at all 17 USA placements.
  The state is `unsigned int`; signed, the switch gets a range test
  instead of the retail equality tests.
- [`LEVEL_16.REL:0x1155F0`](../../src/levels/16_multiplayer_01/LEVEL_16_1155F0.c)
  and [`LEVEL_16.REL:0x115860`](../../src/levels/16_multiplayer_01/LEVEL_16_115860.c),
  448 and 460 bytes, are exact at LEVEL_16 with the hint call in a
  `do { ... } while (0)` statement macro. Their LEVEL_17 to LEVEL_20 copies
  wait for data controls, and the LEVEL_20 callee source differs from its
  LEVEL_16 control.
- [`LEVEL_01_12FE40`](../../src/levels/01_pokitaru/LEVEL_01_12FE40.c) (accepted 22 December 2026) retains
  the scalar type established by `LEVEL_01_12F278`. A trial array declaration
  matched the bytes but conflicts with that evidence. Settled on
  22 December 2026: `D_00206F34` is declared as an array of one pointer. That
  is the same four-byte object as the scalar in `LEVEL_01_12F278`, and it
  keeps the load after the velocity stores. Exact at seventeen USA placements.
- [`LEVEL_16_0956D8`](../../src/levels/16_multiplayer_01/LEVEL_16_0956D8.c): a
  helper returning zero on both branches reproduced the bytes. This artificial
  control flow was removed from the contribution until the original cell-type
  lookup was identified. Settled on 22 December 2026: it is the lookup of the
  accepted twin `LEVEL_01_0A6458`, a range check and then the map buffer when
  it is not null. The multiplayer modules have no map buffer; the accepted
  `LEVEL_16_0961C8` addresses the same map from 0.
- [`LEVEL_01_02CEF8`](../../src/levels/01_pokitaru/LEVEL_01_02CEF8.c) (accepted 22 December 2026), 130 of
  141 words with the 16-float copy helper of `LEVEL_01_01A398`: one row load
  is scheduled above two stores. The read-only row table settles it
  ([sound test](#usa-sound-test-and-bounded-scan-source-checks-14-december-2026)).
- [`LEVEL_01_11D330`](../../src/levels/shared/LEVEL_01_11D330.c) (accepted 22 December 2026) (40 of
  128) and [`LEVEL_01_1CEC70`](../../src/levels/01_pokitaru/LEVEL_01_1CEC70.c) (accepted 22 December 2026)
  (31 of 120) differ in register allocation;
  [`LEVEL_01_0A7058`](../../src/levels/01_pokitaru/LEVEL_01_0A7058.c) (accepted 22 December 2026) (18 of
  126) is in the loop-invariant family of `LEVEL_01_0A76A0`. All three were
  settled on 22 December 2026. The first, at twenty USA placements, computes
  the last absolute value of its clamp into a local before the sum, and the
  returned distance before the output point. The second, at sixteen, writes
  the landing step as an inline helper returned from both arms. The third, at
  fifteen, moves the cell read, the bit write and the wait test into inline
  helpers. [`LEVEL_01_0A76A0`](../../src/levels/01_pokitaru/LEVEL_01_0A76A0.c)
  followed on the same day.
- [`LEVEL_01_1A51B8`](../../src/levels/shared/LEVEL_01_1A51B8.c) (accepted 22 December 2026),
  [`LEVEL_01_11F078`](../../src/levels/shared/LEVEL_01_11F078.c) (accepted 22 December 2026) and
  [`LEVEL_01_123560`](../../src/levels/shared/LEVEL_01_123560.c) (accepted 22 December 2026) are
  [blocker 09](matching-blockers.md#blocker-09) mixed-padding cases. Settled
  on 22 December 2026: the first two with `gnu-ee-trial` and `-g`, at twelve
  and twenty USA placements, and the third with the accepted
  `gnu-ee-trial-divpad-division-only` route, at twenty.

Placement follow-up on the same day: the 13 other USA copies of
`LEVEL_01_15F9B0` are placed. The body addresses `D_00393C08` both at its
base and at its slot array (+0x34). The object is REL, so that offset sits
in the instruction immediates, and `apply_local_data` used to compare each
retail HI16/LO16 word with the bare target, which no data row could
satisfy. The check now adds the offset read from the compiled instruction;
the two id tables bind through anchored rows. The targeted gate with all
120 caller and control sources reports 152 placements and 21/21 complete
modules exact. The level
copies of `FRONTEND_021D18` are blocked earlier, at two callees
(`func_008AC0` and `func_0214B8`) whose accepted level sources have other
control signatures than the FRONTEND ones.

Two of these bodies were retried on 12 December 2026:

- `LEVEL_17_151390` is exact with `-fexceptions` on `gnu-ee-trial` and
  `ps2eeas`, with the same statements as the former attempt. The block move
  came from `cygnus_merge_blocks` in `flow.c`, which returns at once when
  exceptions are on; no source ordering reached it. The flag is the one
  [already measured](../gates/level-c-witness.md) for this pass. Test it
  first when the remaining difference is a moved return or exit block.
- `LEVEL_01_02CEF8` stays at 130 of 141 words. Nine single changes do not
  improve it: the angle as a one-element array (130) or through a local
  pointer (130), the rows as a two-dimensional array (130), the menu through
  a local pointer (130), the angle update between the `m[12]` and `m[13]`
  stores (117) or after `m[14]` (15), the matrix copy after the first call
  (40), a local set pointer (31), and `m[14]` stored first (55). The read-only
  row table of 14 December 2026 settles it; the body is accepted since
  22 December 2026.
- `-fexceptions` alone does not resolve `LEVEL_01_02CEF8` (130 of 141),
  `LEVEL_01_1CEC70`, `LEVEL_01_0A7058`, `LEVEL_15_12FE08`,
  `LEVEL_06_02ED90`, `LEVEL_17_153070` or `LEVEL_17_11C7D8`. All of them
  except `LEVEL_15_12FE08` are accepted since 22 December 2026 with the source
  forms described above.

Fifteen retained USA boot bodies became exact, or were found exact, on the same day. They stay in
`nonmatching/boot/` as local witnesses until the pinned boot gate and the
[promotion review](../gates/boot-promotion.md):

- [`MCPTRANS_SHRINK_Render`](../../src/boot/MCPTRANS_SHRINK_Render__Fv.c) (accepted 21 December 2026)
  (1336 bytes) and
  [`MCPTRANS_DREAM_Render`](../../src/boot/MCPTRANS_DREAM_Render__Fv.c) (accepted 21 December 2026)
  (1332 bytes), `gnu-ee-trial`: four stores were rotated. Writing the whole
  direction matrix, one light at a time, before the whole colour matrix
  gives the retail order. 15,000 one- and two-line moves of the interleaved
  form stop two words short.
- [`radcos_no_clamp`](../../src/boot/radcos_no_clamp.c) (accepted 21 December 2026) (1012
  bytes), default route: the former attempt passed the wrong argument to the
  sine between pi/2 and 3pi/4. It is `angle - pi/2`; the value it used is
  only computed in an annulled branch delay slot. One variable per sine
  power settles the last two operand orders.
- No change for `BLOOM_Downsample` (158 of 161 words) with every integer
  type for the alpha-test parameters or with inline wrappers, nor for
  `MCPTRANS_UpdateStarStreaks` (63 of 67) with 432 orders and spellings of
  the position copy and its two comparisons.
- [`MCP_LoadLevelModule`](../../src/boot/MCP_LoadLevelModule__Fi.c) (accepted 21 December 2026)
  (156 bytes), default route: one combined failure test instead of an early
  return and a returned comparison.
- [`rac5_setup_projection_1E89630`](../../src/boot/rac5_setup_projection_1E89630.c) (accepted 21 December 2026)
  (168 bytes), `gnu-ee-trial-divpad`: the attempt swapped the last two call
  arguments.
- [`init_mix_info`](../../src/boot/init_mix_info.c) (accepted 21 December 2026) goes from 55 to
  64 of 66 words with `-mno-check-zero-division`, once the even fraction is
  computed before the flags and the sample size is shifted.
- Unchanged: `BinkAudioDecompress` (69 of 80) over 2,160 declaration,
  assignment and statement orders of the overlap loop; the body at
  01E92FC0 (187 of 198) over 22 forms of the radian conversion, which load
  180 before pi; the pad setup at 01EA38A8 (56 of 61) over 144 orders.
- A replay of every retained boot source with each accepted compiler and
  per-file option found six more exact bodies. Only an option was missing
  for [`DRAW_PostInit`](../../src/boot/DRAW_PostInit__Fv.c) (accepted 21 December 2026) (480
  bytes, `-fno-builtin`) and
  [`func_01EB9E70`](../../src/boot/func_01EB9E70.c) (accepted 21 December 2026) (232 bytes,
  `-fexceptions`). Four had no recorded result:
  [`__frame_state_for`](../../src/boot/__frame_state_for.c) (accepted 21 December 2026) (472),
  [`sceMcSync`](../../src/boot/sceMcSync.c) (accepted 21 December 2026) (196) and
  [`scePadGetState`](../../src/boot/scePadGetState.c) (accepted 21 December 2026) (120) with
  `sdk991111`, and
  [`higIoOpenInternal`](../../src/boot/higIoOpenInternal__FPCciUib.c) (accepted 21 December 2026)
  (180) on the default route.
- [`func_01E66D50`](../../src/boot/func_01E66D50.c) (accepted 21 December 2026) (548 bytes) is
  byte-exact on the default route only when `g_FadeLevel` is read as an
  array element; as a scalar it is 128 of 137 words. Accepted
  `func_01E66B28` declares that address as a scalar `int`, so the form is
  retained and not proposed for promotion.
- [`func_1E8FD40`](../../src/boot/func_1E8FD40.c) (accepted 21 December 2026) goes from 22 to 28
  of 30 words with the list links in their retail order. No gain for
  `func_01EBEC30` (12 of 13) or `func_01ED2220` (12 of 14).
- [`JigglePube`](../../src/boot/JigglePube__FP4PUBE.c) (accepted 21 December 2026) (636 bytes)
  is exact on `gnu-ee-trial` with `-mno-check-zero-division` and `ps2eeas`
  or `r5900-mfc1`. Each loop declares its own counter and jitter values;
  shared across the two loops they swap registers. Try this scoping first
  when sibling loops differ only in register allocation.
- [`GenerateNewPube`](../../src/boot/GenerateNewPube__FP4PUBEUiUif.c) (accepted 23 December 2026)
  goes from 169 to 171 of 173 words on `gnu-ee-trial` with `ps2eeas`. One
  local for the turn, added after the branch, restores the order of the
  hoisted constants. The argument copy and the counter step before the
  `cosf` call remain swapped.
- [`func_01EBB4D8`](../../src/boot/func_01EBB4D8.c) (accepted 23 December 2026) (108 bytes) is
  byte-exact on `sdk991111sq` only with a `volatile` `sOpControls`. The boot
  program never sets the two request flags and no USA module names the
  structure, so the other writer that would justify the qualifier is not
  identified. The retained source keeps the unqualified access without that qualifier.
  Settled on 23 December: the body runs in the worker thread and only clears the
  flags, so another thread sets them ([functions without a symbol](#usa-boot-functions-without-a-symbol-23-december-2026)).
- [`SpiralSphere_Start`](../../src/boot/SpiralSphere_Start__FP12Spiral_GroupPC4VEC3T1UifT1i.c) (accepted 21 December 2026)
  (364 bytes) is exact on `gnu-ee-trial-divpad` with `ps2eeas`. Neither
  change is enough alone: the compiler supplies the division padding and the
  assembler omits the hazard padding before a label. Try this pair whenever
  a floating-point body differs only in padding.
- [`func_01ECAC90`](../../src/boot/func_01ECAC90.c) (accepted 21 December 2026) and its twin
  [`func_01ECC060`](../../src/boot/func_01ECC060.c) (accepted 21 December 2026) (264 bytes each)
  are exact on `sdk991111sq` with `-fno-gcse`.
- `ps2eeas` was then tried on every retained boot attempt with five compiler
  profiles and five options. It found no other new exact body.
