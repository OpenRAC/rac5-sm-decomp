#!/usr/bin/env bash
# Build the GNU EE tools of the RAC5 gates from public sources and the patches here.
#
#   tools/compiler/build_gnu_ee.sh [OUT] [SELECTOR...]
#
# SELECTOR names a tool as the gate profiles do (config/boot/compiler_trial.json,
# config/levels/compiler_trial.json):
#   pinned        cpp, cc1 and as of the pinned chain ("tools"): the public archive
#                 + patches/0000-rac5-pinned-base.patch + patches/0001-rac5-short-loop-six.patch
#   span5         the boot assembler of the same name: the archive + Lombyte's 0020 and 0027 gas
#                 patches (patches/lombyte/) + patches/0005-rac5-gas-span5.patch
#   span5b        the archive + patches/0005-rac5-gas-span5.patch + patches/0006-rac5-gas-span5b.patch
#   ee-delay-swap the archive + patches/0063-rac5-gas-delay-slot-swap.patch: its assembler may move an
#                 instruction into the delay slot of the next branch
#   gnu-ee-trial  its cc1: the archive + 0000 + patches/0007-rac5-gnu-ee-trial.patch, which gives
#                 the sources of OpenRAC/rac2-decomp's compiler recipe at commit 7fccf735
#   gnu-ee-trial-stack-slots
#                 its cc1: the archive + 0000 + patches/0061-rac5-sn-code-generation.patch: the code of
#                 the SN compiler, with the retail's 16-byte save slots in functions that receive a
#                 parameter on the stack. Most of the patch is OpenRAC/rac-sac-decomp's work
#                 (docs/toolchains/linelabels.patch at commit 9cb63047)
#   gnu-ee-trial-divpad
#                 its cc1: the archive + 0000 + 0001 + patches/0002-rac5-div-pad.patch
#                 + patches/0003-rac5-upstream-saves-divpad.patch
#   gnu-ee-trial-divpad-mulfeed
#                 its cc1: gnu-ee-trial-divpad with 0010-rac5-divpad-mulfeed.patch
#   gnu-ee-trial-divpad-blockmove
#                 its cc1: gnu-ee-trial-divpad + patches/0004-rac5-blockmove-loopcount.patch
#   gnu-ee-trial-divpad-loadfeed
#                 its cc1: gnu-ee-trial-divpad with 0013-rac5-divpad-loadfeed.patch
#   gnu-ee-trial-divpad-sqrt-only
#                 explicit diagnostic only, outside the default builds and gate profiles.
#                 Keep divpad scheduling restrictions and pad only SFmode SQRT.
#   gnu-ee-trial-divpad-division-only
#                 its cc1: gnu-ee-trial-divpad with 0017-rac5-divpad-division-only.patch
#   gnu-ee-trial-divpad-loadwriteback
#                 its cc1: gnu-ee-trial-divpad-loadfeed with 0014-rac5-divpad-loadwriteback.patch
#   gnu-ee-trial-addu-inplace
#                 its cc1: the pinned GNU source plus 0016-rac5-addu-inplace.patch
#   gnu-ee-trial-callback-load
#                 the pinned compiler with patches/0024-rac5-callback-load.patch
#   gnu-ee-trial-fp-store-base
#                 the pinned compiler with patches/0025-rac5-fp-store-base.patch
#   gnu-ee-trial-epilogue-store
#                 the pinned compiler with patches/0026-rac5-epilogue-store.patch
#   gnu-ee-trial-mixed-arg-clear
#                 the pinned compiler with patches/0027-rac5-mixed-argument-clear-order.patch
#   gnu-ee-trial-branch-immediates
#                 the pinned compiler with patches/0028-rac5-branch-immediates.patch
#   gnu-ee-trial-latch-increment
#                 the pinned compiler with patches/0029-rac5-latch-increment.patch
#   gnu-ee-trial-scaled-load-address
#                 the pinned compiler with patches/0030-rac5-scaled-load-address.patch
#   gnu-ee-trial-loop-cursor-first
#                 the pinned compiler with patches/0031-rac5-loop-cursor-allocation.patch
#   gnu-ee-trial-callback-result
#                 the pinned compiler with patches/0032-rac5-callback-result-preference.patch
#   gnu-ee-trial-indexed-bound
#                 the pinned compiler with patches/0033-rac5-indexed-bound-order.patch
#   gnu-ee-trial-call-field-base
#                 the pinned compiler with patches/0035-rac5-call-field-base.patch
#   gnu-ee-trial-stride-cse
#                 the pinned compiler with patches/0036-rac5-stride-cse.patch
#   gnu-ee-trial-entry-address
#                 the pinned compiler with patches/0037-rac5-entry-address.patch
#   gnu-ee-trial-byte-branch-frame
#                 the pinned compiler with patches/0038-rac5-byte-branch-frame.patch
#   gnu-ee-trial-saved-register-order
#                 the pinned compiler with patches/0039-rac5-saved-register-order.patch
#   gnu-ee-trial-mode-mask-update
#                 the pinned compiler with patches/0040-rac5-mode-mask-update.patch
#   gnu-ee-trial-indexed-call-result
#                 the pinned compiler with patches/0041-rac5-indexed-call-result.patch
#   gnu-ee-trial-affine-preheader
#                 the pinned compiler with patches/0042-rac5-affine-preheader.patch
#   gnu-ee-trial-scaled-table-base
#                 the pinned compiler with patches/0043-rac5-scaled-table-base.patch
#   gnu-ee-trial-static-float-store
#                 the pinned compiler with patches/0044-rac5-static-float-store.patch
#   gnu-ee-trial-predicate-return
#                 the pinned compiler with patches/0045-rac5-predicate-return.patch
#   gnu-ee-trial-returned-slot-address
#                 the GNU EE trial with patches/0046-rac5-returned-slot-address.patch
#   gnu-ee-trial-vector-field-order
#                 the pinned compiler with patches/0047-rac5-vector-field-order.patch
#   gnu-ee-trial-fallthrough-latch
#                 the pinned compiler with patches/0049-rac5-fallthrough-latch-alignment.patch
#   gnu-ee-trial-callback-state-order
#                 the pinned compiler with patches/0048-rac5-callback-state-order.patch
#   gnu-ee-trial-fp-join-store
#                 the pinned compiler with patches/0034-rac5-fp-join-store.patch
#   gnu-ee-trial-counter-order
#                 the pinned compiler with patches/0023-rac5-counter-before-symbolic-read.patch
#   gnu-ee-trial-stride-split
#                 the pinned compiler with patches/0022-rac5-stride-temporaries.patch
#   gnu-ee-trial-call-range-order
#                 the pinned compiler with patches/0021-rac5-local-call-range-order.patch
#   gnu-ee-trial-leaf-return-split
#                 the pinned compiler with patches/0020-rac5-leaf-return-split.patch
#   gnu-ee-trial-repeated-argument
#                 Explicit diagnostic only. Defer repeated nonzero arguments on ties.
#   gnu-ee-trial-fp-mul-order
#                 gnu-ee-trial with patches/0019-rac5-fp-multiply-ready-order.patch
#   gnu-ee-trial-move-order
#                 the pinned chain with patches/0011-rac5-gpr-move-order.patch
#   gnu-ee-trial-shared-mask-call-join
#   gnu-ee-trial-debug-break
#                 the pinned compiler with patches/0056-rac5-resumable-debug-break.patch
#   gnu-ee-trial-unsigned-cap-prologue
#   gnu-ee-trial-indirect-target-first
#   gnu-ee-trial-leaf-multiply-shift
#                 native shift count and low-product scratch in a closed leaf
#   gnu-ee-trial-static-call-status
#                 static call arguments after an independent status clear
#   gnu-ee-trial-static-arg-save-order
#                 static argument scheduling and the alternate saved-register order
#   gnu-ee-trial-static-arg-order
#                 the pinned chain with patches/0018-rac5-static-argument-order.patch
#   gnu-ee-trial-arg-clear
#                 the pinned chain with patches/0012-rac5-arg-clear-delay.patch
#   gnu-ee-trial-p2align
#                 the pinned sources with the configure-time assembler alignment probes enabled
#   r5900-mfc1    the level assembler of the same name: the archive + 0000
#                 + patches/0008-rac5-gas-r5900-mfc1.patch, which gives the assembler sources of
#                 rac2-decomp's recipe at commit e07c4844,
#                 + patches/0009-rac5-gas-r5900-generic-dli.patch, which removes that recipe's
#                 top-down 64-bit immediate expansion (the pinned binary uses GNU's generic one)
#   r5900-loop6   the assembler of the same name: the archive + 0000 + 0008
#                 + patches/0059-rac5-gas-r5900-loop6.patch, which gives it the loop padding,
#                 label, division and constant rules measured on the retail modules,
#                 + patches/0062-rac5-gas-r5900-sqrt-operand.patch, which corrects the register
#                 that the opcode table says sqrt.s and rsqrt.s read
#   sdk991111     cpp, cc1 and the xgcc driver of Sony EE-GCC 2.9-ee-991111-01: the GPL sources of
#                 the SDK's GNU toolchain, from the public snapshot SSXModding/ps2-ee-toolchain at
#                 commit b595ded (fetched with git; SDK_SOURCE may name a local clone), with
#                 patches/sdk/bison-grammar.patch, built as OpenRAC/rac2-decomp's
#                 tools/compiler/sdk/build.py builds them
#   sdk991111cxx  cc1plus, cpp and the xgcc driver of the same sources and recipe, configured for C and C++
#   sdk991111loopconstants, sdk991111sync, sdk991111sq, sdk-divpad
#                 the same with the loop constant scheduling, synchronization,
#                 quadword or division padding patch, respectively.
#   ee-frozen     not the sources of the recovered binary of that level route, which are not
#                 public: the archive's own assembler without any patch, which assembles the
#                 route's three sources to the same objects (measured 12 November 2026)
# Default: all of them. OUT defaults to build/toolchain/ (ignored by Git) and receives
# OUT/pinned/{cpp,cc1,as}, OUT/span5/as-rac5span5, OUT/span5b/as-rac5span5b, OUT/ee-delay-swap/as, OUT/<trial>/cc1,
# OUT/r5900-mfc1/as, OUT/r5900-loop6/as, OUT/<sdk>/{xgcc,cpp,cc1} (cc1plus for sdk991111cxx) and OUT/ee-frozen/as, the names the gates look for.
#
# Run it on x86-64 Linux or WSL with a 32-bit capable gcc (gcc -m32), make, patch, curl and git.
# It downloads gnu-ee-binutils-gcc-1.1.tar.gz and bison-1.28.tar.gz to build/downloads/ and
# checks them, refuses to build unless the patched sources hash as listed below, and prints
# each binary's SHA-256 next to its pin. The binaries' hashes depend on the build host (the
# host compiler's version) and, for the compilers, on WORK (default /tmp/rac5-gnu-ee), whose
# path their assertion messages embed; the sources' do not. On another host, run the gates with
# --unpinned-tools: they then record the differing tool hashes instead of refusing them, and
# still require every compiled object to match its pinned hash (docs/contributing/toolchain.md).
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
HERE=$ROOT/tools/compiler
P=$HERE/patches
OUT=${1:-$ROOT/build/toolchain}
[ $# -gt 0 ] && shift
ALL="pinned gnu-ee-trial-stack-slots gnu-ee-trial-debug-break gnu-ee-trial-unsigned-cap-prologue gnu-ee-trial-indirect-target-first gnu-ee-trial-shared-mask-call-join gnu-ee-trial-leaf-multiply-shift gnu-ee-trial-static-call-status gnu-ee-trial-static-arg-save-order gnu-ee-trial-fallthrough-latch gnu-ee-trial-callback-state-order gnu-ee-trial-vector-field-order gnu-ee-trial-returned-slot-address gnu-ee-trial-predicate-return gnu-ee-trial-static-float-store gnu-ee-trial-scaled-table-base gnu-ee-trial-affine-preheader gnu-ee-trial-indexed-call-result gnu-ee-trial-mode-mask-update gnu-ee-trial-saved-register-order gnu-ee-trial-byte-branch-frame gnu-ee-trial-entry-address gnu-ee-trial-stride-cse gnu-ee-trial-call-field-base gnu-ee-trial-fp-join-store gnu-ee-trial-indexed-bound gnu-ee-trial-callback-result gnu-ee-trial-scaled-load-address gnu-ee-trial-loop-cursor-first gnu-ee-trial-branch-immediates gnu-ee-trial-latch-increment gnu-ee-trial-mixed-arg-clear gnu-ee-trial-epilogue-store gnu-ee-trial-callback-load gnu-ee-trial-fp-store-base gnu-ee-trial-counter-order gnu-ee-trial-stride-split gnu-ee-trial-call-range-order gnu-ee-trial-leaf-return-split gnu-ee-trial-fp-mul-order gnu-ee-trial-static-arg-order gnu-ee-trial-addu-inplace span5 span5b gnu-ee-trial gnu-ee-trial-divpad gnu-ee-trial-divpad-blockmove gnu-ee-trial-divpad-mulfeed gnu-ee-trial-divpad-loadfeed gnu-ee-trial-divpad-loadwriteback gnu-ee-trial-divpad-division-only gnu-ee-trial-move-order gnu-ee-trial-arg-clear gnu-ee-trial-p2align r5900-mfc1 r5900-loop6 ee-delay-swap
     sdk991111 sdk991111cxx sdk991111loopconstants sdk991111sync sdk991111sq sdk991111sumstore sdk-divpad ee-frozen"
SELECTORS=${*:-$(echo $ALL)}
DL=${DOWNLOADS:-$ROOT/build/downloads}
W=${WORK:-/tmp/rac5-gnu-ee}
J=$(nproc)
mkdir -p "$DL" "$W" "$OUT"
OUT=$(cd "$OUT" && pwd)

fetch() {  # fetch FILE SHA256 URL
  [ -f "$DL/$1" ] || curl -fL --retry 3 -o "$DL/$1" "$3"
  echo "$2  $DL/$1" | sha256sum --check --quiet
}
fetch gnu-ee-binutils-gcc-1.1.tar.gz 1f518043e252d6eda726386971d52eda26541ab936ea73a9783d73712b595f92 \
  "https://web.archive.org/web/20060518234647id_/http://ps2dev.sourceforge.net:80/downloads/ee/gnu-ee-binutils-gcc-1.1.tar.gz"

tree() {  # tree NAME PATCH...: a fresh source tree with the patches applied in order
  # (PATCH may be FUZZ:PATH, for a patch whose context needs more than patch's default fuzz)
  rm -rf "$W/$1" && mkdir -p "$W/$1"
  tar xzf "$DL/gnu-ee-binutils-gcc-1.1.tar.gz" -C "$W/$1"
  mv "$W/$1/gnu-ee-binutils-gcc" "$W/$1/src"
  local name=$1 spec fuzz; shift
  for spec in "$@"; do
    fuzz=2
    case $spec in [0-9]:*) fuzz=${spec%%:*}; spec=${spec#*:} ;; esac
    (cd "$W/$name/src" && patch -p1 -s -F"$fuzz" --no-backup-if-mismatch < "$spec")
  done
}

sums() {  # sums NAME: check the patched sources against the hashes on stdin
  (cd "$W/$1/src" && sha256sum --check --quiet) || { echo "$1: patched sources differ"; exit 1; }
}

GAS_FLAGS="-O2 -fno-strict-aliasing -fcommon -std=gnu89 -D_GNU_SOURCE -w"
build_gas() {  # build_gas NAME OUTPUT: the assembler alone, built in its tree
  (cd "$W/$1/src" \
     && CC="gcc -m32" CFLAGS="$GAS_FLAGS" ./configure --target=mips64r5900-sf-elf \
          --host=i686-linux-gnu --build=i686-linux-gnu --disable-nls \
     && make -j"$J" all-gas CC="gcc -m32" CFLAGS="$GAS_FLAGS") > "$W/$1.log" 2>&1 \
    || { tail -30 "$W/$1.log"; exit 1; }
  mkdir -p "$(dirname "$2")" && cp "$W/$1/src/gas/as-new" "$2"
}

ensure_bison() {  # bison 1.28: the 1999 grammars need its skeleton
  fetch bison-1.28.tar.gz c5d3e4858e17cb440cee9de7837f07277bcfb03507e9d2f0c506cab5efe36c3a \
    https://ftp.gnu.org/gnu/bison/bison-1.28.tar.gz
  if [ ! -x "$W/bison/bin/bison" ]; then
    rm -rf "$W/bison-1.28" && tar xzf "$DL/bison-1.28.tar.gz" -C "$W"
    (cd "$W/bison-1.28" && CC="gcc -std=gnu89" CFLAGS="-O2 -fcommon" \
       ./configure --prefix="$W/bison" && make -j"$J" && make install) > "$W/bison.log" 2>&1
  fi
  export BISON_SIMPLE=$W/bison/share/bison.simple BISON_HAIRY=$W/bison/share/bison.hairy
}

F="-O2 -fno-strict-aliasing -fcommon -std=gnu89 -D_GNU_SOURCE"
build_gcc() {  # build_gcc NAME TARGET...: configure NAME's tree out of tree, make TARGETs in gcc/
  # The recorded compilers were configured without the assembler alignment probes, so their
  # cc1 writes `.align N`; a combined-tree configure finds the gas sources and selects
  # `.p2align N`, which assembles to other object bytes. The two auto-host.h macros are
  # therefore turned off after configure for the existing profiles. The SN compiler writes
  # `.p2align N`, and so do the two profiles that keep the macros.
  local name=$1 b=$W/$1/build path_map= host_flags=$F; shift
  if [ "$name" = gnu-ee-trial-divpad-division-only ]; then
    path_map=" -ffile-prefix-map=$W/$name=/rac5-gnu-ee/division-only"
    host_flags="$F$path_map"
  elif [ "$name" = gnu-ee-trial-divpad-sqrt-only ]; then
    path_map=" -ffile-prefix-map=$W/$name=/rac5-gnu-ee/sqrt-only"
    host_flags="$F$path_map"
  elif [ "$name" = gnu-ee-trial-leaf-return-split ]; then
    path_map=" -ffile-prefix-map=$W/$name=/rac5-gnu-ee/leaf-return-split"
    host_flags="$F$path_map"
  elif [ "$name" = gnu-ee-trial-repeated-argument ]; then
    path_map=" -ffile-prefix-map=$W/$name=/rac5-gnu-ee/repeated-argument"
    host_flags="$F$path_map"
  elif [ "$name" = gnu-ee-trial-fp-mul-order ]; then
    path_map=" -ffile-prefix-map=$W/$name=/rac5-gnu-ee/fp-mul-order"
    host_flags="$F$path_map"
  elif [ "$name" = gnu-ee-trial-stack-slots ]; then
    path_map=" -ffile-prefix-map=$W/$name=/rac5-gnu-ee/stack-slots"
    host_flags="$F$path_map"
  elif [ "$name" = gnu-ee-trial-static-arg-order ]; then
    path_map=" -ffile-prefix-map=$W/$name=/rac5-gnu-ee/static-arg-order"
    host_flags="$F$path_map"
  fi
  ensure_bison
  rm -rf "$b" && mkdir "$b"
  (cd "$b" \
     && printf 'obstack.o gcc.o mkstemp.o: override CFLAGS = -g%s\n' "$path_map" > host-flags.mk \
     && CC="gcc -m32" CFLAGS="$host_flags" bash "$W/$name/src/configure" --target=mips64r5900-sf-elf \
          --host=i686-linux-gnu --build=i686-linux-gnu --disable-nls --enable-languages=c \
          --without-headers \
     && if [ "$name" = gnu-ee-trial-p2align ] || [ "$name" = gnu-ee-trial-stack-slots ]; then
          grep -Fxq '#define HAVE_GAS_MAX_SKIP_P2ALIGN 1' gcc/auto-host.h &&
            grep -Fxq '#define HAVE_GAS_BALIGN_AND_P2ALIGN 1' gcc/auto-host.h
        else
          sed -i -e 's|^#define HAVE_GAS_MAX_SKIP_P2ALIGN 1$|/* #undef HAVE_GAS_MAX_SKIP_P2ALIGN */|' \
                 -e 's|^#define HAVE_GAS_BALIGN_AND_P2ALIGN 1$|/* #undef HAVE_GAS_BALIGN_AND_P2ALIGN */|' \
                 gcc/auto-host.h && ! grep -q '^#define HAVE_GAS_.*P2ALIGN' gcc/auto-host.h
        fi \
     && make -j"$J" all-libiberty \
     && make -C gcc -f Makefile -f "$b/host-flags.mk" LANGUAGES=c \
          "CC=gcc -m32" "CFLAGS=$host_flags" BISON="$W/bison/bin/bison" \
          insn-flags.h insn-codes.h insn-config.h \
     && make -C gcc -f Makefile -f "$b/host-flags.mk" -j"$J" LANGUAGES=c "CC=gcc -m32" \
          "CFLAGS=$host_flags" BISON="$W/bison/bin/bison" "$@") > "$W/$name.log" 2>&1 \
    || { tail -30 "$W/$name.log"; exit 1; }
}

# Sony EE-GCC 2.9-ee-991111-01: the GPL GNU toolchain of the SDK, as the public snapshot keeps it
# (only its ee/ tree is used). git checks the commit, so no archive hash is needed.
SDK_REPO=https://github.com/SSXModding/ps2-ee-toolchain.git
SDK_COMMIT=b595ded606227e93b8c4a447446c1d2ac093827d
sdk_tree() {  # sdk_tree NAME PATCH...: the snapshot's ee/ tree with the grammar fix and PATCHes
  local name=$1 spec strip; shift
  if [ ! -d "$W/sdk.git" ]; then
    git clone --quiet --bare "${SDK_SOURCE:-$SDK_REPO}" "$W/sdk.git"
  fi
  [ "$(git -C "$W/sdk.git" rev-parse --verify --quiet "$SDK_COMMIT^{commit}")" = "$SDK_COMMIT" ] \
    || { echo "the SDK compiler snapshot lacks commit $SDK_COMMIT"; exit 1; }
  rm -rf "$W/$name" && mkdir -p "$W/$name"
  git -C "$W/sdk.git" archive "$SDK_COMMIT" ee | tar x -C "$W/$name"
  mv "$W/$name/ee" "$W/$name/src"
  for spec in "$P/sdk/bison-grammar.patch" "$@"; do
    strip=1; grep -q '^+++ b/ee/' "$spec" && strip=2
    (cd "$W/$name/src" && patch -p"$strip" -s --no-backup-if-mismatch < "$spec")
  done
}

SDK_FLAGS="-O2 -fcommon -std=gnu89 -D_GNU_SOURCE"
build_sdk() {  # build_sdk NAME: cc1, cpp and xgcc of NAME's SDK tree, the way RAC2's recipe does
  local name=$1 b=$W/$1/build languages=c compiler=cc1 host_flags=$SDK_FLAGS path_map= prefix=$W/$1/install
  if [ "$name" = sdk991111cxx ]; then  # nothing in it depends on WORK
    languages="c c++" compiler=cc1plus prefix=/rac5-gnu-ee/sdk991111cxx/install
    path_map=" -ffile-prefix-map=$W/$name=/rac5-gnu-ee/sdk991111cxx" host_flags="$SDK_FLAGS$path_map"
  fi
  ensure_bison
  rm -rf "$b" && mkdir "$b"
  (cd "$b" \
     && printf "%s: override CFLAGS = -g$path_map\n" \
          'version.o real.o getpwd.o mbchar.o dyn-string.o splay-tree.o obstack.o gcc.o mkstemp.o' \
          > host-flags.mk \
     && CC="gcc -m32" CXX="g++ -m32" CFLAGS="$host_flags" bash "$W/$name/src/configure" \
          --target=ee --host=i686-linux-gnu --build=i686-linux-gnu --disable-nls \
          --enable-languages="${languages// /,}" --without-headers --disable-sim --without-sim \
          --prefix="$prefix" \
     && make -j"$J" all-libiberty \
     && make -C gcc -f Makefile -f "$b/host-flags.mk" LANGUAGES="$languages" \
          "CC=gcc -m32" "CFLAGS=$host_flags" BISON="$W/bison/bin/bison" \
          insn-flags.h insn-codes.h insn-config.h \
     && make -C gcc -f Makefile -f "$b/host-flags.mk" -j"$J" LANGUAGES="$languages" "CC=gcc -m32" \
          "CFLAGS=$host_flags" BISON="$W/bison/bin/bison" "$compiler" cpp xgcc) > "$W/$name.log" 2>&1 \
    || { tail -30 "$W/$name.log"; exit 1; }
  mkdir -p "$OUT/$name" && cp "$b/gcc/xgcc" "$b/gcc/cpp" "$b/gcc/$compiler" "$OUT/$name/"
}

# The source hashes of the trial chains (gcc/ only: their assembler is not used).
TRIAL_SUMS='4a6a1ae14448e504eef4f58450973ebcd6c3ba45fdf204961642f0b97138fb8a  gcc/config/mips/mips.c
87d59c06d047cf7252349cb02aebc266f8b4dcecd537c827e6ec3966a10bbfc3  gcc/config/mips/mips.h
9720897dc353fd246c6f94d5882c3beb16c81fa9e42438ee8d184c8a78a581ad  gcc/config/mips/mips.md
38d52727addc0b0b299700835788808cf23fe59c863a961cdd6f28170faaf3cc  gcc/toplev.c'
DIVPAD_SUMS='ff5708db23c460aa019540b74c650e753d5153a05a46ff179591364e6c82c48b  gcc/config/mips/mips.c
449196c4bb84fd66d303e992b75f12d3ec334a1310d7ff499bbf7f5bfcafbd72  gcc/config/mips/mips.h
00a081d09e8fc9bf3d004cf21760a4f48c68144d0a996c306f17ae09317445d9  gcc/config/mips/mips.md
f6e51faa3f727baad7f70a8c45d3c0eca573c367dfc26b11bb09d3b890770d51  gcc/toplev.c'

for selector in $SELECTORS; do
  case $selector in
  pinned|gnu-ee-trial-p2align)
    tree "$selector" "$P/0000-rac5-pinned-base.patch"
    sums "$selector" <<'SUMS'
