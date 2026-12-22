/* RAC5 role
 * Symbol: func_01E961C0
 * Name: AddUnpackedDoubles
 * Kind: descriptive
 * Subsystem: Runtime / Floating point
 * Confidence: high
 * Behavior: Adds two unpacked double-precision numbers with a 64-bit fraction.
 *   Handles NaN, infinity and zero first, aligns the exponents while keeping a
 *   sticky bit, adds or subtracts the fractions by sign and normalizes the
 *   result into the caller's record.
 * Evidence: dpadd and dpsub call this body under the name __add_d. Two
 *   infinities of opposite sign return the shared NaN record thenan.
 * Scope: SCUS_976.15, BOOT 0x01E961C0, one placement
 */

/* USA boot 0x01E961C0, 576 bytes. Follows _fpadd_parts of the public GCC
 * 2.95.3 gcc/config/fp-bit.c; adapted from the accepted
 * src/levels/frontend/FRONTEND_0235C8.c with the boot NaN record.
 */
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

typedef enum {
    CLASS_SNAN = 0,
    CLASS_QNAN = 1,
    CLASS_ZERO = 2,
    CLASS_NUMBER = 3,
    CLASS_INFINITY = 4
} Cls;

typedef struct {
    Cls cls;
    unsigned int sign;
    int exp;
    union {
        unsigned long long ll;
    } fraction;
} Fp;

extern Fp thenan;

static inline int isnan(Fp *x)
{
    return x->cls == CLASS_SNAN || x->cls == CLASS_QNAN;
}

static inline int isinf(Fp *x)
{
    return x->cls == CLASS_INFINITY;
}

static inline int iszero(Fp *x)
{
    return x->cls == CLASS_ZERO;
}

Fp *func_01E961C0(Fp *a, Fp *b, Fp *tmp)
{
    long long tfraction;
    int a_normal_exp;
    int b_normal_exp;
    unsigned long long a_fraction;
    unsigned long long b_fraction;

    if (isnan(a))
        return a;
    if (isnan(b))
        return b;
    if (isinf(a)) {
        if (isinf(b) && a->sign != b->sign)
            return &thenan;
        return a;
    }
    if (isinf(b))
        return b;
    if (iszero(b)) {
        if (iszero(a)) {
            *tmp = *a;
            tmp->sign = a->sign & b->sign;
            return tmp;
        }
        return a;
    }
    if (iszero(a))
        return b;

    {
        int diff;
        a_normal_exp = a->exp;
        b_normal_exp = b->exp;
        a_fraction = a->fraction.ll;
        b_fraction = b->fraction.ll;
        diff = a_normal_exp - b_normal_exp;
        if (diff < 0)
            diff = -diff;
        if (diff < 64) {
            while (a_normal_exp > b_normal_exp) {
                b_normal_exp++;
                b_fraction = (b_fraction & 1) | (b_fraction >> 1);
            }
            while (b_normal_exp > a_normal_exp) {
                a_normal_exp++;
                a_fraction = (a_fraction & 1) | (a_fraction >> 1);
            }
        } else {
            if (a_normal_exp > b_normal_exp) {
                b_normal_exp = a_normal_exp;
                b_fraction = 0;
            } else {
                a_normal_exp = b_normal_exp;
                a_fraction = 0;
            }
        }
    }
    if (a->sign != b->sign) {
        if (a->sign) {
            tfraction = -a_fraction + b_fraction;
        } else {
            tfraction = a_fraction - b_fraction;
        }
        if (tfraction >= 0) {
            tmp->sign = 0;
            tmp->exp = a_normal_exp;
            tmp->fraction.ll = tfraction;
        } else {
            tmp->sign = 1;
            tmp->exp = a_normal_exp;
            tmp->fraction.ll = -tfraction;
        }
        while (tmp->fraction.ll < 0x1000000000000000ULL && tmp->fraction.ll) {
            tmp->fraction.ll <<= 1;
            tmp->exp--;
        }
    } else {
        tmp->sign = a->sign;
        tmp->exp = a_normal_exp;
        tmp->fraction.ll = a_fraction + b_fraction;
    }
    tmp->cls = CLASS_NUMBER;
    if (tmp->fraction.ll >= 0x2000000000000000ULL) {
        tmp->fraction.ll = (tmp->fraction.ll & 1) | (tmp->fraction.ll >> 1);
        tmp->exp++;
    }
    return tmp;
}
