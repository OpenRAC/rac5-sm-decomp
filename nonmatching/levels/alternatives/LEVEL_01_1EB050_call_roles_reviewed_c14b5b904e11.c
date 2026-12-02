/* GCC 2.95.3 double-to-float conversion at LEVEL_01.REL:0x1EB050.
 * Based on the accepted boot implementation in src/boot/dptofp.c.
 * The pinned compiler and linker reproduce the 84-byte body at all 20
 * level placements with the reviewed unpacker and constructor bindings.
 * Address-only links first differ at +0x10 outside LEVEL_01. Reopen when
 * the strict linker has both call bindings and the vector-length wrappers
 * declare and return the float they forward to their callers.
 */
typedef float DFtype __attribute__((mode(DF)));
typedef float SFtype __attribute__((mode(SF)));
typedef unsigned int UDItype __attribute__((mode(DI)));
typedef unsigned int USItype __attribute__((mode(SI)));

typedef struct {
    int classification;
    unsigned int sign;
    int exponent;
    union {
        UDItype ll;
        USItype words[2];
    } fraction;
} FpNumber;

typedef union {
    DFtype value;
    UDItype bits;
    USItype words[2];
} DoubleBits;

extern void unpack_double(DoubleBits *, FpNumber *) __asm__("func_1EA5A8");
extern SFtype make_float(int, int, int, int) __asm__("func_1EB310");

SFtype func_1EB050(DFtype input)
{
    DoubleBits raw;
    FpNumber unpacked;
    USItype fraction;

    raw.value = input;
    unpack_double(&raw, &unpacked);
    fraction = unpacked.fraction.ll >> 30;
    if ((unpacked.fraction.ll & ((1U << 30) - 1)) != 0)
        fraction |= 1;

    return make_float(unpacked.classification, unpacked.sign,
                      unpacked.exponent, fraction);
}

/* Adapted from public GNU GCC 2.95.3 fp-bit.c; full upstream source: https://github.com/gcc-mirror/gcc/blob/7f236610e99c7a11fb18f056b6446b3c7c40979c/gcc/config/fp-bit.c
 * FSF copyright, GPL-2.0-or-later terms and the original linking exception follow. */

/* This is a software floating point library which can be used instead of
   the floating point routines in libgcc1.c for targets without hardware
   floating point.
 Copyright (C) 1994, 1995, 1996, 1997, 1998 Free Software Foundation, Inc.

This file is free software; you can redistribute it and/or modify it
under the terms of the GNU General Public License as published by the
Free Software Foundation; either version 2, or (at your option) any
later version.

In addition to the permissions in the GNU General Public License, the
Free Software Foundation gives you unlimited permission to link the
compiled version of this file with other programs, and to distribute
those programs without any restriction coming from the use of this
file.  (The General Public License restrictions do apply in other
respects; for example, they cover modification of the file, and
distribution when not linked into another program.)

This file is distributed in the hope that it will be useful, but
WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; see the file COPYING.  If not, write to
the Free Software Foundation, 59 Temple Place - Suite 330,
Boston, MA 02111-1307, USA.  */

/* As a special exception, if you link this library with other files,
   some of which are compiled with GCC, to produce an executable,
   this library does not by itself cause the resulting executable
   to be covered by the GNU General Public License.
   This exception does not however invalidate any other reasons why
   the executable file might be covered by the GNU General Public License.  */

/* This implements IEEE 754 format arithmetic, but does not provide a
   mechanism for setting the rounding mode, or for generating or handling
   exceptions.

   The original code by Steve Chamberlain, hacked by Mark Eichin and Jim
   Wilson, all of Cygnus Support.  */