c76c0bec5b56c198381ab2a4fc60c161a4287e8312d7d1fdea3d1e6a0e1af614  gcc/config/mips/mips.c
52f470a043ffbba535582e2f08a8353d23bbf6521b1b63e241847f464891d9e6  gcc/config/mips/mips.h
b22dfff81e41d3d378b1f35a231d2c11b60700967d6faf70b820f6300caf81d6  gas/config/tc-mips.c
8d530eb7ccfef3b7f9c11d7bc9ea51e4c76b54afc12ca84e699435a57eabb031  gcc/c-gperf.h
SUMS
    (cd "$W/$selector/src" && patch -p1 -s --no-backup-if-mismatch \
       < "$P/0001-rac5-short-loop-six.patch")
    mkdir -p "$OUT/$selector"
    if [ "$selector" = pinned ]; then
      build_gcc "$selector" cc1 cpp
      (cd "$W/$selector/build" && make -j"$J" all-gas) >> "$W/$selector.log" 2>&1 \
        || { tail -30 "$W/$selector.log"; exit 1; }
      cp "$W/$selector/build/gcc/cc1" "$W/$selector/build/gcc/cpp" "$OUT/$selector/"
      cp "$W/$selector/build/gas/as-new" "$OUT/$selector/as"
    else
      build_gcc "$selector" cc1 cpp xgcc
      cp "$W/$selector/build/gcc/cc1" "$W/$selector/build/gcc/cpp" "$W/$selector/build/gcc/xgcc" "$OUT/$selector/"
    fi
    ;;
  span5)
    tree span5 "$P/lombyte/0020-gas-absolute-unknown-symbol.patch" \
               "$P/lombyte/0027-gas-inline-float-literals.patch" \
               "$P/0005-rac5-gas-span5.patch"
    sums span5 <<'SUMS'
