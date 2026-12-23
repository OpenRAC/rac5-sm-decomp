/* RAC5 role
 * Symbol: _vfprintf_r
 * Name: _vfprintf_r
 * Kind: recovered
 * Subsystem: C library / Formatted output
 * Confidence: high
 * Behavior: Formats text after a format string and writes it to a stream,
 *   which is either a string buffer with limited space or a file descriptor.
 *   Handles the usual flags, width, precision and integer sizes, digit
 *   grouping, characters, strings, pointers, the count conversion and
 *   floating-point conversions, and returns the number of characters produced.
 *   It stops early when a string buffer is full.
 * Evidence: The boot symbol table names this address. vfprintf calls it for
 *   formats with a floating-point conversion, fftoa converts those numbers,
 *   add_separators groups digits, and func_01ECAC90 writes text to the
 *   descriptor through a 128-byte buffer. The array exponent is unused; the
 *   retail frame reserves 16 bytes for it, its name and exact size are
 *   inferred.
 * Scope: SCUS_976.15, BOOT 0x01ECAE68, one placement
 */

/* USA boot 0x01ECAE68, 4164 bytes. The control flow is that of vfprintf.c of
 * newlib (third_party/newlib-1.8.2/COPYING.NEWLIB). This library writes each
 * piece at once: into the string buffer of a sprintf stream, otherwise through
 * func_01ECAC90. No instruction touches 0(sp) to 0xF(sp), the place of the
 * unused array exponent.
 */
typedef struct Stream {
    unsigned char *cursor;
    int read_count;
    int write_count;
    short flags;
    short descriptor;
} Stream;

extern struct _reent *_impure_ptr;
extern int __mb_cur_max;
extern struct lconv *localeconv(void);
extern int _mbtowc_r(struct _reent *reent, int *wide, const char *text, unsigned int limit, int *state);
extern void *memcpy(void *, const void *, unsigned int);
extern void *memchr(const void *, int, unsigned int);
extern unsigned int strlen(const char *);
extern double sn_log10(double);
extern char *fftoa(double value, int precision, char conversion, int trim, char *sign);
extern char *add_separators(char *buffer, char *start, char *end, int *length);
extern int func_01ECAC90(int descriptor, const char *text, unsigned int length, int flush);

/* Conversion flags. */
#define ALTERNATE 0x001
#define HEX_PREFIX 0x002
#define LEFT 0x004
#define LONG_DOUBLE 0x008
#define LONG 0x010
#define LONG_LONG 0x020
#define SHORT 0x040
#define ZERO_FILL 0x080
#define GROUPED 0x200

#define TO_STRING 0x200
#define DIGITS 348
#define FILL 16

#define IS_DIGIT(c) ((unsigned int)((c) - '0') <= 9)
#define VALUE(c) ((c) - '0')
#define DIGIT(n) ((n) + '0')

#define ARGUMENT(type) ((ap += 8), *(type *)(ap - 8))

#define SIGNED_ARGUMENT()                              \
    (flags & LONG_LONG ? ARGUMENT(long) :              \
     flags & LONG ? ARGUMENT(long) :                   \
     flags & SHORT ? (long)ARGUMENT(short) :           \
     (long)ARGUMENT(int))

#define UNSIGNED_ARGUMENT()                            \
    (flags & LONG_LONG ? ARGUMENT(unsigned long) :     \
     flags & LONG ? ARGUMENT(unsigned long) :          \
     flags & SHORT ? (unsigned long)ARGUMENT(unsigned short) : \
     (unsigned long)ARGUMENT(unsigned int))

#define PRINT(text, length)                                                 \
    {                                                                       \
        if (fp->flags & TO_STRING) {                                        \
            if (fp->write_count > (length)) {                               \
                memcpy(fp->cursor, (text), (length));                       \
                fp->cursor += (length);                                     \
                fp->write_count -= (length);                                \
            } else {                                                        \
                memcpy(fp->cursor, (text), fp->write_count);                \
                fp->cursor += fp->write_count;                              \
                fp->write_count = 0;                                        \
            }                                                               \
        } else {                                                            \
            if (fp->flags == 0 && fp->descriptor == 0)                      \
                fp->descriptor = 1;                                         \
            func_01ECAC90(fp->descriptor, (text), (length), 0);             \
        }                                                                   \
    }

#define PAD(count, fill)                                                    \
    {                                                                       \
        if ((n = (count)) > 0) {                                            \
            while (n > FILL) {                                              \
                PRINT(fill, FILL);                                          \
                n -= FILL;                                                  \
            }                                                               \
            PRINT(fill, n);                                                 \
        }                                                                   \
    }

