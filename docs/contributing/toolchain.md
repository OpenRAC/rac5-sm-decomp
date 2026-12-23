# Getting the tools

This page says which tool each part of the work needs, where it comes from and how
to get it. The gates pin every tool by SHA-256 in
[`config/boot/compiler_trial.json`](../../config/boot/compiler_trial.json) and
[`config/levels/compiler_trial.json`](../../config/levels/compiler_trial.json).
The GNU tools are rebuilt from public sources with one script; the SN Systems
tools are proprietary and stay your own.

## Quick start

1. Use x86-64 Linux or WSL with Python 3.12, `make`, `patch`, `curl`, `git` and a gcc
   that can build 32-bit programs (`gcc -m32`; on Debian or Ubuntu install
   `gcc-multilib`).
   The complete level C gate also needs Rabbitizer 1.16.2 in the Python
   environment running it for its independent instruction-boundary checks:

   ```sh
   python3 -m venv build/gate-venv
   . build/gate-venv/bin/activate
   python -m pip install rabbitizer==1.16.2
   ```

   This environment stays under the ignored `build/` directory. The synthetic
   source checks do not require Rabbitizer.
2. Build the GNU tools:

   ```sh
   bash tools/compiler/build_gnu_ee.sh
   ```

   It downloads the public GNU EE source archive (`gnu-ee-binutils-gcc-1.1`) and
   bison 1.28 to `build/downloads/` and clones the public snapshot of the SDK
   compiler's sources (`SDK_SOURCE=` names a local clone instead), checks their
   SHA-256 and commit, applies the patches in
   [`tools/compiler/patches/`](../../tools/compiler/patches), refuses to build
   when a patched source does not hash as recorded, and writes each tool to
   `build/toolchain/<selector>/` under the name the gates expect (for example
   `build/toolchain/pinned/{cpp,cc1,as}` and `build/toolchain/gnu-ee-trial/cc1`).
   It ends by printing each binary's SHA-256 next to its pin. It takes a few
   minutes; name selectors (`build_gnu_ee.sh build/toolchain pinned`) to build fewer.