80fa8a9de409d67685f619b9fe438f1d9c8d595dd74fffa201626ca24caaed76  gas/config/tc-mips.c
SUMS
    build_gas span5 "$OUT/span5/as-rac5span5"
    ;;
  span5b)
    tree span5b "$P/0005-rac5-gas-span5.patch" "$P/0006-rac5-gas-span5b.patch"
    sums span5b <<'SUMS'
5620e21ae2a48e3531442e14434464cd21fe91fc98e147fab1a95f8b2580c1e4  gas/config/tc-mips.c
SUMS
    build_gas span5b "$OUT/span5b/as-rac5span5b"
    ;;
  ee-delay-swap)
    tree "$selector" "$P/0063-rac5-gas-delay-slot-swap.patch"
    sums "$selector" <<'SUMS'
5fa40827e598cfeafd96185de14557248d179141bdbf1c6d8ade02e6a4c232cf  gas/config/tc-mips.c
SUMS
    build_gas "$selector" "$OUT/$selector/as"
    ;;
  gnu-ee-trial-shared-mask-call-join)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0007-rac5-gnu-ee-trial.patch" \
      "$P/0053-rac5-shared-mask-call-join.patch"
    sums "$selector" <<'SUMS'
07ea5c7d5a34468fb248ccf449466303e47fb521396321e8e8cffef3a8ed5a6e  gcc/final.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0007-rac5-gnu-ee-trial.patch"
    sums "$selector" <<< "$TRIAL_SUMS"
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-stack-slots)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0061-rac5-sn-code-generation.patch"
    sums "$selector" <<'SUMS'
