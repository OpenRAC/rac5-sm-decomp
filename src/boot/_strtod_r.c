/* RAC5 role
 * Symbol: _strtod_r
 * Name: _strtod_r
 * Kind: recovered
 * Subsystem: C library / Number conversion
 * Confidence: high
 * Behavior: Converts decimal text with an optional sign, fraction and
 *   exponent to the nearest double. It skips leading white space, builds a
 *   first approximation from up to 16 digits and powers of ten, and then
 *   compares it with the exact digits in multiple-precision arithmetic until
 *   the rounding is right. It stores the end of the number through the end
 *   pointer when one is given, returns 0 without digits, and sets the error
 *   number 34 with infinity or 0 when the value is out of range.
 * Evidence: The boot symbol table names this address, and strtod calls it
 *   with the library state. The calls to _s2b, _d2b, __mdiff, _ratio and _ulp
 *   and the tables __mprec_tens, __mprec_bigtens and __mprec_tinytens are
 *   those of the newlib conversion.
 * Scope: SCUS_976.15, BOOT 0x01EC9288, one placement
 */

/* USA boot 0x01EC9288, 3832 bytes. The algorithm is the strtod of David M.
 * Gay as used by newlib (libc/stdlib/strtod.c). His notice is at the end of the
 * file.
 */
typedef unsigned int u32;

struct _reent {
    int _errno;
};

typedef struct _Bigint {
    struct _Bigint *_next;
    int _k;
    int _maxwds;
    int _sign;
    int _wds;
    u32 _x[1];
} _Bigint;

typedef union {
    double d;
    u32 i[2];
} DoubleBits;

#define HIGH_WORD(x) ((x).i[1])
#define LOW_WORD(x) ((x).i[0])

#define PRECISION 53
#define EXPONENT_ONE 0x100000
#define EXPONENT_MASK 0x7FF00000
#define MANTISSA_MASK 0xFFFFF
#define LARGEST_HIGH 0x7FEFFFFF
#define LARGEST_LOW 0xFFFFFFFF
#define SMALLEST_EXPONENT (-1022)
#define DIGITS 15
#define LARGEST_TEN 22
#define RANGE_ERROR 34

extern const DoubleBits sn___infinity;
extern const double __mprec_tens[];
extern const double __mprec_bigtens[];
extern const double __mprec_tinytens[];

extern void *memcpy(void *, const void *, unsigned int);
extern _Bigint *_Balloc(struct _reent *, int);
extern void _Bfree(struct _reent *, _Bigint *);
extern _Bigint *_s2b(struct _reent *, const char *, int, int, u32);
extern _Bigint *_i2b(struct _reent *, int);
extern _Bigint *_d2b(struct _reent *, double, int *, int *);
extern _Bigint *_multiply(struct _reent *, _Bigint *, _Bigint *);
extern _Bigint *_pow5mult(struct _reent *, _Bigint *, int);
extern _Bigint *_lshift(struct _reent *, _Bigint *, int);
extern _Bigint *__mdiff(struct _reent *, _Bigint *, _Bigint *);
extern int __mcmp(_Bigint *, _Bigint *);
extern double _ratio(_Bigint *, _Bigint *);
extern double _ulp(double);