3. Compile C the way the gates do, adding the file's flags from
   [`config/cflags.txt`](../../config/cflags.txt) (a level body's compiler and
   assembler are in [`config/levels/body_sources.tsv`](../../config/levels/body_sources.tsv)):

   ```sh
   build/toolchain/pinned/cpp body.c > body.i
   build/toolchain/pinned/cc1 -quiet -O2 -G0 body.i -o body.s
   build/toolchain/pinned/as body.s -o body.o
   ```

   Three of the per-source options in use need care:

   - `-g` adds debug line labels, which set the padding before `div.s` and
     `sqrt.s` ([measurements](matching-blockers-findings.md#debug-line-labels-and-floating-point-padding-22-december-2026)).
     The gates drop the build directory that `cc1` records with it, so a
     manual build has another object hash and the same code.
   - `-fopt-stack` belongs to `prodg2953`. It selects the stack frame and the
     register saves that most level sources of that route need.
   - `-fsjlj-exceptions` goes with `-fexceptions` for boot sources. It keeps the
     frame table out of the object.

4. Run the gates with `--unpinned-tools` (below), and open a pull request. The
   maintainer runs the qualifying gates with the pinned binaries before merging.

## Rebuilt tools have other hashes

A compiler's SHA-256 depends on the machine that built it (the host compiler and its
version), not only on its sources, and the pinned chain's binaries also embed the
path of the work directory (`WORK`, default `/tmp/rac5-gnu-ee`) in their assertion
messages. The script reproduces the pinned `span5` and `span5b` binaries byte for
byte on the host that built them, and other hashes elsewhere. The pinned `cpp`,
`cc1` and `as`, the trial and SDK compilers and `r5900-mfc1` were built in other
build layouts, so the script's binaries differ from those pins wherever they are
built.

What has to be equal is the output. With `--unpinned-tools`,
`tools/boot_trial_gate.py`, `tools/compile_boot_trial.py` and
`tools/level_c_gate.py` record a compiler or per-source assembler whose SHA-256
differs from its pin instead of refusing it, and still require **every** compiled
object to equal its pinned hash, or an explicitly measured complete-object
alternative for that exact source and route. A rebuilt tool that compiles any accepted source
differently still fails the gate. The report then says `"qualifying_tools": false`
and lists the tools in `unpinned_tools`; such a run checks your work but does not
qualify a match: `tools/progress_status.py --write` refuses its report and
`--refresh-bodies` refuses the option. The SN assembler and linker of the link
step always stay pinned.

For 116 unchanged level sources assembled by the pinned Ps2EeAs 1.8.19.316,
`config/levels/compiler_trial.json` also records measured Wine 10.0 object
hashes in `object_sha256_alternates`. Their Windows and Wine outputs differ
only inside non-loadable `.mdebug`; all other bytes, including code,
relocations, symbols and ELF headers, were compared directly. The Windows
canonical hashes remain in `body_sources.tsv`. Each alternative is bound to
the source's LF hash, compiler profile, assembler and canonical object hash;
an unknown or stale entry fails even during a refresh. The gate uses the real
observed object and digest, and still requires the pinned tools, named import
identities and complete retail modules. No object bytes are normalized.

The Pokitaru body `LEVEL_01_1B3E10.c` also keeps its native Windows hash.
The pinned Ps2EeAs run under Wine 10.0 reproduces a separate recorded hash.
A direct comparison of both objects found differences only in non-loadable
`.mdebug`; the code, relocations, symbols and headers are identical.

## The tools

Counts are accepted sources on 21 November 2026.

| Tool (selector) | Used by | Source | How to get it |
| --- | --- | --- | --- |
| `cpp`, `cc1`, `as` (pinned chain) | the `cc1` of 567 boot and 52,654 level sources; the `as` of 726 boot and 57,848 level sources | the public archive with [`0000-rac5-pinned-base.patch`](../../tools/compiler/patches/0000-rac5-pinned-base.patch) and [`0001-rac5-short-loop-six.patch`](../../tools/compiler/patches/0001-rac5-short-loop-six.patch) | `build_gnu_ee.sh pinned` |
| `span5` assembler | 4 boot sources | the archive with Lombyte's [`0020`](../../tools/compiler/patches/lombyte/0020-gas-absolute-unknown-symbol.patch) and [`0027`](../../tools/compiler/patches/lombyte/0027-gas-inline-float-literals.patch) gas patches and [`0005-rac5-gas-span5.patch`](../../tools/compiler/patches/0005-rac5-gas-span5.patch) | `build_gnu_ee.sh span5` |
| `span5b` assembler | 1 boot source | the archive with `0005` and [`0006-rac5-gas-span5b.patch`](../../tools/compiler/patches/0006-rac5-gas-span5b.patch) | `build_gnu_ee.sh span5b` |
| `gnu-ee-trial` | 7 boot sources, 2,725 level sources | the `cc1` of OpenRAC/rac2-decomp's compiler recipe at `7fccf735`: the archive with `0000` and [`0007-rac5-gnu-ee-trial.patch`](../../tools/compiler/patches/0007-rac5-gnu-ee-trial.patch) ([trial chain](../compiler/compiler-status.md#a-third-gnu-chain-the-pre-patch-trial-cc1)) | `build_gnu_ee.sh gnu-ee-trial` |
| `gnu-ee-trial-divpad` | 1,461 level sources | the pinned chain with [`0002`](../../tools/compiler/patches/0002-rac5-div-pad.patch) and [`0003`](../../tools/compiler/patches/0003-rac5-upstream-saves-divpad.patch), which also reverts the ascending-save edit | `build_gnu_ee.sh gnu-ee-trial-divpad` |
| `gnu-ee-trial-divpad-blockmove` | 250 level sources | `gnu-ee-trial-divpad` with [`0004`](../../tools/compiler/patches/0004-rac5-blockmove-loopcount.patch) | `build_gnu_ee.sh gnu-ee-trial-divpad-blockmove` |
| `gnu-ee-trial-divpad-division-only` | 2 level sources, measured separately | `gnu-ee-trial-divpad` with [`0017`](../../tools/compiler/patches/0017-rac5-divpad-division-only.patch) | `build_gnu_ee.sh gnu-ee-trial-divpad-division-only` |
| `gnu-ee-trial-divpad-mulfeed` | 1 level source, measured separately | `gnu-ee-trial-divpad` with [`0010`](../../tools/compiler/patches/0010-rac5-divpad-mulfeed.patch) | `build_gnu_ee.sh gnu-ee-trial-divpad-mulfeed` |
| `gnu-ee-trial-addu-inplace` | 4 level sources | Pinned GNU EE with [`0016`](../../tools/compiler/patches/0016-rac5-addu-inplace.patch) | `build_gnu_ee.sh gnu-ee-trial-addu-inplace` |
| `gnu-ee-trial-move-order` | 2 level sources, measured separately | the pinned GNU chain with [`0011`](../../tools/compiler/patches/0011-rac5-gpr-move-order.patch) | `build_gnu_ee.sh gnu-ee-trial-move-order` |
| `gnu-ee-trial-static-arg-order` | one measured level source | pinned GNU EE with [0018](../../tools/compiler/patches/0018-rac5-static-argument-order.patch), preferring a static address among equally ranked ready SI argument assignments after reload | `build_gnu_ee.sh gnu-ee-trial-static-arg-order` |
| `gnu-ee-trial-fp-mul-order` | 1 level source, measured separately | `gnu-ee-trial` with [`0019`](../../tools/compiler/patches/0019-rac5-fp-multiply-ready-order.patch) | `build_gnu_ee.sh gnu-ee-trial-fp-mul-order` |
| `gnu-ee-trial-leaf-return-split` | 19 setter sources and 15 caller sources | the pinned chain with [`0020`](../../tools/compiler/patches/0020-rac5-leaf-return-split.patch) | `build_gnu_ee.sh gnu-ee-trial-leaf-return-split` |
| `gnu-ee-trial-call-range-order` | 1 level source, measured separately | the pinned chain with [`0021`](../../tools/compiler/patches/0021-rac5-local-call-range-order.patch) | `build_gnu_ee.sh gnu-ee-trial-call-range-order` |
| `gnu-ee-trial-stride-split` | 1 level source, measured separately | the pinned chain with [`0022`](../../tools/compiler/patches/0022-rac5-stride-temporaries.patch) | `build_gnu_ee.sh gnu-ee-trial-stride-split` |
| `gnu-ee-trial-counter-order` | 1 level source, 2 USA placements | the pinned chain with [`0023`](../../tools/compiler/patches/0023-rac5-counter-before-symbolic-read.patch) | `build_gnu_ee.sh gnu-ee-trial-counter-order` |
| `gnu-ee-trial-fp-join-store` | one Quodrona level body | alias-checked floating-point join store [`0034`](../../tools/compiler/patches/0034-rac5-fp-join-store.patch) | `build_gnu_ee.sh gnu-ee-trial-fp-join-store` |
| `gnu-ee-trial-indexed-bound` | 19 level sources, 20 USA placements | the pinned chain with [`0033`](../../tools/compiler/patches/0033-rac5-indexed-bound-order.patch) | `build_gnu_ee.sh gnu-ee-trial-indexed-bound` |
| `gnu-ee-trial-callback-result` | 15 level sources, 15 USA placements | the pinned chain with [`0032`](../../tools/compiler/patches/0032-rac5-callback-result-preference.patch) | `build_gnu_ee.sh gnu-ee-trial-callback-result` |
| `gnu-ee-trial-scaled-load-address` | 19 level source | the pinned chain with [`0030`](../../tools/compiler/patches/0030-rac5-scaled-load-address.patch) | `build_gnu_ee.sh gnu-ee-trial-scaled-load-address` |
| `gnu-ee-trial-loop-cursor-first` | 1 level source | the pinned chain with [`0031`](../../tools/compiler/patches/0031-rac5-loop-cursor-allocation.patch) | `build_gnu_ee.sh gnu-ee-trial-loop-cursor-first` |
| `gnu-ee-trial-branch-immediates` | 1 level source | the pinned chain with [`0028`](../../tools/compiler/patches/0028-rac5-branch-immediates.patch) | `build_gnu_ee.sh gnu-ee-trial-branch-immediates` |
| `gnu-ee-trial-latch-increment` | 12 level source | the pinned chain with [`0029`](../../tools/compiler/patches/0029-rac5-latch-increment.patch) | `build_gnu_ee.sh gnu-ee-trial-latch-increment` |
| `gnu-ee-trial-mixed-arg-clear` | 2 level sources, 2 USA placements | the pinned chain with [`0027`](../../tools/compiler/patches/0027-rac5-mixed-argument-clear-order.patch) | `build_gnu_ee.sh gnu-ee-trial-mixed-arg-clear` |
| `gnu-ee-trial-epilogue-store` | 19 level sources, 20 USA placements | the pinned chain with [`0026`](../../tools/compiler/patches/0026-rac5-epilogue-store.patch) | `build_gnu_ee.sh gnu-ee-trial-epilogue-store` |
| `gnu-ee-trial-callback-load` | 2 level sources | the pinned chain with [`0024`](../../tools/compiler/patches/0024-rac5-callback-load.patch) | `build_gnu_ee.sh gnu-ee-trial-callback-load` |
| `gnu-ee-trial-fp-store-base` | 1 level source | the pinned chain with [`0025`](../../tools/compiler/patches/0025-rac5-fp-store-base.patch) | `build_gnu_ee.sh gnu-ee-trial-fp-store-base` |
| `gnu-ee-trial-arg-clear` | 1 level source, measured separately | the pinned GNU chain with [`0012`](../../tools/compiler/patches/0012-rac5-arg-clear-delay.patch) | `build_gnu_ee.sh gnu-ee-trial-arg-clear` |
| `gnu-ee-trial-p2align` | 16 multiplayer level sources | the pinned sources with the assembler alignment probes retained in `auto-host.h` | `build_gnu_ee.sh gnu-ee-trial-p2align` |
| `gnu-ee-trial-divpad-loadfeed` | 3 level sources, measured separately | `gnu-ee-trial-divpad` with [`0013`](../../tools/compiler/patches/0013-rac5-divpad-loadfeed.patch) | `build_gnu_ee.sh gnu-ee-trial-divpad-loadfeed` |
| `gnu-ee-trial-divpad-loadwriteback` | 1 level source, measured separately | `gnu-ee-trial-divpad-loadfeed` with [`0014`](../../tools/compiler/patches/0014-rac5-divpad-loadwriteback.patch) | `build_gnu_ee.sh gnu-ee-trial-divpad-loadwriteback` |
| `sdk991111` | 172 boot sources, 1,105 level sources | Sony EE-GCC 2.9-ee-991111-01: the GPL sources of the SDK's GNU toolchain in the public snapshot [SSXModding/ps2-ee-toolchain](https://github.com/SSXModding/ps2-ee-toolchain) at `b595ded`, with [`sdk/bison-grammar.patch`](../../tools/compiler/patches/sdk/bison-grammar.patch), built like OpenRAC/rac2-decomp's `tools/compiler/sdk/build.py` | `build_gnu_ee.sh sdk991111` |
| `sdk991111sumstore` | 1 level source | `sdk991111` with [`0015`](../../tools/compiler/patches/0015-rac5-sdk-sumstore-padding.patch) | `build_gnu_ee.sh sdk991111sumstore` |
| `sdk991111sync`, `sdk991111sq`, `sdk-divpad` | 3 boot and 40 level, 2 boot, 10 boot sources | `sdk991111` with [`rac5-sync`](../../tools/compiler/rac5-sync), [`rac5-sq`](../../tools/compiler/rac5-sq) or `0002` | `build_gnu_ee.sh` with that selector |
| `sdk991111cxx` | the C++ runtime bodies that its pin lists | `cc1plus` of the same snapshot and recipe as `sdk991111`, configured with `--enable-languages=c,c++`; unmodified | `build_gnu_ee.sh sdk991111cxx` |
| `r5900-mfc1` assembler | 271 level sources | the pinned chain's assembler with [`0008-rac5-gas-r5900-mfc1.patch`](../../tools/compiler/patches/0008-rac5-gas-r5900-mfc1.patch), the assembler of OpenRAC/rac2-decomp's recipe at `e07c4844`, and [`0009-rac5-gas-r5900-generic-dli.patch`](../../tools/compiler/patches/0009-rac5-gas-r5900-generic-dli.patch) | `build_gnu_ee.sh r5900-mfc1` |
| `ee-sdk` assembler | 59 boot sources | GNU assembler 2.9-ee-991111; the pinned binary is distributed in decomp.me's public `ee-gcc2.9-991111-01` archive. The public source rebuild and `span5` have measured differences and are not interchangeable with it. | extract the exact binary as described below |
| `ee-frozen` assembler | 3 level sources | a privately recovered EE assembler, whose sources are not public; the public archive's own assembler, unpatched, assembles these three sources to the same objects (12 November 2026) | `build_gnu_ee.sh ee-frozen` builds that equivalent |
| `ee-delay-swap` assembler | `sceCdRead`, `func_01ED2220` and `func_01ED2340` | the public archive's own assembler with [`0063-rac5-gas-delay-slot-swap.patch`](../../tools/compiler/patches/0063-rac5-gas-delay-slot-swap.patch). It moves an instruction into the delay slot of the next branch, as the retail disc and kernel libraries do and retail libm does not, so it replaces no other assembler. | `build_gnu_ee.sh ee-delay-swap` (the same bytes for every `WORK`) |
| `prodg2953` | 79 boot sources; on 22 December 2026, 118 boot and 146 level sources | SN Systems ProDG for PlayStation 2 3.01 | your own copy |
| `ps2eeas` (Ps2EeAs 1.8.19.316) | 50 boot and 216 level sources, the assembly baselines | SN Systems ProDG 2.0 | your own copy |
| `ps2eeas301` (Ps2EeAs 1.9.25.758) | `BinkOpen`, `RAD_IOPStartUp` and `func_01EAE198`, no other source | SN Systems ProDG 3.01 (`usr/local/sce/ee/gcc/ee/bin`) | your own copy |
| SN linker (`ee-ld.exe`) | the gates and the assembly baselines | SN Systems | your own copy |
| `prodg2953cxx` | C++ (`.cc`) sources | `cc1plus.exe` of the same ProDG 3.01 package | your own copy |
| `r5900-loop6` assembler | sources of the [common command line](../compiler/compiler-status.md#one-command-line-for-the-level-code-c-and-short-loops-22-december-2026) | the pinned chain's assembler with [`0008-rac5-gas-r5900-mfc1.patch`](../../tools/compiler/patches/0008-rac5-gas-r5900-mfc1.patch) and [`0059-rac5-gas-r5900-loop6.patch`](../../tools/compiler/patches/0059-rac5-gas-r5900-loop6.patch) and [`0062-rac5-gas-r5900-sqrt-operand.patch`](../../tools/compiler/patches/0062-rac5-gas-r5900-sqrt-operand.patch) | `build_gnu_ee.sh r5900-loop6` |
| `gnu-ee-trial-stack-slots` | sources with a stack parameter and saved registers | the pinned chain's compiler sources without `0001`, with [`0061-rac5-sn-code-generation.patch`](../../tools/compiler/patches/0061-rac5-sn-code-generation.patch), mostly from OpenRAC/rac-sac-decomp at `9cb63047` | `build_gnu_ee.sh gnu-ee-trial-stack-slots` |

The division-only selector maps its compiler build path to a fixed prefix. Its GCC pin can be reproduced in different build directories with the same host toolchain.

For the boot gate, `--extra-bin gnu-ee-trial=DIR` takes a directory that holds
`build/toolchain/sdk991111/xgcc`, `build/toolchain/pinned/cpp` and
`build/toolchain/gnu-ee-trial/cc1`; the level gate takes the `cc1` alone
(`--extra-cc1 gnu-ee-trial=build/toolchain/gnu-ee-trial/cc1`). The SDK compilers'
directories serve `--extra-bin` as they are (`--extra-bin
sdk991111=build/toolchain/sdk991111`).

A gate compiles every accepted source, so it needs every route that some source
selects. With the script's tools, the level C gate needs only your own SN tools
(`Ps2EeAs`, the linker and the `cc1.exe` of ProDG 3.01); the boot gate also needs
the exact `ee-sdk` assembler below. Writing and compiling new C needs only the pinned
chain; say in the pull request which tools you used.

## Starting the Windows tools without interop

In WSL every call of an SN tool goes through Windows interop: a new Windows
process and file access across the two systems. `--windows-runner PATH` starts
the same pinned binaries through [wibo](https://github.com/decompals/wibo), a
loader for Windows command-line programs, in the boot gate, the level gate and
the preflight. The option is off by default. Measured on 22 December 2026 on one
laptop, a small link took 0.72 s through interop and 0.01 s through wibo.

The loader is pinned (`windows_runner` in
[`config/boot/compiler_trial.json`](../../config/boot/compiler_trial.json)), and the
pin lists the tools it may start: `cc1.exe`, `cc1plus.exe` and the driver of ProDG
3.01, and the linker. Their outputs are identical to native Windows runs. A run with
the pinned loader may qualify matches: every object is still compared with its
recorded hash and every link with the retail bytes, so the loader cannot create a
match. The gate reports record it. Ps2EeAs 1.8.19.316 always starts natively: it
writes uninitialized memory into the unloaded `.mdebug` section, so its complete
object depends on the host.

## Exact ee-sdk assembler

The [decomp.me compiler release](https://github.com/decompme/compilers/releases/tag/compilers)
provides [ee-gcc2.9-991111-01.tar.xz](https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.9-991111-01.tar.xz).
Its `ee/bin/as` has exactly the SHA-256 already pinned for `ee-sdk`:
`296af123052ee39d175e5b3254102aafca105d4f6e975b351a13867f59b04019`.
On 13 November 2026, it also reproduced all 42 pinned objects in the
`sdk991111 as=ee-sdk` subset using the pinned SDK compiler. That subset test is
not a complete boot gate. A subsequent complete run with this assembler, the
public rebuilt compilers and the contributor's SN tools reproduced all 713
campaign objects and the entire 856,120-byte boot ELF. That run used
`--unpinned-tools` and reported `qualifying_tools: false`; it does not qualify
new matches or replace the maintainer's run with pinned tools.

On Linux or WSL, download the archive and extract only that assembler:

```sh
mkdir -p build/downloads build/toolchain/ee-sdk
curl -fL https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.9-991111-01.tar.xz \
  -o build/downloads/ee-gcc2.9-991111-01.tar.xz
echo 'ed684fd98f89d36b0121caab311052089103e3b36241fcef4338cc9ea41c75b8  build/downloads/ee-gcc2.9-991111-01.tar.xz' | sha256sum -c -
tar -xOf build/downloads/ee-gcc2.9-991111-01.tar.xz ee/bin/as \
  > build/toolchain/ee-sdk/ee-as-sdk
chmod +x build/toolchain/ee-sdk/ee-as-sdk
echo '296af123052ee39d175e5b3254102aafca105d4f6e975b351a13867f59b04019  build/toolchain/ee-sdk/ee-as-sdk' | sha256sum -c -
```

Pass `--as-bin ee-sdk=build/toolchain/ee-sdk` to the boot gate, alongside its
other required tool arguments. Keep both the archive and binary under ignored
`build/`; neither belongs in a commit. Rebuilt compilers still need
`--unpinned-tools` when their hashes differ: obtaining this exact assembler
does not qualify the other tools or replace the complete-program checks.

## ProDG standard headers

A compiler-only ProDG package may omit `stddef.h` and `stdarg.h`, which the
`__svfscanf` witness needs in addition to the two public newlib include paths
already listed in `config/cflags.txt`. The generic GNU headers are available
in [GCC 2.95.3's ginclude directory](https://github.com/gcc-mirror/gcc/tree/7f236610e99c7a11fb18f056b6446b3c7c40979c/gcc/ginclude).
These are GCC headers, not Sony platform headers or SDK samples.

If those files are missing, put `stddef.h`, `stdarg.h` and its MIPS companion
`va-mips.h` from that exact commit under the ProDG libexec directory's `include/`
subdirectory (`lib/gcc-lib/ee/2.95.3/include/`). The gate's existing `-B` path
then finds them without changing the source or its configured flags. Their
SHA-256 values are:

```text
23ed59b27cda4de82a312f98e85a258f29d61711beb873a42a1f8404558894ae  stddef.h
ddef04fd12bf68996cd5f0b4dc14f0a9b32b971db663f11eb8a90eadb982a3dc  stdarg.h
2610e1591656a950ccf3e2bd0a751f5819c7d852ddca0705158e0700589a14e0  va-mips.h
```

This setup reproduced `__svfscanf`'s current complete object pin with the
pinned ProDG tools and exact `ee-sdk` assembler. Avoid globally exporting a
DrvFs `CPATH` or `C_INCLUDE_PATH` to the whole mixed-host gate: the old 32-bit
Linux preprocessors can fail to stat it with `Value too large for defined data
type`. Install the headers for the Windows compiler instead, and leave the
Linux compiler environment unchanged. Keep downloaded headers and tool
installations private; do not add them to the repository.

## Where the patches come from

`0000-rac5-pinned-base.patch` turns the public archive into the exact sources of the
pinned chain: Lombyte's `sce-991111b` stack and the source edits of
OpenRAC/rac2-decomp as of October 2026, which the RAC2 history does not keep at this
state. It reproduces the recorded `mips.c` (`c76c0bec…`), `mips.h` (`52f470a0…`) and
the pinned assembler's `tc-mips.c` (`b22dfff8…`), so it keeps a few RAC2 comments
in French. `0007` gives the four `gcc` sources of OpenRAC/rac2-decomp's compiler
recipe at its public commit `7fccf735` (its `build.sh` checks the same hashes) and
`0008` the `tc-mips.c` of its recipe at `e07c4844`: an `mfc1` that is exempt from
the coprocessor-load delay on the R5900. That `tc-mips.c` (`35a06b9a…`) also keeps
the pinned base's top-down rule for 64-bit `dli` immediates, which the pinned
`r5900-mfc1` binary does not apply to every value. For `dli $2,0x0ffffffffffffffe` the retail code and the
recorded objects have GNU's generic `li -1; dsll 5; dsrl 4`, while the rule emits an
`ori`/`dsll` chain. `0009` removes the rule from this assembler only, giving
`afc3bc78…`. With it, a rebuilt `r5900-mfc1` assembles all 217 sources of its route to
their recorded objects; without it, the 21 `sdk991111` sources of the route differ
(measured 26 November 2026). The base assembler keeps the rule.

On 27 November 2026, the recipe was rebuilt and checked against all **271**
currently selected level sources: the 54 additions since that measurement and
all 217 earlier sources. Each source used its pinned preprocessor and compiler,
its recorded profile and per-source flags, and the rebuilt assembler. All 271
complete relocatable objects reproduce their recorded SHA-256, with no source,
flag or object-pin changes. The patched `tc-mips.c` hashes to `afc3bc78…`.
The rebuilt assembler hashes to
`9db50d602586c5584a7e5a4ddbe91c9a0b2dfcbc989bb6810eefe617b7a77124`,
which differs from the existing binary pin: this is an object-regression check
with `qualifying_tools: false`, not a new matching qualification or a complete
module/linker gate. The existing pinned assembler remains unchanged. This
measures the current sources, not every possible 64-bit immediate expansion.

`0004` was written against a copy whose
surrounding lines moved, so the script applies it with fuzz 3 and checks the result.
`0005` and `0006` are this project's R5900 assembler rules: short-loop
padding to a five-word target-to-branch span, the load-to-base `nop` at a branch
target, the `dli` form of `Ps2EeAs` and a `jal` that does not suppress the padding.
`0059` is this project's too: the loop, label and constant rules of the SN assembler
([evidence](../compiler/compiler-status.md#one-command-line-for-the-level-code-c-and-short-loops-22-december-2026)).
`0062` corrects the opcode table of that assembler: `sqrt.s` and `rsqrt.s` read `$ft`.
`0061` gives the GNU compiler the code generation of the SN compiler and the save slots
of functions with stack parameters. Most of it is the work of llesieur99 in
OpenRAC/rac-sac-decomp (`docs/toolchains/linelabels.patch` and `linelabels-init.patch`
at commit `9cb630478e34947a475239822a23909736d398c2`); the header of the patch lists
what comes from there and what was added here.
`sdk/bison-grammar.patch` is the one of RAC2's SDK compiler recipe: it adds the type
tag of four mid-rule actions in `gcc/c-parse.in`, which newer bisons require, and
changes no generated code.
The build script lists the hash of every patched source it checks.

The SDK compiler's sources are GNU GCC and binutils as Cygnus modified them for the
SDK, under the GPL: their files carry the FSF GPL notices and the trees their
`COPYING` files. The snapshot holds those GPL toolchain trees only, no SDK
libraries, headers or samples. The script fetches them and builds them locally:
none of their source, and no binary, is in this repository.
