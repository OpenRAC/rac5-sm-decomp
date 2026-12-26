# Local SNR2 relocated-image baseline

[`tools/relocate.py`](../../tools/relocate.py) applies the **pinned USA boot
loader's** SNR2 pointer adjustments, symbol resolution, packed local fixups
and named-symbol relocations to a personally supplied `LVL/*.REL` module. It
uses Python's standard library, verifies the complete disc and boot hashes,
and writes the resulting **game-derived bytes only under ignored `build/`**.
Nothing in that output belongs in Git or a pull request.

Supply the module base measured in your own run; it is not a permanent
address. These commands reproduce the four measured baselines:

```sh
python tools/relocate.py baserom/SCUS_976.15.iso FRONTEND.REL --base 0xF97B80
python tools/relocate.py baserom/SCUS_976.15.iso LEVEL_01.REL --base 0xD4B380
python tools/relocate.py baserom/SCUS_976.15.iso LEVEL_02.REL --base 0xD32B80
python tools/relocate.py baserom/SCUS_976.15.iso LEVEL_20.REL --base 0xF72B80
```

An existing output with different bytes is refused rather than overwritten.
The tool reports unresolved external symbol names; the frontend's
`PAUSEMODE_GetCurrentPauseScreen__Fv` resolves to zero in the measured run.
Other modules may need symbols from another loaded module, so a produced file
alone does **not** prove runtime equality.

As a format check, the tool processed all 21 pinned modules at a synthetic
128-byte-aligned base of `0x01000000` without a parser or relocation error.
Only the frontend reported a missing external name. This synthetic check
provides format coverage for all 21 modules.

## What was verified

In runs of the pinned USA disc (CRC `8661F7BA`), PCSX2 was stopped at boot
address `0x01E9BBA4`, immediately after `snDllLoaded` relocated the module
and **before its constructor call**. The frontend and level 01 measurements
used PCSX2 `d75a0ad` and obtained the base from the `modules` table and the
`s2` register. The multiplayer lobby measurement on 28 November 2026 used
PCSX2 2.8.2 with OpenPS2BIOS 0.5. It obtained the base from `s2` and read EE
main memory from the save state at the breakpoint. On 9 December 2026, the
same emulator and BIOS captured the frontend, Pokitaru and Ryllus during one
USA new-game run with both memory card slots disabled. All three save states
recorded PC `0x01E9BBA4` and the module base in `s2`. Each comparison covered
the entire file in 4,096-byte chunks, including the final partial chunk.

| Module | Observed base | Bytes compared | Matching chunks | Reconstructed SHA-256 |
| --- | ---: | ---: | ---: | --- |
| `FRONTEND.REL` | `0x00F97B80` | 2,052,794 | 502 / 502 | `9d97396dbc8dca5d26b139d303fefdc9a7001eadb308a819bf49fb35f545d6d6` |
| `LEVEL_01.REL` | `0x00D4B380` | 3,901,822 | 953 / 953 | `a64703fde6edcd09007421bcc93a17fc02929477f6f07f5918d468db6aed3407` |
| `LEVEL_02.REL` | `0x00D32B80` | 4,002,133 | 978 / 978 | `5442b2e7738a6f4b8cb7ef0ea31634104c6a39c9180b62ef94d28e2e9af76d64` |
| `LEVEL_20.REL` | `0x00F72B80` | 2,204,815 | 539 / 539 | `eeb305b009b653be9cfb96ff4a2a427c82c8139dab91cbeacedc6c0ae81a7764` |

The direct comparisons found **zero differing bytes**. Pokitaru and Ryllus
cover 17 and 16 named relocation sites, respectively, whose symbol indexes
are 256 or higher. The pinned boot reads the full 24-bit index
([format notes](rel-format.md)). All named imports resolved in the Pokitaru,
Ryllus and lobby reconstructions. Save states and EE memory dumps remain local.

This establishes the **loader output** for four modules at the measured
bases. The remaining 17 module placements still need full pre-constructor
comparison. The [roadmap](../contributing/roadmap.md) lists what else is open.

Later [frontend](frontend-assembly.md) and
[level 01](level-01-assembly.md) assembly experiments rebuilt candidate
pre-relocation code intervals byte for byte. They did not repeat runtime
memory comparisons or establish complete REL assembly builds.
The later [21-placement campaign](snr2-assembly-intervals.md) extends this
pre-relocation interval check to the other modules; it does not extend the
paused-memory evidence.
The [shared level C gate](../gates/level-c-witness.md) preserves the measured
frontend and level 01 hashes after C integration. The level 20 comparison
provides an independent loader reference for a future gate comparison.