b58caecbaf8df163f6bc307659bc6fc507d924013c9dbf0dc27214973c1b40a4  gcc/calls.c
57fe95a73ff81e025227dcfb2926659dd2a35cb58af5c9e1961cf95f24be86c2  gcc/config/mips/mips.c
665d11291be2228c54cce1d07e9bd7e96f2e7fcf7218c112d97c9f6f6c944860  gcc/config/mips/mips.h
5e38de14f771669c28c06db244afa9b3affe600b84fef377239f86933fc692b1  gcc/config/mips/mips.md
15965e89870fe920ddca72e331516515654becbece4891db6dca1fe94889a937  gcc/emit-rtl.c
a643482142f5464678244fd90d5231165cfe90314608ff309a70a05dcf89b3e0  gcc/explow.c
6ed0073932c3c58361ce882e19d7a8881ed451d221b3d30f6dd19d0fcd605dfc  gcc/expr.c
f30e8cc035820ed3ece1604df8d75b571557f6214d9900101b669e53d8e951e9  gcc/flags.h
4a02dd967ab95bad14beecac31b6d5450f08e019042dc3b37e2e895e4f414d4e  gcc/flow.c
e80638f378d6c3eb9a7a827bdcabf29a88c22adc6a2283b74c1d6a44f9a05b7c  gcc/fold-const.c
54f3004c63dca9e95cc02b7931b811c9cba71202f38806de862d3ab2ac4316df  gcc/function.c
a17ec6e0ffd177bbe05bab83a1714035c0c70ad48b9d9f1d76a276145834fb28  gcc/gcse.c
ea49b4c56ae614587d56cdb535f33b5c83f3d1997c808bf0f94ec0983a9c01aa  gcc/jump.c
4a4833ca87ccfda9bc7c056e9a51ca7b89d197474572151f01bb4361261230be  gcc/loop.c
50aa6df80a448e1de729d9cc67c095053f8d31c9906c9240fbc233eb21a35ad4  gcc/reload1.c
1a53ddcf8857ecbb98262f136ff7a925c87d46937cf0484628bab07b44507549  gcc/rtl.def
833ce160958dbef7f92d855e09d782d47d8d5cf9b2f0aa1f22e4ad07cb476d60  gcc/stmt.c
104556b6ee67b851a33089bbc8a84fd22cafb0b3f6faa36822a740931dfd0da5  gcc/toplev.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-debug-break)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" \
      "$P/0056-rac5-resumable-debug-break.patch"
    sums "$selector" <<'SUMS'
