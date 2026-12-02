/* USA boot, measured December 2026 with prodg2953 and ps2eeas.
 * Linked text is 1400 of 1468 bytes. 348 words differ, first byte +0x8.
 * Identify the data record that contains the interior address before retrying
 * native double expression lowering and its runtime calls.
 */

/* The conversion uses the boot's software-double comparison and arithmetic. */
typedef union {
    double value;
    struct {
        unsigned int low;
        unsigned int high;
    } words;
} DoubleBits;

typedef struct {
    unsigned int word;
    char terminator;
} NegativeInfinity;

extern unsigned int D_01FE2FA0[];
extern const NegativeInfinity D_01F26CC0;
extern const unsigned int D_01F26CC8;
extern const unsigned int D_01F26CD0;

extern int dpcmp(double left, double right);
extern double dpsub(double left, double right);
extern double dpmul(double left, double right);
extern double litodp(int value);
extern int dptoli(double value);
extern double sn_floor(double value);
extern double sn_fmod(double dividend, double divisor);
extern int strround(char *digits, int length);
extern char *itoa(int value, char *buffer, int radix);

char *fftoa(double value, int precision, signed char conversion,
            int trim_fraction, char *sign)
{
    DoubleBits representation;
    char *buffer = (char *)D_01FE2FA0;
    char *digits = buffer;
    int length = 0;
    int integer_digits = 0;
    int decimals = precision;
    int last;
    int digit;
    double epsilon = 5.5511151231257827e-17;

    representation.value = value;
    if (((representation.words.high >> 20) & 0x7ff) == 0x7ff) {
        if ((representation.words.high & 0xfffff) || representation.words.low) {
            D_01FE2FA0[0] = D_01F26CD0;
        } else if (representation.words.high & 0x80000000U) {
            D_01FE2FA0[0] = D_01F26CC0.word;
            buffer[4] = D_01F26CC0.terminator;
        } else {
            D_01FE2FA0[0] = D_01F26CC8;
        }
        return buffer;
    }

    if (dpcmp(value, 0.0) < 0) {
        if (sign) {
            *sign = '-';
        } else {
            *digits++ = '-';
        }
        value = dpsub(0.0, value);
    }

    if (dpcmp(value, 1.0) >= 0) {
        double integer = sn_floor(value);
        int first, last_integer;

        value = dpsub(value, integer);
        while (length < 163) {
            digit = dptoli(sn_fmod(integer, 10.0));
            digits[length++] = digit + '0';
            integer = dpmul(dpsub(integer, litodp(digit)), 0.1);
            if (dpcmp(integer, 1.0) < 0)
                break;
        }
        first = 0;
        last_integer = length - 1;
        while (first < last_integer) {
            char saved = digits[first];
            digits[first++] = digits[last_integer];
            digits[last_integer--] = saved;
        }
        integer_digits = length;
    }

    if (length == 0) {
        if (conversion == 'f') {
            digits[length++] = '0';
        } else {
            if (dpcmp(value, 0.0) != 0) {
                do {
                    value = dpmul(value, 10.0);
                    if (dpcmp(value, 1.0) >= 0 || integer_digits < -1020)
                        break;
                    --integer_digits;
                } while (1);
                --integer_digits;
            }
            if (dpcmp(value, 1.0) >= 0) {
                value = dpmul(value, 0.1);
                ++decimals;
            }
        }
    }

    last = decimals;
    if (integer_digits >= 0) {
        last += conversion == 'f' && integer_digits > 0 ? integer_digits : 1;
    }
    for (;;) {
        value = dpmul(value, 10.0);
        digit = dptoli(value);
        value = dpsub(value, litodp(digit));
        epsilon = dpmul(epsilon, 10.0);
        if (length >= last || dpcmp(value, epsilon) < 0
                || dpcmp(value, dpsub(1.0, epsilon)) > 0)
            break;
        digits[length++] = digit + '0';
    }
    if (dpcmp(value, 0.5) >= 0)
        ++digit;
    digits[length++] = digit + '0';
    while (length <= last)
        digits[length++] = '0';

    if (strround(digits, last + 1) == 0) {
        digits[0] = '1';
        ++integer_digits;
        ++last;
    }

    if (precision == 0) {
        --last;
    } else {
        int decimal_point = conversion == 'f' && integer_digits > 0
            ? integer_digits : 1;
        int i;

        for (i = last; i > decimal_point; --i)
            digits[i] = digits[i - 1];
        digits[decimal_point] = '.';
    }
    if (trim_fraction) {
        while (last != 0 && digits[last] == '0')
            --last;
        if (digits[last] == '.')
            --last;
    }

    if (conversion == 'f') {
        digits[last + 1] = 0;
    } else {
        digits[++last] = conversion;
        if (integer_digits < 0) {
            digits[++last] = '-';
            integer_digits = -integer_digits;
        } else {
            if (integer_digits != 0)
                --integer_digits;
            digits[++last] = '+';
        }
        if (integer_digits < 10)
            digits[++last] = '0';
        itoa(integer_digits, digits + last + 1, 10);
    }
    return buffer;
}