## Ryllus after initialization

On 7 December 2026, the USA campaign transition from Pokitaru to Ryllus
(`LEVEL_02.REL`) reached `0x01E9BBA4` with `s2 = 0x00D32B80` and a zero
relocation result in PCSX2 2.8.2 with OpenPS2BIOS 0.5. PCSX2 declined the
save state at that checkpoint because the Memory Card was busy. The capture
was taken after the landing cutscene, with Ratchet and the HUD visible.

At the observed base, the reconstruction and the later capture agreed on
the complete 2,112,896-byte candidate code interval `[0x80, 0x203E00)`.
All 45,912 packed relocation sites and all 4,848 named relocation sites
also agreed, including the 16 named sites with symbol indexes of 256 or
higher. Across the 4,002,133 file-backed bytes, 488,698 differed, starting
at offset `0x203EA8`. The 9 December pre-constructor capture at the same
base agrees with the reconstruction across all file-backed bytes. The two
captures bracket the differences between relocation return and gameplay
without identifying the code that wrote them.

## Kalidon after initialization

The same USA campaign session continued to Kalidon (`LEVEL_03.REL`). The
relocation breakpoint remained armed but did not stop the run. The later
gameplay capture contained one 128-byte-aligned module whose relocated
header and embedded name matched the disc's Kalidon module, at
`0x00D2F380`.

The reconstruction at that base matched all 2,127,744 bytes in the
candidate code interval `[0x80, 0x207800)`. All 46,131 packed relocation
sites and all 5,012 named relocation sites matched, including the 17 named
sites with symbol indexes of 256 or higher. Across the 4,017,372 file-backed
bytes, 211,741 differed, starting at offset `0x2078A8`. As on Ryllus,
the first difference was `0xA8` bytes past the candidate code interval's
exclusive end. A capture before the constructor is needed to determine
which differences were already present at relocation return.

## Kalidon Skyboard course

The USA campaign entered the course from Kalidon's race prompt. Before
starting, the boot's active module slot 1 pointed to Kalidon
(`LEVEL_03.REL`) at `0x00D2F380`. At the relocation breakpoint
`0x01E9BBA4`, `s2` was `0x00E03B80` and the relocation result was zero.
The Memory Card was busy, so the second save state was captured during
the race. At that point slot 1 pointed to the Skyboard course
(`LEVEL_22.REL`) at the new base. The relocated headers and embedded
names independently identify both modules in their respective captures.

The course capture matched the complete 1,369,216-byte candidate code
interval `[0x80, 0x14E500)`, all 32,895 packed relocation sites, and all
3,396 named relocation sites. Across the 3,145,784 file-backed bytes,
199,147 differed, starting at `0x14E5A8`. As on Ryllus and Kalidon,
the first difference was `0xA8` bytes past the candidate code interval's
exclusive end. This comparison was made after initialization.

On exit from the Skyboard challenge, active slot 1 pointed back to
`LEVEL_03.REL` at its original base, `0x00D2F380`. Comparing the states at
the race prompt before and after the course gave identical candidate code
and relocation sites. The file-backed module bytes differed at 72,199
positions outside those ranges, starting at `0x20791C`. The armed
relocation breakpoint did not stop on the return, so these captures
establish the active module and its contents after the transition.

## Metalis after initialization

The USA campaign transition to Metalis (`LEVEL_04.REL`) reached
`0x01E9BBA4` with `s2 = 0x00D2F380` and a zero relocation result. The
Memory Card was busy, so the state was captured later, with gameplay
paused in the challenge menu. The relocated header and embedded name
identified Metalis at that base, and the boot's active module slot 1
pointed to it.

The reconstruction matched the entire 2,130,560-byte candidate code
interval `[0x80, 0x208300)`, all 4,850 named relocation sites, and
46,134 of 46,135 packed relocation sites. The remaining site is a packed
32-bit fixup at `0x21AA40`. It held zero in the gameplay capture, while
the reconstruction points inside the module. Three bytes of this word
differed. Across the 4,016,680 file-backed bytes, 495,923 differed,
starting at `0x2083A8`. A pre-constructor capture is needed to determine
when the word at `0x21AA40` diverges.