static const char blanks[FILL] = { ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ' };
static const char zeroes[FILL] = { '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0' };

int _vfprintf_r(struct _reent *reent, Stream *fp, const char *format, char *ap)
{
    const char *fmt;
    int ch;
    int n;
    int m;
    char *cp;
    int flags;
    int ret;
    int width;
    int prec;
    char sign;
    int wide;
    double number;
    int trim;
    unsigned long value;
    enum { OCT, DEC, HEX } base;
    int dprec;
    int realsz;
    int size;
    const char *xdigs;
    int state;
    char exponent[16]; /* unused; the retail frame reserves these 16 bytes */
    char buf[DIGITS];
    char ox[2];

    /* The program calls localeconv here (jal at 0x01ECAE9C) and reads nothing of the result: fftoa writes the
     * decimal point itself. */
    localeconv();
    fmt = format;
    ret = 0;
    state = 0;
    for (;;) {
        cp = (char *)fmt;
        while ((n = _mbtowc_r(_impure_ptr, &wide, fmt, __mb_cur_max, &state)) > 0) {
            fmt += n;
            if (wide == '%') {
                fmt--;
                break;
            }
        }
        if ((m = fmt - cp) != 0) {
            PRINT(cp, m);
            ret += m;
        }
        if (n <= 0)
            goto done;
        if (fp->write_count <= 0 && (fp->flags & TO_STRING))
            return ret;
        fmt++;
        flags = 0;
        dprec = 0;
        width = 0;
        prec = -1;
        sign = '\0';

    next_flag:
        ch = *fmt++;
    again:
        switch (ch) {
        case ' ':
            if (!sign)
                sign = ' ';
            goto next_flag;
        case '#':
            flags |= ALTERNATE;
            goto next_flag;
        case '\'':
            flags |= GROUPED;
            goto next_flag;
        case '*':
            if ((width = ARGUMENT(int)) >= 0)
                goto next_flag;
            width = -width;
            /* fall through */
        case '-':
            flags |= LEFT;
            goto next_flag;
        case '+':
            sign = '+';
            goto next_flag;
        case '.':
            if ((ch = *fmt++) == '*') {
                n = ARGUMENT(int);
                prec = n < 0 ? -1 : n;
                goto next_flag;
            }
            n = 0;
            while (IS_DIGIT(ch)) {
                n = 10 * n + VALUE(ch);
                ch = *fmt++;
            }
            prec = n < 0 ? -1 : n;
            goto again;
        case '0':
            flags |= ZERO_FILL;
            goto next_flag;
        case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9':
            n = 0;
            do {
                n = 10 * n + VALUE(ch);
                ch = *fmt++;
            } while (IS_DIGIT(ch));
            width = n;
            goto again;
        case 'L':
            flags |= LONG_DOUBLE;
            goto next_flag;
        case 'h':
            flags |= SHORT;
            goto next_flag;
        case 'l':
            if (*fmt == 'l') {
                fmt++;
                flags |= LONG_LONG;
            } else {
                flags |= LONG;
            }
            goto next_flag;
        case 'q':
            flags |= LONG_LONG;
            goto next_flag;
        case 'c':
            *(cp = buf) = ARGUMENT(int);
            size = 1;
            sign = '\0';
            break;
        case 'D':
            flags |= LONG;
            /* fall through */
        case 'd':
        case 'i':
            value = SIGNED_ARGUMENT();
            if ((long)value < 0) {
                value = -value;
                sign = '-';
            }
            base = DEC;
            goto number;
        case 'E':
        case 'G':
        case 'e':
        case 'f':
        case 'g':
            if (prec == -1)
                prec = 6;
            number = ARGUMENT(double);
            trim = 0;
            if (ch == 'g' || ch == 'G') {
                double magnitude;

                if (number != 0.0)
                    magnitude = sn_log10(number < 0.0 ? -number : number);
                else
                    magnitude = 1.0;
                if (magnitude < -4.0 || magnitude >= prec)
                    ch = ch == 'g' ? 'e' : 'E';
                else
                    ch = 'f';
                trim = 1;
            }
            if (flags & ALTERNATE) {
                trim = 0;
                if (prec == 0)
                    prec = 1;
            }
            cp = fftoa(number, prec, ch, trim, &sign);
            size = strlen(cp);
            if (flags & GROUPED)
                cp = add_separators(cp, cp, cp + size, &size);
            break;
        case 'n':
            if (flags & LONG_LONG)
                *ARGUMENT(long *) = ret;
            else if (flags & LONG)
                *ARGUMENT(long *) = ret;
            else if (flags & SHORT)
                *ARGUMENT(short *) = ret;
            else
                *ARGUMENT(int *) = ret;
            continue;
        case 'O':
            flags |= LONG;
            /* fall through */
        case 'o':
            value = UNSIGNED_ARGUMENT();
            base = OCT;
            goto unsigned_number;
        case 'p':
            value = (long)ARGUMENT(int);
            base = HEX;
            xdigs = "0123456789abcdef";
            flags |= HEX_PREFIX;
            ch = 'x';
            goto unsigned_number;
        case 's':
            if ((cp = ARGUMENT(char *)) == 0)
                cp = "(null)";
            if (prec >= 0) {
                char *end = memchr(cp, 0, prec);

                if (end != 0) {
                    size = end - cp;
                    if (size > prec)
                        size = prec;
                } else {
                    size = prec;
                }
            } else {
                size = strlen(cp);
            }
            sign = '\0';
            break;
        case 'U':
            flags |= LONG;
            /* fall through */
        case 'u':
            value = UNSIGNED_ARGUMENT();
            base = DEC;
            goto unsigned_number;
        case 'X':
            xdigs = "0123456789ABCDEF";
            goto hexadecimal;
        case 'x':
            xdigs = "0123456789abcdef";
        hexadecimal:
            value = UNSIGNED_ARGUMENT();
            base = HEX;
            if (flags & ALTERNATE && value != 0)
                flags |= HEX_PREFIX;
        unsigned_number:
            sign = '\0';
        number:
            if ((dprec = prec) >= 0)
                flags &= ~ZERO_FILL;
            cp = buf + DIGITS;
            if (value != 0 || prec != 0) {
                switch (base) {
                case OCT:
                    do {
                        *--cp = DIGIT(value & 7);
                        value >>= 3;
                    } while (value);
                    if (flags & ALTERNATE && *cp != '0')
                        *--cp = '0';
                    break;
                case DEC:
                    while (value >= 10) {
                        *--cp = DIGIT(value % 10);
                        value /= 10;
                    }
                    *--cp = DIGIT(value);
                    break;
                case HEX:
                    do {
                        *--cp = xdigs[value & 15];
                        value >>= 4;
                    } while (value);
                    break;
                default:
                    cp = "bug in vfprintf: bad base";
                    size = strlen(cp);
                    goto size_known;
                }
            }
            if (base == DEC && flags & GROUPED)
                cp = add_separators(buf, cp, buf + DIGITS, &size);
            else
                size = buf + DIGITS - cp;
        size_known:
            break;
        default:
            if (ch == '\0')
                goto done;
            *(cp = buf) = ch;
            size = 1;
            sign = '\0';
            break;
        }

        realsz = dprec > size ? dprec : size;
        if (sign)
            realsz++;
        else if (flags & HEX_PREFIX)
            realsz += 2;

        if ((flags & (LEFT | ZERO_FILL)) == 0)
            PAD(width - realsz, blanks);
        if (sign) {
            PRINT(&sign, 1);
        } else if (flags & HEX_PREFIX) {
            ox[0] = '0';
            ox[1] = ch;
            PRINT(ox, 2);
        }
        if ((flags & (LEFT | ZERO_FILL)) == ZERO_FILL)
            PAD(width - realsz, zeroes);
        PAD(dprec - size, zeroes);
        PRINT(cp, size);
        if (flags & LEFT)
            PAD(width - realsz, blanks);
        ret += width > realsz ? width : realsz;
    }
done:
    if (!(fp->flags & TO_STRING))
        func_01ECAC90(fp->descriptor, 0, 0, 1);
    return ret;
}

/* Upstream permission notice (also indexed in THIRD_PARTY_NOTICES.md): */
/*
 * Copyright (c) 1990 The Regents of the University of California.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms are permitted
 * provided that the above copyright notice and this paragraph are
 * duplicated in all such forms and that any documentation,
 * advertising materials, and other materials related to such
 * distribution and use acknowledge that the software was developed
 * by the University of California, Berkeley.  The name of the
 * University may not be used to endorse or promote products derived
 * from this software without specific prior written permission.
 * THIS SOFTWARE IS PROVIDED ``AS IS'' AND WITHOUT ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, WITHOUT LIMITATION, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
 */