double _strtod_r(struct _reent *ptr, const char *text, char **end)
{
    int bb2, bb5, bbe, bd2, bd5, bbbits, bs2, c, dsign;
    int e1, esign, i, j, k, nd, nd0, nf, nz, nz0, sign;
    long e;
    const char *s, *s0, *s1;
    double aadj, aadj1, adj;
    long L;
    unsigned long z;
    u32 y;
    DoubleBits rv, rv0;
    _Bigint *bb, *bb1, *bd, *bd0, *bs, *delta;

    sign = nz0 = nz = 0;
    rv.d = 0.0;
    for (s = text;; s++) {
        switch (*s) {
        case '-':
            sign = 1;
        case '+':
            if (*++s != '\0')
                goto number;
        case '\0':
            s = text;
            goto ret;
        default:
            goto number;
        case '\t':
        case '\n':
        case '\v':
        case '\f':
        case '\r':
        case ' ':
            continue;
        }
    }

number:
    if (*s == '0') {
        nz0 = 1;
        while (*++s == '0')
            ;
        if (*s == '\0')
            goto ret;
    }
    s0 = s;
    y = z = 0;
    for (nd = nf = 0; (c = *s) >= '0' && c <= '9'; nd++, s++) {
        if (nd < 9)
            y = 10 * y + c - '0';
        else if (nd < 16)
            z = 10 * z + c - '0';
    }
    nd0 = nd;
    if (c == '.') {
        c = *++s;
        if (nd == 0) {
            for (; c == '0'; c = *++s)
                nz++;
            if (c > '0' && c <= '9') {
                s0 = s;
                nf += nz;
                nz = 0;
                goto have_digit;
            }
            goto digits_done;
        }
        for (; c >= '0' && c <= '9'; c = *++s) {
have_digit:
            nz++;
            if (c -= '0') {
                nf += nz;
                for (i = 1; i < nz; i++) {
                    if (nd++ < 9)
                        y *= 10;
                    else if (nd <= DIGITS + 1)
                        z *= 10;
                }
                if (nd++ < 9)
                    y = 10 * y + c;
                else if (nd <= DIGITS + 1)
                    z = 10 * z + c;
                nz = 0;
            }
        }
    }

digits_done:
    e = 0;
    if (c == 'e' || c == 'E') {
        if (nd == 0 && nz == 0 && nz0 == 0) {
            s = text;
            goto ret;
        }
        text = s;
        esign = 0;
        switch (c = *++s) {
        case '-':
            esign = 1;
        case '+':
            c = *++s;
        }
        if (c >= '0' && c <= '9') {
            while (c == '0')
                c = *++s;
            if (c > '0' && c <= '9') {
                e = c - '0';
                s1 = s;
                while ((c = *++s) >= '0' && c <= '9')
                    e = 10 * e + c - '0';
                if (s - s1 > 8)
                    e = 9999999;
                if (esign)
                    e = -e;
            } else {
                e = 0;
            }
        } else {
            s = text;
        }
    }
    if (nd == 0) {
        if (nz == 0 && nz0 == 0)
            s = text;
        goto ret;
    }
    e1 = e -= nf;   /* the value is the digit string times 10 to the power e */

    if (nd0 == 0)
        nd0 = nd;
    k = nd < DIGITS + 2 ? nd : DIGITS + 1;
    rv.d = y;
    if (k > 9)
        rv.d = __mprec_tens[k - 9] * rv.d + z;
    bd0 = 0;
    if (nd <= DIGITS) {
        if (e == 0)
            goto ret;
        if (e > 0) {
            if (e <= LARGEST_TEN) {
                rv.d *= __mprec_tens[e];
                goto ret;
            }
            i = DIGITS - nd;
            if (e <= LARGEST_TEN + i) {
                e -= i;
                rv.d *= __mprec_tens[i];
                rv.d *= __mprec_tens[e];
                goto ret;
            }
        } else if (e >= -LARGEST_TEN) {
            rv.d /= __mprec_tens[-e];
            goto ret;
        }
    }
    /* first approximation: scale by powers of ten */
    e1 += nd - k;

    if (e1 > 0) {
        if ((i = e1 & 15) != 0)
            rv.d *= __mprec_tens[i];
        if (e1 &= ~15) {
            if (e1 > 308) {
overflow:
                ptr->_errno = RANGE_ERROR;
                rv.d = sn___infinity.d;
                if (bd0 != 0)
                    goto release;
                goto ret;
            }
            if (e1 >>= 4) {
                for (j = 0; e1 > 1; j++, e1 >>= 1) {
                    if (e1 & 1)
                        rv.d *= __mprec_bigtens[j];
                }
                HIGH_WORD(rv) -= PRECISION * EXPONENT_ONE;
                rv.d *= __mprec_bigtens[j];
                if ((z = HIGH_WORD(rv) & EXPONENT_MASK) > 0x7CA00000)
                    goto overflow;
                if (z > 0x7C900000) {
                    HIGH_WORD(rv) = LARGEST_HIGH;
                    LOW_WORD(rv) = LARGEST_LOW;
                } else {
                    HIGH_WORD(rv) += PRECISION * EXPONENT_ONE;
                }
            }
        }
    } else if (e1 < 0) {
        e1 = -e1;
        if ((i = e1 & 15) != 0)
            rv.d /= __mprec_tens[i];
        if (e1 &= ~15) {
            e1 >>= 4;
            if (e1 >= 32)
                goto underflow;
            for (j = 0; e1 > 1; j++, e1 >>= 1) {
                if (e1 & 1)
                    rv.d *= __mprec_tinytens[j];
            }
            rv0.d = rv.d;
            rv.d *= __mprec_tinytens[j];
            if (!rv.d) {
                rv.d = 2.0 * rv0.d;
                rv.d *= __mprec_tinytens[j];
                if (!rv.d) {
underflow:
                    rv.d = 0.0;
                    ptr->_errno = RANGE_ERROR;
                    if (bd0 != 0)
                        goto release;
                    goto ret;
                }
                HIGH_WORD(rv) = 0;
                LOW_WORD(rv) = 1;
            }
        }
    }

    /* compare the approximation with the exact digits and correct it until it is the nearest double */
    bd0 = _s2b(ptr, s0, nd0, nd, y);
    for (;;) {
        bd = _Balloc(ptr, bd0->_k);
        memcpy(&bd->_sign, &bd0->_sign, bd0->_wds * sizeof(u32) + 2 * sizeof(int));
        bb = _d2b(ptr, rv.d, &bbe, &bbbits);
        bs = _i2b(ptr, 1);
        if (e >= 0) {
            bb2 = bb5 = 0;
            bd2 = bd5 = e;
        } else {
            bb2 = bb5 = -e;
            bd2 = bd5 = 0;
        }
        if (bbe >= 0)
            bb2 += bbe;
        else
            bd2 -= bbe;
        bs2 = bb2;
        i = bbe + bbbits - 1;
        if (i < SMALLEST_EXPONENT)
            j = bbe + (PRECISION - SMALLEST_EXPONENT);
        else
            j = PRECISION + 1 - bbbits;
        bb2 += j;
        bd2 += j;
        i = bb2 < bd2 ? bb2 : bd2;
        if (i > bs2)
            i = bs2;
        if (i > 0) {
            bb2 -= i;
            bd2 -= i;
            bs2 -= i;
        }
        if (bb5 > 0) {
            bs = _pow5mult(ptr, bs, bb5);
            bb1 = _multiply(ptr, bs, bb);
            _Bfree(ptr, bb);
            bb = bb1;
        }
        if (bb2 > 0)
            bb = _lshift(ptr, bb, bb2);
        if (bd5 > 0)
            bd = _pow5mult(ptr, bd, bd5);
        if (bd2 > 0)
            bd = _lshift(ptr, bd, bd2);
        if (bs2 > 0)
            bs = _lshift(ptr, bs, bs2);
        delta = __mdiff(ptr, bb, bd);
        dsign = delta->_sign;
        delta->_sign = 0;
        i = __mcmp(delta, bs);
        if (i < 0) {
            if (dsign || LOW_WORD(rv) || HIGH_WORD(rv) & MANTISSA_MASK)
                break;
            delta = _lshift(ptr, delta, 1);
            if (__mcmp(delta, bs) > 0)
                goto step_down;
            break;
        }
        if (i == 0) {
            if (dsign) {
                if ((HIGH_WORD(rv) & MANTISSA_MASK) == MANTISSA_MASK && LOW_WORD(rv) == 0xFFFFFFFF) {
                    HIGH_WORD(rv) = (HIGH_WORD(rv) & EXPONENT_MASK) + EXPONENT_ONE;
                    LOW_WORD(rv) = 0;
                    break;
                }
            } else if (!(HIGH_WORD(rv) & MANTISSA_MASK) && !LOW_WORD(rv)) {
step_down:
                L = (HIGH_WORD(rv) & EXPONENT_MASK) - EXPONENT_ONE;
                HIGH_WORD(rv) = L | MANTISSA_MASK;
                LOW_WORD(rv) = 0xFFFFFFFF;
                break;
            }
            if (!(LOW_WORD(rv) & 1))
                break;
            if (dsign) {
                rv.d += _ulp(rv.d);
            } else {
                rv.d -= _ulp(rv.d);
                if (!rv.d)
                    goto underflow;
            }
            break;
        }
        if ((aadj = _ratio(delta, bs)) <= 2.0) {
            if (dsign) {
                aadj = aadj1 = 1.0;
            } else if (LOW_WORD(rv) || HIGH_WORD(rv) & MANTISSA_MASK) {
                if (LOW_WORD(rv) == 1 && !HIGH_WORD(rv))
                    goto underflow;
                aadj = 1.0;
                aadj1 = -1.0;
            } else {
                if (aadj < 1.0)
                    aadj = 0.5;
                else
                    aadj *= 0.5;
                aadj1 = -aadj;
            }
        } else {
            aadj *= 0.5;
            aadj1 = dsign ? aadj : -aadj;
        }
        y = HIGH_WORD(rv) & EXPONENT_MASK;
        if (y == 0x7FE00000) {
            rv0.d = rv.d;
            HIGH_WORD(rv) -= PRECISION * EXPONENT_ONE;
            adj = aadj1 * _ulp(rv.d);
            rv.d += adj;
            if ((HIGH_WORD(rv) & EXPONENT_MASK) >= 0x7CA00000) {
                if (HIGH_WORD(rv0) == LARGEST_HIGH && LOW_WORD(rv0) == LARGEST_LOW)
                    goto overflow;
                HIGH_WORD(rv) = LARGEST_HIGH;
                LOW_WORD(rv) = LARGEST_LOW;
                goto next;
            } else {
                HIGH_WORD(rv) += PRECISION * EXPONENT_ONE;
            }
        } else {
            if (y <= (PRECISION - 1) * EXPONENT_ONE && aadj >= 1.0) {
                aadj1 = (double)(int)(aadj + 0.5);
                if (!dsign)
                    aadj1 = -aadj1;
            }
            adj = aadj1 * _ulp(rv.d);
            rv.d += adj;
        }
        z = HIGH_WORD(rv) & EXPONENT_MASK;
        if (y == z) {
            L = aadj;
            aadj -= L;
            if (dsign || LOW_WORD(rv) || HIGH_WORD(rv) & MANTISSA_MASK) {
                if (aadj < 0.4999999 || aadj > 0.5000001)
                    break;
            } else if (aadj < 0.4999999 / 2) {
                break;
            }
        }
next:
        _Bfree(ptr, bb);
        _Bfree(ptr, bd);
        _Bfree(ptr, bs);
        _Bfree(ptr, delta);
    }

release:
    _Bfree(ptr, bb);
    _Bfree(ptr, bd);
    _Bfree(ptr, bs);
    _Bfree(ptr, bd0);
    _Bfree(ptr, delta);
ret:
    if (end != 0)
        *end = (char *)s;
    return sign ? -rv.d : rv.d;
}

/* Upstream permission notice (also indexed in THIRD_PARTY_NOTICES.md): */
/****************************************************************
 *
 * The author of this software is David M. Gay.
 *
 * Copyright (c) 1991 by AT&T.
 *
 * Permission to use, copy, modify, and distribute this software for any
 * purpose without fee is hereby granted, provided that this entire notice
 * is included in all copies of any software which is or includes a copy
 * or modification of this software and in all copies of the supporting
 * documentation for such software.
 *
 * THIS SOFTWARE IS BEING PROVIDED "AS IS", WITHOUT ANY EXPRESS OR IMPLIED
 * WARRANTY.  IN PARTICULAR, NEITHER THE AUTHOR NOR AT&T MAKES ANY
 * REPRESENTATION OR WARRANTY OF ANY KIND CONCERNING THE MERCHANTABILITY
 * OF THIS SOFTWARE OR ITS FITNESS FOR ANY PARTICULAR PURPOSE.
 *
 ***************************************************************/