2f4061f4b615fbcf81ba766dc290b3cd946f1ab044dc608549982f19b5d1f902  gcc/tree.h
f29e95828787741ac0ac2cb07078bef8112e26487102d52563a314bc66c438e4  gcc/c-decl.c
33ec87f338ab32b53f760982b2b1acd4076aa0806c446f18c5ac997cc26e3138  gcc/expr.c
edb3ec6b5217ec9dbb9b54bf20b07acd1b794b97363db66984d3469fd8d1319d  gcc/config/mips/mips.md
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-unsigned-cap-prologue)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" \
      "$P/0055-rac5-unsigned-cap-prologue.patch"
    sums "$selector" <<'SUMS'
d17c2e351b2a9808992cab1e7c2f60c99c4c5655bf9bf378f82dbd9c200df2bd  gcc/final.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-indirect-target-first)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" \
      "$P/0054-rac5-indirect-target-first.patch"
    sums "$selector" <<'SUMS'
ce4a17cb757440d1fb4e1971f7a70cc60e94adc23447233e94f187cc9e60f80d  gcc/local-alloc.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-callback-load)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" \
      "$P/0024-rac5-callback-load.patch"
    sums "$selector" <<'SUMS'
0ec55535608732cc615c8804b3b1ad2154e41add3c696c6994a6a496a73679f5  gcc/local-alloc.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-fp-store-base)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" \
      "$P/0025-rac5-fp-store-base.patch"
    sums "$selector" <<'SUMS'
5aa5871b1018f81ce7f2ec3729a97885cbb0d5014abb69d067fe704cb4e6a7f7  gcc/haifa-sched.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-epilogue-store)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" \
      "$P/0026-rac5-epilogue-store.patch"
    sums "$selector" <<'SUMS'
e61ed9e35921334e8520a54f70f3422b2f2b35da381665d31d5c6c8604b0fb6c  gcc/config/mips/mips.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-mixed-arg-clear)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" \
      "$P/0027-rac5-mixed-argument-clear-order.patch"
    sums "$selector" <<'SUMS'
c16b72348619606ce0531b3452d3850c1c760c47c6a06dd075144321e996304a  gcc/config/mips/mips.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-branch-immediates)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" \
      "$P/0028-rac5-branch-immediates.patch"
    sums "$selector" <<'SUMS'
9a104d006d04d0935091ef8d4c3163d0b90a318e69907b2703174c77db95a606  gcc/jump.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-latch-increment)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" \
      "$P/0029-rac5-latch-increment.patch"
    sums "$selector" <<'SUMS'
1e832490f4408bf55d5ce8e43fdc7217e1e5223bafab1bd7650c08711acedc48  gcc/haifa-sched.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-scaled-load-address)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" \
      "$P/0030-rac5-scaled-load-address.patch"
    sums "$selector" <<'SUMS'
