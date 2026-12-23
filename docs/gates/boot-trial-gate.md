# Reproducible boot C trial gate

The pinned [compiler trial](../../config/boot/compiler_trial.json) identifies the
locally reconstructed GNU EE `cpp`/`cc1`/`as` binaries by SHA-256, the
RAC5-only short-loop patch, and the exact `-O2 -G0` flags. It is accepted
**only for its reviewed boot placements** under the full loaded-byte criterion
([scope](boot-match-scope.md)); the original compiler is not identified.
The reviewed sources are in `src/boot/`, the profile lists them explicitly in
`accepted_sources`, and the campaign enumerates the same set in
`ACCEPTED_SOURCES`. Every other body remains under `nonmatching/`.

The pinned 2.9 preprocessors read a line continuation as a backslash followed
by a line feed, so a CRLF checkout turns it into `stray '\' in program` on any
body with a macro continuation. `.gitattributes` pins `*.c`, `*.cc` and `*.h` to LF for
that reason; a Windows checkout without it cannot reproduce the gate.

The current campaign contains 1,687 compiler-produced C objects. Its verified
catalogue records 1,687 bodies (475,304 compiled bytes plus 3,212 zero alignment
bytes). Of these, 1,687 reviewed placements supply 475,304 accepted C bytes.
`tools/progress_status.py` regenerates the accepted totals; an object match
alone does not grant C credit.
Per-source compiler and options measured for one file are listed in
[`config/cflags.txt`](../../config/cflags.txt) and applied by the gate; the profile
keeps its global flags. Another pinned compiler handles 867 objects: 419 use SN
ProDG 3.01 `ee-gcc2953`
([route P](../compiler/compiler-status.md#a-second-pinned-compiler-route-p)),
six its C++ compiler, 347 use Sony SDK `2.9-ee-991111`
([route Q](../compiler/compiler-status.md#the-sony-sdk-compiler-route-q)), six
its C++ compiler, 12 use its division-padding profile, ten its quadword
profile, four its synchronization profile and one its loop-constants profile.
Of the GNU trial profiles, 33 objects use the pre-patch profile, 18
`gnu-ee-trial-divpad`, five `gnu-ee-trial-debug-break`, three
`gnu-ee-trial-stack-slots`, two `gnu-ee-trial-divpad-blockmove` and one
`gnu-ee-trial-leaf-multiply-shift`. Another pinned assembler handles 513
objects.

A boot source can be C++: list its owner in `CXX_SOURCES`
(`tools/boot_c_campaign.py`), name the file `<owner>.cc` and select `prodg2953cxx` in
`config/cflags.txt`. The ProDG driver then runs `cc1plus`, and the gate applies the
[C++ rules](../compiler/compiler-status.md#one-command-line-for-the-level-code-c-and-short-loops-22-december-2026)
of the level sources. The C++ runtime bodies with exception regions select `sdk991111cxx`
and carry `unwind=True` in the campaign table: their exception tables and frame records are
compared with retail before the link. `as=r5900-loop6` selects the GNU assembler with the loop rule
described there. On 23 December 2026, 12 boot sources are
C++ and 262 use `as=r5900-loop6`.

Both original and preprocessed C inputs must pass `tools/c_source_policy.py`:
no instruction assembly or fixed registers outside the
[reviewed EE helpers and the marked sites](boot-match-scope.md), and no raw
instruction words at all. The standalone
linking campaign also checks its source inputs. Hybrid experiments are kept
privately and excluded from the C substitutions; their original intervals stay
in the assembly baseline. C may still call platform services normally. A PC port
will need platform-specific service implementations, a separate task from proving
the original PS2 bytes.

With your own lawful copy of the pinned USA boot and matching local tools,
run this in WSL from the repository checkout. The compiler intermediates must
be on WSL's **Linux filesystem**; the SN executables can run through WSL's
Windows interop when that is available:

```sh
python3 tools/boot_trial_gate.py baserom/SCUS_976.15 \
  --cpp build/toolchain/pinned/cpp --cc1 build/toolchain/pinned/cc1 --as build/toolchain/pinned/as \
  --assembler /mnt/c/path/to/Ps2EeAs.exe \
  --linker /mnt/c/path/to/ld.exe \
  --extra-bin prodg2953=/mnt/c/path/to/ProDG/usr/local/sce/ee/gcc/bin \
  --extra-bin sdk991111=build/toolchain/sdk991111 \
  --extra-bin sdk-divpad=build/toolchain/sdk-divpad \
  --extra-bin sdk991111sync=build/toolchain/sdk991111sync \
  --extra-bin sdk991111sq=build/toolchain/sdk991111sq \
  --extra-bin prodg2953cxx=/mnt/c/path/to/ProDG/usr/local/sce/ee/gcc/bin \
  --extra-bin gnu-ee-trial=/home/you/rac5-gnu-trial \
  --extra-bin gnu-ee-trial-stack-slots=/home/you/rac5-gnu-trial-stack-slots \
  --as-bin ee-sdk=/path/to/ee-sdk-assembler \
  --as-bin ps2eeas=/mnt/c/path/to/ProDG/ee/bin \
  --as-bin ps2eeas301=/mnt/c/path/to/ProDG-3.01/usr/local/sce/ee/gcc/ee/bin \
  --as-bin r5900-loop6=/path/to/r5900-loop6-assembler \
  --as-bin ee-delay-swap=build/toolchain/ee-delay-swap \
  --as-bin span5=build/toolchain/span5 \
  --as-bin span5b=build/toolchain/span5b \
  --output-dir /home/you/rac5-boot-trial
```

`tools/compiler/build_gnu_ee.sh` rebuilds `cpp`, `cc1`, `as`, `span5`, `span5b`,
the `gnu-ee-trial` `cc1` and the four SDK compilers from public sources; [getting the
tools](../contributing/toolchain.md) also says what the `gnu-ee-trial` stage
directory holds. A rebuilt binary has another SHA-256 than its pin (only `span5`
and `span5b` match, on the host that built their pins, and the
`gnu-ee-trial-debug-break` `cc1` built in the script's default work directory):
add `--unpinned-tools`, and the gate records each differing compiler or per-source
assembler instead of
refusing it, still requires every object hash below, and reports
`"qualifying_tools": false`. Such a run checks a change; the maintainer's run with
the pinned tools qualifies it. `--windows-runner PATH` starts the ProDG 3.01 tools and
the linker through a pinned loader instead of interop
([details](../contributing/toolchain.md#starting-the-windows-tools-without-interop)).

The command checks the patch and tool identities, copies each public C source
to the Linux work directory, compiles **every campaign object**, and requires
their object hashes to match the measured campaign. Fifty-two objects assembled by
`as=ps2eeas` have two explicitly pinned whole-object SHA-256 values. The
December 2 controls reproduced the 27 original pins by comparing the
bits that vary across measured Windows, Wine and WIBO outputs.
Every difference was inside non-loadable `.mdebug`. The assembler binary,
assembly input, code and relocations were identical. The gate uses the
unmodified objects and accepts only the listed whole-object hashes. The assembler
of ProDG 3.01 (`as=ps2eeas301`) serves only the sources that its pin lists: they
have loops whose retail padding no other pinned assembler gives. It also writes
uninitialized memory into `.mdebug`, one or two bytes in the listed objects, so
run the gate from a minimal environment. `--extra-bin
SELECTOR=DIRECTORY` gives the directory holding one pinned extra compiler,
named by the selector that uses it and required exactly when the campaign's
`config/cflags.txt` selects it for a boot object; level-only routes are
validated by the level gate. The boot gate checks the selected compiler's
driver, `cpp` and `cc1` hashes. For `sdk991111sq`, the `cc1` built by the
public recipe with GCC 12.2.0 on Debian 12 is also pinned. Use it with the
existing pinned driver and preprocessor. All six objects on this route must
still reproduce their recorded hashes. Each
pin states the host its driver runs on. SN ProDG 3.01 (`prodg2953`) is a
Windows driver: it is staged in the Windows-visible ignored
`build/boot-prodg-stage/` and reached through WSL's Windows interop. The Sony
`2.9-ee-991111` SDK compiler (`sdk991111`) is a Linux driver, and its 32-bit
front end cannot stat a DrvFs path, so it is staged under `--output-dir`,
which must therefore be on the Linux filesystem for either route; a pin may
also name its own staging directory, or `--extra-stage SELECTOR=DIRECTORY`
overrides it. The pinned GNU assembler handles 1,174 objects; the remaining 513
use their declared, hash-pinned per-source assembler. The compiler step
exports only the objects to
ignored `build/boot-compiled-objects/`, then checks the committed boot symbol
and DVP metadata, links the objects into the complete private boot assembly,
and rechecks every candidate body boundary the catalogue records. It requires exact boot
`.text` (**498,900/498,900**), raw `PT_LOAD` (**809,872/809,872**), entry,
program header and BSS placement. It then regenerates the ELF container from
[`config/boot/elf_layout.json`](../../config/boot/elf_layout.json) and the DVP
catalogue, and requires exact full-file SHA-256 (**856,120/856,120 bytes**).
Witness counts come from the verified boundary catalogue, not a second frozen
compiler-profile counter. The `exit` column records the observed terminal transfer:
`call` does not establish that its callee never returns or qualify a function boundary.
The non-code loaded sections still come
from the user's pinned boot; generated game-derived material and tool binaries
are never committed.

The result is in ignored `build/boot-trial-gate/report.json`. A passing report
has `status: "passed_boot_only"`, `raw_load_and_header_exact: true`,
`whole_elf_exact: true`, `counted_matches: 1687` and `counted_bytes: 475304`.
The counted bytes are each accepted source's compiled `body_bytes`. A complete
body may have one following zero word supplied by the linker's `ALIGN(8)`;
the boundary catalogue verifies the retail zeros and direct-flow/label safety,
and that word earns no C credit. An address-named body with this alignment
requires an independent direct caller or an address that the program keeps
([entry evidence](boot-promotion.md)), a closed returning extent, and a known
entry at the next aligned address. Every observed
branch into the interior must originate in the body. The progress report
excludes its verified alignment from the code map. A source that covers only
a prefix of the function or lacks a reviewed normal return keeps no acceptance.
It also records a `promotion_input_sha256` fingerprint so the
[per-body promotion audit](boot-promotion.md) can reject an old receipt after
source, owner, compiler-profile or boundary changes.
Each run overwrites an old report with `status: "incomplete"` before checking
tools, so a failed run cannot leave a stale pass. The packer also removes its
old output before rebuilding. The original, unpatched `cc1` was rejected;
a one-byte-corrupted linked ELF was also rejected without leaving an exact
output. A rerun with the pinned tools passed.

This gate makes the limited boot build **repeatable and falsifiable**. The
accepted scope is the pinned boot and its reviewed placements; it does
not prove original compiler identity, other boot functions, level programs,
or full gameplay. The [DVP and section-layout gap](../build/dvp-overlays.md) is
resolved by packaging; the original loaded non-code sections are still inputs.
The private report is not yet a ByteMatch percentage. Any later source or toolchain
change must rerun this gate; a failure withdraws the match until repaired.

An earlier isolated PCSX2 smoke test of a stripped ELF linked from all twenty C
witnesses and the pinned disc reached the frontend module's `SNR2` header at
EE address `0x00F97B80`; its first 32 bytes there matched a retail run. The
stripped ELF reported CRC `FA686353`, versus `8661F7BA` for retail. This
confirms boot-to-frontend progress only. The newly packaged ELF is file-exact
and has the measured retail CRC `8661F7BA`, but full gameplay has not been retested.
The isolated emulator was stopped afterward.

The gate is byte-exact under either route state: disabling the second compiler
(compiling its five sources with the pinned chain instead) leaves every
pre-existing object hash unchanged but makes those five objects differ from
their pins, so `compile_boot_trial.py` refuses them.

The first acceptance was `MEMCARD_Busy__Fv`: one measured boot placement,
a 16-byte C body, no trailing alignment and an exact complete boot ELF. Thirty
more bodies were accepted after their own boundary, symbol, caller and behaviour
review, each supplying its whole owned range. Their acceptance rationale and
rollback rule are in [`boot-match-scope.md`](boot-match-scope.md). The remaining
linked C bodies stay provisional until each receives its own review, even though
they participate in this exact load-image build.
