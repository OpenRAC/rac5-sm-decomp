# Third-party source notices

This project uses only public, compatibly licensed source as a research lead.
The RAC5 adaptations below are checked against the pinned retail program;
the source and linker gates determine matching credit. Sony SDK source is not
a permitted reference.

## Newlib 1.9.0 / fdlibm

The functions below adapt the public Newlib 1.9.0 files at commit
`039e8a3c16964d02838b204b72bfdd4b7529107c`. The corresponding local research copies were compared to
this public release; the original files are byte-identical. The per-file
Sun Microsystems permission notice is retained in each adapted C file.
The public [`newlib/libc/include/math.h`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libc/include/math.h)
and [`newlib/libm/common/fdlibm.h`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/common/fdlibm.h)
supplied the shared math types and accessors. Their relevant declarations were
compared with the public release; RAC5-specific addresses and scalar references were
verified against the retail boot, not imported from an SDK header.

| RAC5 source | Public upstream |
| --- | --- |
| `nonmatching/boot/__ieee754_acosf.c` | [`newlib/libm/math/ef_acos.c`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/math/ef_acos.c) |
| `src/boot/__ieee754_asinf.c` | [`newlib/libm/math/ef_asin.c`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/math/ef_asin.c) |
| `nonmatching/boot/__ieee754_rem_pio2.c` | [`newlib/libm/math/e_rem_pio2.c`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/math/e_rem_pio2.c) |
| `nonmatching/boot/__ieee754_rem_pio2f.c` | [`newlib/libm/math/ef_rem_pio2.c`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/math/ef_rem_pio2.c) |
| `nonmatching/boot/__ieee754_sqrt.c` | [`newlib/libm/math/e_sqrt.c`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/math/e_sqrt.c) |
| `nonmatching/boot/__ieee754_sqrtf.c` | [`newlib/libm/math/ef_sqrt.c`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/math/ef_sqrt.c) |
| `nonmatching/boot/__kernel_cos.c` | [`newlib/libm/math/k_cos.c`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/math/k_cos.c) |
| `nonmatching/boot/__kernel_rem_pio2.c` | [`newlib/libm/math/k_rem_pio2.c`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/math/k_rem_pio2.c) |
| `nonmatching/boot/__kernel_rem_pio2f.c` | [`newlib/libm/math/kf_rem_pio2.c`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/math/kf_rem_pio2.c) |
| `nonmatching/boot/acosf.c` | [`newlib/libm/math/wf_acos.c`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/math/wf_acos.c) |
| `nonmatching/boot/asinf.c` | [`newlib/libm/math/wf_asin.c`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/math/wf_asin.c) |
| `nonmatching/boot/atan2f.c` | [`newlib/libm/math/wf_atan2.c`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/math/wf_atan2.c) |
| `nonmatching/boot/atanf.c` | [`newlib/libm/math/sf_atan.c`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/math/sf_atan.c) |
| `nonmatching/boot/ceilf.c` | [`newlib/libm/math/sf_ceil.c`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/math/sf_ceil.c) |
| `nonmatching/boot/copysignf.c` | [`newlib/libm/common/sf_copysign.c`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/common/sf_copysign.c) |
| `nonmatching/boot/cosf.c` | [`newlib/libm/math/sf_cos.c`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/math/sf_cos.c) |
| `nonmatching/boot/expf.c` | [`newlib/libm/math/wf_exp.c`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/math/wf_exp.c) |
| `nonmatching/boot/fabs.c` | [`newlib/libm/math/s_fabs.c`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/math/s_fabs.c) |
| `nonmatching/boot/fabsf.c` | [`newlib/libm/math/sf_fabs.c`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/math/sf_fabs.c) |
| `nonmatching/boot/finitef.c` | [`newlib/libm/common/sf_finite.c`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/common/sf_finite.c) |
| `nonmatching/boot/floorf.c` | [`newlib/libm/math/sf_floor.c`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/math/sf_floor.c) |
| `nonmatching/boot/fmodf.c` | [`newlib/libm/math/wf_fmod.c`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/math/wf_fmod.c) |
| `nonmatching/boot/isnan.c` | [`newlib/libm/math/s_isnan.c`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/math/s_isnan.c) |
| `nonmatching/boot/isnanf.c` | [`newlib/libm/math/sf_isnan.c`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/math/sf_isnan.c) |
| `nonmatching/boot/logf.c` | [`newlib/libm/math/wf_log.c`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/math/wf_log.c) |
| `nonmatching/boot/sin.c` | [`newlib/libm/math/s_sin.c`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/math/s_sin.c) |
| `nonmatching/boot/sinf.c` | [`newlib/libm/math/sf_sin.c`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/math/sf_sin.c) |
| `nonmatching/boot/sqrt.c` | [`newlib/libm/math/w_sqrt.c`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/math/w_sqrt.c) |
| `nonmatching/boot/sqrtf.c` | [`newlib/libm/math/wf_sqrt.c`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/math/wf_sqrt.c) |
| `nonmatching/boot/tanf.c` | [`newlib/libm/math/sf_tan.c`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libm/math/sf_tan.c) |