dae414a2a6e960b11b549b31c88276c1a725e25fced343a3df2d4278e0315415  gcc/local-alloc.c
7d20482d77c25dec07a94e4a72fe76d2a2f36295c72f8932daba21a4d92baff8  gcc/global.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-loop-cursor-first)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0007-rac5-gnu-ee-trial.patch" \
      "$P/0031-rac5-loop-cursor-allocation.patch"
    sums "$selector" <<'SUMS'
39923a9a9199b4c3098616cbade87b81530cf08f3155763b098791715b8f48e3  gcc/global.c
f11a163f71848fdf4e4277b98a26e39ad9a6a712e478fd959c939665d712019b  gcc/config/mips/mips.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-callback-result)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" \
      "$P/0032-rac5-callback-result-preference.patch"
    sums "$selector" <<'SUMS'
2caf3fb9cabff51c11dab44691fa8292ce52ac013151ece2bf57b185baaa5f88  gcc/local-alloc.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-indexed-bound)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" \
      "$P/0033-rac5-indexed-bound-order.patch"
    sums "$selector" <<'SUMS'
4834a3d03c8b700545ac16eb04c4ab15eca72ed983f2d8a31b737d72cf6077dd  gcc/config/mips/mips.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-call-field-base)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" \
      "$P/0035-rac5-call-field-base.patch"
    sums "$selector" <<'SUMS'
723a353fc51dfa3d4c1b14e7764000cacd3840ede96502b8ab21d219fa3e5f1f  gcc/config/mips/mips.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-stride-cse)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" \
      "$P/0036-rac5-stride-cse.patch"
    sums "$selector" <<'SUMS'
99a9713cdc120e002d096d8a7a807c52c37e0165a3bc114892661ef2b9b5470a  gcc/cse.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-entry-address)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" \
      "$P/0037-rac5-entry-address.patch"
    sums "$selector" <<'SUMS'
0395188e9c6986ef69339b7fb2ac8080b88d888b7599be32cd28eed4d6dca018  gcc/config/mips/mips.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-byte-branch-frame)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch"       "$P/0038-rac5-byte-branch-frame.patch"
    sums "$selector" <<'SUMS'
a4b151f6703d67e638cda60e35d3f8a9080325d112aa014b46649f23d1daa5c3  gcc/config/mips/mips.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-saved-register-order)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" "$P/0039-rac5-saved-register-order.patch"
    sums "$selector" <<'SUMS'
7a5ab96b73596a1282a0eacaf29e04f78041987821a228fe6539decb640c82d6  gcc/config/mips/mips.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-mode-mask-update)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" "$P/0040-rac5-mode-mask-update.patch"
    sums "$selector" <<'SUMS'
27e44b8a7052db03dd074fc294123f72716ae2d5b03f3ecea79e0d93c01dc824  gcc/config/mips/mips.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-indexed-call-result)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" "$P/0041-rac5-indexed-call-result.patch"
    sums "$selector" <<'SUMS'
16f5128cba980307fc2da321505d7faac12704dc98c514cf86a7c11558fc015d  gcc/config/mips/mips.c
b77dca2a6191003449391cc57ed7fde81aa80718f87c96521105b606ac13b4ce  gcc/reorg.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-affine-preheader)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" "$P/0042-rac5-affine-preheader.patch"
    sums "$selector" <<'SUMS'
96e3e2a7b7f1ba084f03cf316ee7171fde5344000133347e69a947cc925791c0  gcc/config/mips/mips.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-scaled-table-base)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" "$P/0043-rac5-scaled-table-base.patch"
    sums "$selector" <<'SUMS'
3e606215543e172398aa3fedee45fe9793885a6be758cc0d6ab57cedf77ee15e  gcc/config/mips/mips.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-static-float-store)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" "$P/0044-rac5-static-float-store.patch"
    sums "$selector" <<'SUMS'
7a81dafe0645e2d9d6d75301583b777c31024ff263d9c7cce0476dd896aa05d1  gcc/config/mips/mips.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-predicate-return)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" "$P/0045-rac5-predicate-return.patch"
    sums "$selector" <<'SUMS'
5b42ccc8b8259c4dd6374e61e28e10b10bc0ffff9f665abe5302c26a583f2c10  gcc/reorg.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-returned-slot-address)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0007-rac5-gnu-ee-trial.patch" "$P/0046-rac5-returned-slot-address.patch"
    sums "$selector" <<< "${TRIAL_SUMS/4a6a1ae14448e504eef4f58450973ebcd6c3ba45fdf204961642f0b97138fb8a/790ae1681e6831731e5a09cb6f8af288256a236f4620e9fde7c42dcb16d5c420}"
    build_gcc "$selector" cc1
    mkdir -p "$(dirname "$OUT/$selector/cc1")" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-vector-field-order)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" "$P/0047-rac5-vector-field-order.patch"
    sums "$selector" <<'SUMS'
06dc0d22e3824cc4e27b2da4a820317ff98aec89f772d98b241fc90d3d509473  gcc/config/mips/mips.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-fallthrough-latch)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" "$P/0049-rac5-fallthrough-latch-alignment.patch"
    sums "$selector" <<'SUMS'
000c9d5f3db14eebb27282546fd75e02c8be997359c8a743be9bacc8bf5f1447  gcc/final.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-callback-state-order)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" "$P/0048-rac5-callback-state-order.patch"
    sums "$selector" <<'SUMS'
be81dc04a6ae907848c3e157c9156212865d0a0ee2eb7454db2e46ed47074cba  gcc/config/mips/mips.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-fp-join-store)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" \
      "$P/0034-rac5-fp-join-store.patch"
    sums "$selector" <<'SUMS'
57c65472430e9d0d19566f0acd14b94a7b223029718384c0d7fd0760571e2e19  gcc/config/mips/mips.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-counter-order)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" \
      "$P/0023-rac5-counter-before-symbolic-read.patch"
    sums "$selector" <<'SUMS'
99a6924d714c58bf3184b05c2dd4b745d55983a5ea3cb121d162ad85d47601b4  gcc/haifa-sched.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-stride-split)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" \
      "$P/0022-rac5-stride-temporaries.patch"
    sums "$selector" <<'SUMS'
40e334c3980e2e7dbc102f4613aa3aee940122d0390798fab342c40521f85335  gcc/local-alloc.c
7256f8b7d3707050f1a2872737e507515d32b76bb0d189797e72cee1cb6f8bcd  gcc/config/mips/mips.md
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-call-range-order)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" \
      "$P/0021-rac5-local-call-range-order.patch"
    sums "$selector" <<'SUMS'
6be198954c8c709da0bbcb0809d3bb12f000d769446c6bdf8517f3382831ca1d  gcc/local-alloc.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-leaf-return-split)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" \
      "$P/0020-rac5-leaf-return-split.patch"
    sums "$selector" <<'SUMS'
a51fbd925912d543d60e8931a615a8b5542cf981f05976662150b4275642cc9d  gcc/toplev.c
81621f5c221d0ff0a78caec328bc6e156d1a4064ec91da5145f0b132b3631acd  gcc/calls.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-repeated-argument)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0007-rac5-gnu-ee-trial.patch" \
      "$P/0058-rac5-repeated-argument.patch"
    sums "$selector" <<< "$TRIAL_SUMS"
    sums "$selector" <<'SUMS'