The original source notice permits use, copying, modification and
distribution provided that the Sun Microsystems notice is preserved.
The files in this table are modified for the RAC5 ABI, symbols and pool
placement; they are not verbatim copies of the upstream translation units.

## Newlib mprec.c (one adapted helper)

`nonmatching/boot/_i2b.c` adapts the `i2b` helper from public
[Newlib 1.9.0 `newlib/libc/stdlib/mprec.c`](https://github.com/mirror/newlib-cygwin/blob/039e8a3c16964d02838b204b72bfdd4b7529107c/newlib/libc/stdlib/mprec.c).
The relevant helper body is unchanged between that public release
and the local research copy. The original David M. Gay / AT&T
permission notice is retained in the adapted source. RAC5-specific
structure offsets were checked against the pinned retail boot.

## Vendored newlib 1.8.2 headers

`third_party/newlib-1.8.2/` carries the public newlib 1.8.2 headers
(`newlib/libc/include/`, the `newlib/libc/stdio/` private headers `local.h`,
`floatio.h`, `fvwrite.h`) and the release's `COPYING.NEWLIB`, unmodified. The
files come from the public release tarball
`https://sourceware.org/pub/newlib/newlib-1.8.2.tar.gz`
(SHA-256 `e52667ed78595dd1919f4a303f8b658b1d57b926e085e8021851b279143cf3ef`).

`nonmatching/boot/__svfscanf.c` is the verbatim `newlib/libc/stdio/vfscanf.c`
lines 20-801 from that release (diff empty against the public tarball); its
file header records the equivalence and the MB_CAPABLE define the Sony EE libc
was built with. The vendored headers are used only at preprocess time by the
private boot gate through repository-relative `-I` flags.

## GCC 2.95.3 `fp-bit.c` (software floating-point multiplication)

The level and frontend C files listed below adapt the public Free Software
Foundation source [`gcc/config/fp-bit.c` from GCC 2.95.3 at commit
`7f236610e99c7a11fb18f056b6446b3c7c40979c`](https://github.com/gcc-mirror/gcc/blob/7f236610e99c7a11fb18f056b6446b3c7c40979c/gcc/config/fp-bit.c).
The unmodified upstream file has SHA-256
`9aa27be26b945edde2c6ef81d0289724d1d9ca1e756a1a98230ab58de46091eb`.
It is licensed under GNU GPL version 2 or any later version and carries the
file's original linking permissions and special exception. Each adapted C file
preserves the complete upstream copyright, GPL, and exception notices.

The adaptations retain the double-precision multiplication path, its active
types and predicates, and the public `FINE_GRAINED_LIBRARIES`, `L_mul_df`,
`FLOAT_BIT_ORDER_MISMATCH`, and `US_SOFTWARE_GOFAST` selections. They omit
unrelated routines, declare the external unpack helper, replace the unpack,
pack, and multiplication names with the reviewed module-local symbols, and
refer to each module's existing NaN object rather than defining a new static
one. The compiler emits `__muldi3` for 64-bit multiplications; that helper's
module-local targets were checked privately. No Sony SDK source, headers, or
samples are included in these adaptations.

Adapted files:

- `src/levels/frontend/FRONTEND_0238C8.c`
- `src/levels/01_pokitaru/LEVEL_01_1EA948.c`
- `src/levels/02_ryllus/LEVEL_02_1FF5E0.c`
- `src/levels/03_kalidon/LEVEL_03_202FD8.c`
- `src/levels/04_metalis/LEVEL_04_203B08.c`
- `src/levels/05_medical_outpost/LEVEL_05_1D9D40.c`
- `src/levels/06_challax/LEVEL_06_1D9890.c`
- `src/levels/07_dreamtime/LEVEL_07_1FECC0.c`
- `src/levels/08_dayni_moon/LEVEL_08_2334D0.c`
- `src/levels/09_inside_clank/LEVEL_09_1D47B0.c`
- `src/levels/10_quodrona/LEVEL_10_1F39A0.c`
- `src/levels/15_giant_clank_metalis/LEVEL_15_13F640.c` (also placed in LEVEL_21)
- `src/levels/16_multiplayer_01/LEVEL_16_1963E8.c`
- `src/levels/17_multiplayer_02/LEVEL_17_189A30.c`
- `src/levels/18_multiplayer_03/LEVEL_18_197888.c`
- `src/levels/19_multiplayer_04/LEVEL_19_1975B0.c`
- `src/levels/20_multiplayer_lobby/LEVEL_20_0F8B18.c`
- `src/levels/22_skyboard_kalidon/LEVEL_22_149D00.c`
- `src/levels/23_skyboard_challax/LEVEL_23_1BDD88.c`
- `src/levels/24_treehouse/LEVEL_24_1BB620.c`

## GCC runtime library (`src/boot/`)

The boot sources below are GCC's own runtime library, `libgcc`, rebuilt from the
public GCC text that OpenRAC/rac1-decomp vendors in
[`src/libgcc/` at `ad970bb4`](https://github.com/OpenRAC/rac1-decomp/tree/ad970bb444a2cb90015ce331a1ec14007ce76b64/src/libgcc):
`libgcc2.c`, `longlong.h` and `gbl-ctors.h` at GCC revision `31cf01446d`
(1999-09-09), and GCC 2.95.3's `fp-bit.c` with rac1-decomp's two marked in-place
changes. These files are licensed under GNU GPL version 2 or any later version
with the libgcc linking exception. Each RAC5 file is that text cut by the line
ranges its header records, plus the module selector and the target facts of a
GCC build tree's `tconfig.h`, and it keeps the complete copyright, GPL and
exception notices of every upstream file it uses. No Sony SDK source, headers or
samples are used.

| RAC5 source | Upstream module |
| --- | --- |
| `src/boot/__divdi3.c`, `src/boot/__moddi3.c`, `src/boot/__udivdi3.c`, `src/boot/__umoddi3.c`, `src/boot/__muldi3.c` | `libgcc2.c` `L_divdi3`, `L_moddi3`, `L_udivdi3`, `L_umoddi3` and `L_muldi3`, with the `longlong.h` definitions they include, among them the MIPS `umul_ppmm` primitive (see AGENTS.md) |
| `src/boot/__fixdfdi.c` | `libgcc2.c` `L_fixdfdi` |
| `src/boot/__do_global_dtors.c`, `src/boot/__do_global_ctors.c` | `libgcc2.c` `L__main` with `gbl-ctors.h`; `__do_global_dtors` names its static pointer by the retail data word that holds it, as `src/boot/__main.c` does for `__main` |
| `src/boot/__unpack_f.c` | `fp-bit.c` `unpack_d` built with `FLOAT`, including rac1-decomp's backport of the `NO_DENORMALS` test from GCC trunk `2672543458` (2000-03-16) |

`src/boot/__main.c`, `src/boot/__fixunsdfdi.c` and `src/boot/__floatdidf.c`
(`libgcc2.c`) and the boot `fp-bit.c` adaptations (`__pack_d.c`, `__unpack_d.c`,
`__fpcmp_parts_d.c`, `__pack_f.c`, `dpsub.c`, `dpmul.c`, `dpdiv.c`, `dpcmp.c`,
`litodp.c`, `dptoli.c`, `dptoul.c`, `dptofp.c`, `fptoui.c` and `fptodp.c` in
`src/boot/`) adapt GCC 2.95.3 text; each carries the upstream notices and cites the
public file.

The USA frontend `FRONTEND_0233F8.c` adapts the same public `fp-bit.c`
double pack as `src/boot/__pack_d.c` and uses the retail frontend label.
`FRONTEND_023B70.c` adapts the double divide and its inline part helper from
the same file, with the frontend entry and callee names and the second
operand passed as its raw 64-bit representation. Both preserve the full
upstream notice and linking exception.

The boot's other GCC runtime functions are C written from the retail code: `dpadd`,
`__make_dp` and `__make_fp`, the exception handling of `libgcc2.c` (`L_eh`) and
`frame.c`, and the C++ support of `cp/exception.cc`, `cp/new*.cc`, `cp/tinfo.cc` and
`cp/tinfo2.cc`. Compared on 14 November 2026 with the GCC text above and with the
`frame.c` and `cp/` sources of the public `gnu-ee-binutils-gcc-1.1` archive, they
reuse none of it beyond single assignment statements, so they carry no upstream
notice. The boot runtime sources that do adapt upstream text are listed with their
notices in the table of ported sources below.

The USA frontend `FRONTEND_0269E8.c` and its LEVEL_21 copy
`LEVEL_21_142B30.c` adapt the dynamic-cast walk from
[`gcc/cp/tinfo.cc` in public GCC 2.95.3](https://github.com/gcc-mirror/gcc/blob/7f236610e99c7a11fb18f056b6446b3c7c40979c/gcc/cp/tinfo.cc).
It expresses the class and virtual-call layout of this version in C and retains
the original copyright, GPLv2-or-later notice, and linking exception.

### GCC 2.95.3 exception cleanups in USA level modules

The shared level headers `src/levels/shared/libgcc_sjthrow_body.h` and
`src/levels/shared/libgcc_sjpopnthrow_body.h` adapt the corresponding routines
from [public GCC 2.95.3 `gcc/libgcc2.c`](https://github.com/gcc-mirror/gcc/blob/7f236610e99c7a11fb18f056b6446b3c7c40979c/gcc/libgcc2.c).
They retain the original copyright, GNU GPL version 2 or later and libgcc
linking exception. The shared context uses the public structure layout.
The C wrappers bind each module's own symbols and select the builtin
setjmp and longjmp path with the measured compiler settings.

## Sources ported from sister OpenRAC decompilations (22 November 2026)

Each source below is the C of a byte-identical function that a sister OpenRAC
decompilation (GPL-3.0, like this project) or this project's own boot already
matches, adapted to Size Matters' names; its first line cites the file it was
ported from. These files contain upstream text or notices, kept unchanged in
the source:

| RAC5 source | Ported from | Upstream text and notice |
| --- | --- | --- |
| `src/levels/frontend/__throw_FRONTEND.c`, `src/levels/frontend/__rethrow.c`, `src/levels/frontend/FRONTEND_024A70.c`, `src/levels/shared/FRONTEND_0248D0.c` | OpenRAC/rac2-decomp `src/core/00120F00-unwind.c`, `001210E0-unwind.c`, `00120390.c`, `00120A30.c` | GCC `libgcc2.c` (`L_eh`), GNU GPL version 2 or later with the libgcc linking exception |
| `src/boot/func_1E97760.c`, `src/boot/func_1E977E8.c`, `src/boot/func_1E97868.c`, `src/boot/func_1E97900.c` | This project's accepted GNU exception-runtime level reconstructions, derived from the public GCC `libgcc2.c` (`L_eh`) identified above | GNU GPL version 2 or later with the libgcc linking exception. Boot call targets replace the level bindings; the next-frame routine uses an ordinary 64-bit read, without the rejected volatile qualifier. |
| `src/boot/func_1E97540.c`, `src/boot/func_1E97618.c` | OpenRAC/rac2-decomp `src/core/00120810.c`, `001208E8.c`, checked against the public GCC 2.95.3 `gcc/libgcc2.c` | GCC `libgcc2.c` (`L_eh`), GNU GPL version 2 or later with the libgcc linking exception |
| `src/boot/func_01E987E8.c`, `src/boot/func_01E988E8.c`, `src/boot/func_01E98B50.c`, `src/boot/func_01E98C20.c`, `src/boot/func_01E99560.c`, `src/boot/__frame_state_for.c` | The public GCC 2.95.3 [`gcc/frame.c`](https://github.com/gcc-mirror/gcc/blob/7f236610e99c7a11fb18f056b6446b3c7c40979c/gcc/frame.c); `func_01E988E8.c` follows the frontend copy listed below | GCC `frame.c`, GNU GPL version 2 or later with the libgcc linking exception. Each file keeps the notice and names the routine it adapts. |
| `src/boot/func_01E98D60.c` | this project's `src/levels/frontend/FRONTEND_025ED0.c`, itself ported from OpenRAC/rac2-decomp `src/core/001232F0.c` | GCC `frame.c` (`find_fde`), GNU GPL version 2 or later with the libgcc linking exception |
| `src/boot/func_01E98E48.c` | this project's `src/levels/frontend/FRONTEND_025FB8.c`, itself ported from OpenRAC/rac2-decomp `src/core/00123C28-rc2.c` | MIT License, Copyright (c) 2026 RC2 decomp contributions |
| `src/boot/func_01E961C0.c` | this project's `src/levels/frontend/FRONTEND_0235C8.c`; it follows `_fpadd_parts` of the public GCC 2.95.3 `gcc/config/fp-bit.c` | GCC `fp-bit.c`, GNU GPL version 2 or later with the file's linking permissions and exception |
| `src/levels/frontend/FRONTEND_025958.c`, `src/levels/shared/FRONTEND_025A58.c`, `src/levels/frontend/FRONTEND_025ED0.c`, `src/levels/shared/FRONTEND_0266D0.c` | OpenRAC/rac2-decomp `src/core/001235C8.c`, `001236C8.c` (as carried by OpenRAC/rac3-decomp), `001232F0.c`, `001242A0.c` | GCC `frame.c`, GNU GPL version 2 or later with the libgcc linking exception |
| `src/levels/shared/LEVEL_01_1ECBD0.c` | this project's `src/levels/frontend/FRONTEND_025958.c`, itself ported from OpenRAC/rac2-decomp `src/core/001235C8.c` | GCC `frame.c` `fde_merge`; GNU GPL version 2 or later with the libgcc linking exception. The corresponding public GCC 2.95.3 notice and immutable source link are retained in the placement source. |
| `src/levels/shared/FRONTEND_023528.c`, `src/levels/frontend/__muldi3_FRONTEND.c`, `src/levels/shared/__muldi3_shared.c` | this project's `src/boot/__unpack_d.c` and `src/boot/__muldi3.c` | GCC `fp-bit.c` and `libgcc2.c`, as in the sections above |
| `src/levels/frontend/FRONTEND_025FB8.c` | OpenRAC/rac2-decomp `src/core/00123C28-rc2.c` | MIT License, Copyright (c) 2026 RC2 decomp contributions |
| `src/boot/sceSifInitIopHeap.c` | OpenRAC/rac2-decomp `src/core/0011E740-rc2.c` | MIT License, Copyright (c) 2026 Forja contributors |
| `src/boot/_lshift.c`, `src/boot/_pow5mult.c` | OpenRAC/rac4-decomp `src/core/0011FB80.c`, `0011FA80.c` | Newlib `mprec.c`, the David M. Gay / AT&T permission notice |
| `src/boot/_free_r.c` | OpenRAC/rac4-decomp `src/core/001256C8.c` | Doug Lea malloc 2.6.4 as in Newlib, released to the public domain |
| `src/boot/_malloc_r.c` | written from the boot program with the macros of `src/boot/_free_r.c` | Doug Lea malloc 2.6.4 as in Newlib, released to the public domain |
| `src/boot/__throw.c`, `src/boot/__rethrow.c` | `gcc/libgcc2.c` (`L_eh`) of the public GNU EE source archive `gnu-ee-binutils-gcc-1.1` | GCC `libgcc2.c`, GNU GPL version 2 or later with the libgcc linking exception. Each file keeps the notice. |
| `src/boot/_strtod_r.c` | written from the boot program; it follows `newlib/libc/stdlib/strtod.c` of Newlib | Newlib `strtod.c`, the David M. Gay / AT&T permission notice, kept at the end of the file |
| `src/boot/_vfiprintf_r.c` | written from the boot program; its control flow is that of `newlib/libc/stdio/vfprintf.c` of Newlib 1.8.2 | Newlib `vfprintf.c`, the permission notice of the University of California, Berkeley, kept at the end of the file |
| `src/boot/_vfprintf_r.c` | written from the boot program; its control flow is that of `newlib/libc/stdio/vfprintf.c` of Newlib 1.8.2 | Newlib `vfprintf.c`, the permission notice of the University of California, Berkeley, kept at the end of the file |
| `src/boot/func_01E970F8.c`, `src/boot/func_01E971A0.c`, `src/boot/func_01E971C8.c` | The public GCC 2.95.3 [`gcc/libgcc2.c`](https://github.com/gcc-mirror/gcc/blob/7f236610e99c7a11fb18f056b6446b3c7c40979c/gcc/libgcc2.c) (`L_eh`): `new_eh_context`, `eh_context_initialize` and `eh_context_static` | GCC `libgcc2.c`, GNU GPL version 2 or later with the libgcc linking exception. Each file keeps the notice. |
| `src/boot/func_01E98F50.c` | The public GCC 2.95.3 [`gcc/frame.c`](https://github.com/gcc-mirror/gcc/blob/7f236610e99c7a11fb18f056b6446b3c7c40979c/gcc/frame.c): `execute_cfa_insn` | GCC `frame.c`, GNU GPL version 2 or later with the libgcc linking exception. The file keeps the notice. |
| `src/boot/__sjthrow.c`, `src/boot/__sjpopnthrow.c` | The public GCC 2.95.3 [`gcc/libgcc2.c`](https://github.com/gcc-mirror/gcc/blob/7f236610e99c7a11fb18f056b6446b3c7c40979c/gcc/libgcc2.c) (`L_eh`): the functions of the same names | GCC `libgcc2.c`, GNU GPL version 2 or later with the libgcc linking exception. Each file keeps the notice. |
| `src/boot/__ieee754_powf.c` | written from the boot program; the algorithm and the tables are those of `e_pow.c` of fdlibm | the fdlibm notice of Sun Microsystems, kept in the file |
| `src/boot/func_01ECD0A0.c` | written from the boot program with the types of `src/boot/_malloc_r.c` | Doug Lea malloc 2.6.4 as in Newlib, released to the public domain |
| `src/boot/__srefill.c` | `newlib/libc/stdio/refill.c` of Newlib, with the macros written out | Newlib `refill.c`, the permission notice of the University of California, Berkeley, kept at the end of the file |

The other ported sources are those projects' own reconstructions from retail code
and carry only the citation line.

## GNU EE compiler patches (`tools/compiler/`)

The patches in `tools/compiler/` modify the public GNU EE source archive
`gnu-ee-binutils-gcc-1.1` (GCC and GNU binutils, Copyright the Free Software
Foundation, GNU GPL version 2 or any later version). The archive is not
redistributed here: `tools/compiler/build_gnu_ee.sh` downloads it and checks its
SHA-256 (`1f518043e252d6eda726386971d52eda26541ab936ea73a9783d73712b595f92`), and
the patched files keep their FSF notices.

- `patches/lombyte/0020-gas-absolute-unknown-symbol.patch` and
  `patches/lombyte/0027-gas-inline-float-literals.patch` are unchanged copies of
  patches of [Lombyte](https://github.com/lombyte-project/Lombyte)'s `sce-991111b`
  stack, as carried by [OpenRAC/rac2-decomp](https://github.com/OpenRAC/rac2-decomp).
  MIT License, Copyright (c) 2026 Mateusz Kłysz.
- `patches/0000-rac5-pinned-base.patch` combines that stack (same notice) with the
  compiler and assembler edits of OpenRAC/rac2-decomp, licensed GPL-3.0; the notice of
  that project's earlier MIT releases is in its `THIRD_PARTY_NOTICES.md`.
  `patches/0007-rac5-gnu-ee-trial.patch` and `patches/0008-rac5-gas-r5900-mfc1.patch`
  carry further edits of that project, from its recipes at commits `7fccf735` and
  `e07c4844`, under the same terms.
- `patches/sdk/bison-grammar.patch` comes from OpenRAC/rac2-decomp's SDK compiler
  recipe (`tools/compiler/sdk/`), under the same terms as that project's other edits.
- The other patches in `tools/compiler/` are this project's, under its GPL-3.0
  license.

The SDK compiler selectors build Sony EE-GCC 2.9-ee-991111-01 from the public
snapshot [SSXModding/ps2-ee-toolchain](https://github.com/SSXModding/ps2-ee-toolchain)
at commit `b595ded606227e93b8c4a447446c1d2ac093827d`: GNU GCC and binutils trees
(Free Software Foundation and Cygnus, GNU GPL version 2 or any later version, with
their COPYING files). `tools/compiler/build_gnu_ee.sh` clones it at that commit; none
of it is redistributed here.

The MIT permission notice of the Lombyte patches:

```
Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```


## Optional matching workflow dependencies

The level-C backend calls this repository's public compiler, ELF, relocation,
source-policy and import-check APIs. It does not bundle a permutation engine.
The shared wrapper is [OpenRAC/OpenRAC](https://github.com/OpenRAC/OpenRAC/tree/develop/tools/permuter),
under GPL-3.0-or-later; its external engine is
[simonlindholm/decomp-permuter at 8556c81d80d1c1af98a858c8f4dc951357f29139](https://github.com/simonlindholm/decomp-permuter/tree/8556c81d80d1c1af98a858c8f4dc951357f29139),
under the MIT licence. Keep their notices with those separately installed tools.
No proprietary tool or game input is distributed with this workflow.

`tools/ghidra_structure_recovery/` contains authored context and driver code.
Its preparation step reads the user's installed Ghidra 12.2 `BSim-src.zip`,
checks the archive and individual source pins, and generates private adapters
of `RetrieveUsesTask`, `MatchFunctionsTask` and `ComparePinningsTask`.
The upstream source is [Ghidra at revision
8ca9077040cc43cd790babcfccf19475622a3e9a](https://github.com/NationalSecurityAgency/ghidra/tree/8ca9077040cc43cd790babcfccf19475622a3e9a/Ghidra/Features/BSim/src/main/java/ghidra/features/bsim/gui/structs),
licensed under Apache-2.0. The generated copies preserve the upstream copyright
and licence headers, and the private runtime copy retains Ghidra's licence files.
The algorithms, runtime, processor extension, generated sources and game
fragments are not vendored in this repository. See the
[workflow documentation](docs/contributing/ghidra-structure-recovery.md) for
pins, declared adaptations and limitations.

## Takuya Ooura FFT reference

The independently reconstructed single-precision boot transform routines
were compared to `fftsg.c` in the public 2006-12-28 distribution of the
[FFT package](https://www.kurims.kyoto-u.ac.jp/~ooura/fft.html).
The upstream package is copyright Takuya Ooura, 1996–2001. It permits
use, copying, modification and distribution for any purpose without a fee
and requests a reference to the package for modified versions.

The RAC5 source follows the measured single-precision ABI, coefficient
layout, specific helper calls and arithmetic order of the USA executable.