48421d193cca57d6541892300f78c26fcbfdaaeceef4d1fa9d737b84853cae31  gcc/haifa-sched.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-fp-mul-order)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0007-rac5-gnu-ee-trial.patch" \
      "$P/0019-rac5-fp-multiply-ready-order.patch"
    sums "$selector" <<< "$TRIAL_SUMS"
    sums "$selector" <<'SUMS'
6a7680c92c5969ab4112f19f62358bdb6ce4ba8994385cec1575b9e6524a61d1  gcc/haifa-sched.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-divpad|gnu-ee-trial-divpad-blockmove)
    if [ "$selector" = gnu-ee-trial-divpad ]; then
      tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" \
        "$P/0002-rac5-div-pad.patch" "$P/0003-rac5-upstream-saves-divpad.patch"
      sums "$selector" <<< "$DIVPAD_SUMS"
    else
      # 0004 was written against a copy whose surrounding lines moved: fuzz 3.
      tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" \
        "$P/0002-rac5-div-pad.patch" "$P/0003-rac5-upstream-saves-divpad.patch" \
        "3:$P/0004-rac5-blockmove-loopcount.patch"
      sums "$selector" <<< "$(echo "$DIVPAD_SUMS" | sed \
        's|^ff5708db[0-9a-f]*  |06428491afd23d48c90d37bba68ef3bdb496d3073ce76437f66c2619406998e0  |')"
    fi
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-divpad-sqrt-only)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" \
      "$P/0002-rac5-div-pad.patch" "$P/0003-rac5-upstream-saves-divpad.patch" "$P/0057-rac5-divpad-sqrt-only.patch"
    sums "$selector" <<< "$(echo "$DIVPAD_SUMS" | sed \
      's|^ff5708db[0-9a-f]*  |2548705e1758acf1c7a848853d2ee037610c73c0230f9e7cda1e59b5d92ed97b  |')"
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-divpad-division-only)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" \
      "$P/0002-rac5-div-pad.patch" "$P/0003-rac5-upstream-saves-divpad.patch" "$P/0017-rac5-divpad-division-only.patch"
    sums "$selector" <<< "$(echo "$DIVPAD_SUMS" | sed 's|^ff5708db23c460aa019540b74c650e753d5153a05a46ff179591364e6c82c48b  |d713c5b1a082d2852d9782249140f95e2cf184b89e1bb0e6006b26c5346b15b8  |; s|^00a081d09e8fc9bf3d004cf21760a4f48c68144d0a996c306f17ae09317445d9  |849af4e0700b017c6142dd2ef321e845a7c5ed8f5a8288492ce599d646c11161  |')"
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-divpad-mulfeed)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" \
      "$P/0002-rac5-div-pad.patch" "$P/0003-rac5-upstream-saves-divpad.patch" "$P/0010-rac5-divpad-mulfeed.patch"
    sums "$selector" <<< "$(echo "$DIVPAD_SUMS" | sed \
      's|^ff5708db[0-9a-f]*  |9ca648f39ccc90d5c58dc3a7794b24ba9877b1e8b8325a48ad42f24e1efb0fc8  |')"
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-divpad-loadfeed)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" \
      "$P/0002-rac5-div-pad.patch" "$P/0003-rac5-upstream-saves-divpad.patch" "$P/0013-rac5-divpad-loadfeed.patch"
    sums "$selector" <<< "$(echo "$DIVPAD_SUMS" | sed \
      's|^ff5708db[0-9a-f]*  |e6063cc19d70ceff8468f6ac910f2d18fe59c0ffa80e6a82a477753dadf0f387  |')"
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-divpad-loadwriteback)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" \
      "$P/0002-rac5-div-pad.patch" "$P/0003-rac5-upstream-saves-divpad.patch" "$P/0013-rac5-divpad-loadfeed.patch" "$P/0014-rac5-divpad-loadwriteback.patch"
    sums "$selector" <<< "$(echo "$DIVPAD_SUMS" | sed \
      's|^ff5708db[0-9a-f]*  |1203b48e2af73734388d60a69244831c940a9356038d8b8be1a80753c962a572  |')"
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-addu-inplace)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" "$P/0016-rac5-addu-inplace.patch"
    sums "$selector" <<'SUMS'
0e2927e2eb6a49de933128146c3616405251fdd26494138a4f71cb5e34aee4e8  gcc/config/mips/mips.md
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-move-order)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" \
      "$P/0011-rac5-gpr-move-order.patch"
    sums "$selector" <<'SUMS'
30eef88cf369096f6beb101d37c73492803df73d3a546d62f2accb8238ab23fa  gcc/haifa-sched.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-leaf-multiply-shift)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" "$P/0052-rac5-leaf-multiply-shift.patch"
    sums "$selector" <<'SUMS'
7efc2eea997fed0ffc8913f4ba8b2cadc4c99479c759c4ddac4c61cdb88dd5c7  gcc/final.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-static-call-status)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" "$P/0051-rac5-static-call-status-order.patch"
    sums "$selector" <<'SUMS'
bdfffcd50a5b568df099441d1bb3d7bb455a218d39a679a5a35d6cd1c75a0207  gcc/final.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-static-arg-save-order)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" \
      "$P/0018-rac5-static-argument-order.patch" "$P/0050-rac5-second-saved-register-order.patch"
    sums "$selector" <<'SUMS'
b091baeb1887e3371e6ad5a7ecd5c44efe44bfbe6c79841ab81a8c9506800968  gcc/haifa-sched.c
0a9d40d77cf98beb17bb0baac004381aaa57205f5109e92aac46054b8a931336  gcc/config/mips/mips.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-static-arg-order)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" \
      "$P/0018-rac5-static-argument-order.patch"
    sums "$selector" <<'SUMS'
b091baeb1887e3371e6ad5a7ecd5c44efe44bfbe6c79841ab81a8c9506800968  gcc/haifa-sched.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  gnu-ee-trial-arg-clear)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0001-rac5-short-loop-six.patch" \
      "$P/0012-rac5-arg-clear-delay.patch"
    sums "$selector" <<'SUMS'
caf8925e35d3b83952f37496d863d052353d087724118b83847bdbe2cb093c0a  gcc/reorg.c
SUMS
    build_gcc "$selector" cc1
    mkdir -p "$OUT/$selector" && cp "$W/$selector/build/gcc/cc1" "$OUT/$selector/"
    ;;
  r5900-mfc1)
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0008-rac5-gas-r5900-mfc1.patch" \
      "$P/0009-rac5-gas-r5900-generic-dli.patch"
    sums "$selector" <<'SUMS'
afc3bc78dad9e53dfb1d9745800addad15c5095b6bd41c5d035f03901bd5188e  gas/config/tc-mips.c
SUMS
    build_gas "$selector" "$OUT/$selector/as"
    ;;
  r5900-loop6)
    # Without 0009: its generic constants are not the ones of the SN assembler.
    tree "$selector" "$P/0000-rac5-pinned-base.patch" "$P/0008-rac5-gas-r5900-mfc1.patch" \
      "$P/0059-rac5-gas-r5900-loop6.patch" "$P/0062-rac5-gas-r5900-sqrt-operand.patch"
    sums "$selector" <<'SUMS'
f88f1d74f38e4425762055f965ed485c48de415304b3fa00674294008c1de835  gas/config/tc-mips.c
891bbf0c43d59d71bfe86eeff18151a0601850c6e0cda4ae20a9407ce765a179  opcodes/mips-opc.c
SUMS
    build_gas "$selector" "$OUT/$selector/as"
    ;;
  sdk991111|sdk991111cxx)
    sdk_tree "$selector"
    sums "$selector" <<'SUMS'
b1d98424682b11f59b1cd1c539a639cb7874cd3ca78b9cf0806a81dc4d1fd1ac  gcc/c-parse.in
1cc5a1350be8bb84c1dd4057ad74b5da893359afb20ae6628c2c35f17e2befd5  gcc/config/mips/mips.c
177caa696e7de5e58515d1500abce727f8783454b4522fd3e5cd3e0630b99acf  gcc/config/mips/mips.md
SUMS
    build_sdk "$selector"
    ;;
  sdk991111loopconstants)
    sdk_tree "$selector" "$P/0017-rac5-sdk-loop-constants.patch"
    sums "$selector" <<'SUMS'
e6f9c94f6368e0d196010d652b4708fa7c21ad58af7af0e9561d7496e4df7d36  gcc/config/mips/mips.c
SUMS
    build_sdk "$selector"
    ;;
  sdk991111sumstore)
    sdk_tree "$selector" "$P/0015-rac5-sdk-sumstore-padding.patch"
    sums "$selector" <<'SUMS'
b1d98424682b11f59b1cd1c539a639cb7874cd3ca78b9cf0806a81dc4d1fd1ac  gcc/c-parse.in
6d9dcd7d80347f367a4afabf006253c0ff20440ec7ce7867c2814a6e947c3074  gcc/config/mips/mips.h
72b4a254b9a7732d15e56a3441bc42d1ecc46679612940662e08d5d1056fe7d7  gcc/toplev.c
ccd42015922a69bb6bd36695e87ef5f14afb16e096ac512ac9d8aea0d044f18d  gcc/config/mips/mips.c
177caa696e7de5e58515d1500abce727f8783454b4522fd3e5cd3e0630b99acf  gcc/config/mips/mips.md
SUMS
    build_sdk "$selector"
    ;;
  sdk991111sync)
    sdk_tree "$selector" "$HERE/rac5-sync/rac5-sync-cc1.patch"
    sums "$selector" <<'SUMS'
0b289ace3b41744159e694c4feb5d5d417e62098c7ce9de6dd957c87ec114f0e  gcc/tree.h
6e269607f8acc32960ecc14411c81cd1e9c5af858ae1a2fe658e0e5ce2361ba2  gcc/c-decl.c
4a2a36f6b23853faa2118b7926573393d4c0db3fa062f3237ea7ef4b8b9165a6  gcc/expr.c
1bf75d88be2d93a865f2eeced15b90aec2c11c0a5ebea4e8d193f088a7fa11a4  gcc/config/mips/mips.md
SUMS
    build_sdk "$selector"
    ;;
  sdk991111sq)
    sdk_tree "$selector" "$HERE/rac5-sq/0001b-rac5-sregs-quad-and-order.patch"
    sums "$selector" <<'SUMS'
bd48c981989a05c8eeec163644d10d662209baf43b60d2e80cc5bd4bcd2e5be9  gcc/config/mips/mips.c
SUMS
    build_sdk "$selector"
    ;;
  sdk-divpad)
    sdk_tree "$selector" "$P/0002-rac5-div-pad.patch"
    sums "$selector" <<'SUMS'
1d529a688f9f629c6144940db3a82c3718c044b03f1920886a9924e5663ca25c  gcc/toplev.c
88b7db2e1995f51cbca9c4a67ee820db56f3bb5975385e85e06c9b7552ead34c  gcc/config/mips/mips.c
a7ee1344d9b95b6e962b136111dbb424b7f69cc0d690fd98e51202e72288448c  gcc/config/mips/mips.h
d57c5a32d08442ef73bb4701fd0ac2fbe2656efc49b54ba9169e6c19204b7834  gcc/config/mips/mips.md
SUMS
    build_sdk "$selector"
    ;;
  ee-frozen)
    tree "$selector"
    sums "$selector" <<'SUMS'
a0b3fa03a084d4382e6e9c4ca6b9184e3d21f726fb1406aa4d59eb50b8fbb5f1  gas/config/tc-mips.c
SUMS
    build_gas "$selector" "$OUT/$selector/as"
    ;;
  *)
    echo "unknown selector: $selector ($(echo $ALL))"; exit 2 ;;
  esac
done

# Each binary next to its pin: equal on the build host of the pins, different elsewhere.
python3 - "$ROOT" "$OUT" $SELECTORS <<'PY'
import hashlib, json, sys
from pathlib import Path
root, out, selectors = Path(sys.argv[1]), Path(sys.argv[2]), sys.argv[3:]
boot = json.loads((root / "config/boot/compiler_trial.json").read_text(encoding="utf-8"))
level = json.loads((root / "config/levels/compiler_trial.json").read_text(encoding="utf-8"))
rows = []
for selector in selectors:
    if selector == "pinned":
        rows += [(f"pinned/{name}", boot["tools"][f"{name}_sha256"]) for name in ("cpp", "cc1", "as")]
    elif selector in ("gnu-ee-trial-divpad-sqrt-only", "gnu-ee-trial-repeated-argument"):
        digest = hashlib.sha256((out / selector / "cc1").read_bytes()).hexdigest()
        print(f"{selector}/cc1 {digest}  diagnostic only, unpinned")
    elif selector in ("span5", "span5b", "ee-delay-swap"):
        tools = boot["extra_assemblers"][selector]["tools"]
        rows.append((f"{selector}/{tools['assembler']}", tools["assembler_sha256"]))
    elif selector in ("r5900-mfc1", "r5900-loop6", "ee-frozen"):
        rows.append((f"{selector}/as", level["extra_assemblers"][selector]["tools"]["as_sha256"]))
    elif selector.startswith("sdk") or selector == "gnu-ee-trial-p2align":
        tools = boot["extra_compilers"][selector]["tools"]
        rows += [(f"{selector}/xgcc", tools["driver_sha256"]),
                 (f"{selector}/cpp", tools["cpp_sha256"]),
                 (f"{selector}/{tools['cc1']}", tools["cc1_sha256"])]
    else:
        rows.append((f"{selector}/cc1", boot["extra_compilers"][selector]["tools"]["cc1_sha256"]))
for name, pin in rows:
    actual = hashlib.sha256((out / name).read_bytes()).hexdigest()
    print(f"{name:36} {actual[:16]}  {'= pin' if actual == pin else 'differs from pin ' + pin[:16]}")
PY
