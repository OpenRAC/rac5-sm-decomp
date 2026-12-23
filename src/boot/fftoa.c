/* RAC5 role
 * Symbol: fftoa
 * Name: fftoa
 * Kind: recovered
 * Subsystem: C library / Number formatting
 * Confidence: high
 * Behavior: Converts a double to decimal text in a static buffer and returns
 *   that buffer. The arguments give the number of decimals, the conversion
 *   letter, whether trailing zeros are removed, and an optional place for a
 *   minus sign. With the letter f the text is in fixed notation, with any
 *   other letter it has one digit, a point, the decimals, the letter and a
 *   signed exponent of at least two digits. Infinite and invalid values give
 *   the texts Inf, -Inf and NaN.
 * Evidence: The boot symbol table names this address. It calls sn_floor and
 *   sn_fmod for the digits, strround for the last digit and itoa for the
 *   exponent. That the unnamed buffer at 01FE2FA0 belongs to this function
 *   alone is read from the code only.
 * Scope: SCUS_976.15, BOOT 0x01ECA6D0, one placement
 */

/* USA boot 0x01ECA6D0, 1468 bytes. */
typedef union {
    double value;
    struct {
        int low;
        int high;
    } words;
} DoubleWords;

extern char D_01FE2FA0[] __attribute__((aligned(8)));

extern char *strcpy(char *destination, const char *source);
extern double sn_floor(double value);
extern double sn_fmod(double dividend, double divisor);
extern int strround(char *digits, int length);
extern char *itoa(int value, char *buffer, int radix);

/* Splits off the last digit of a whole number; the text takes at most 163 of them. */
#define TAKE_DIGIT(number)                  \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 3 of 367 words differ */ \
        if (count >= 163)                   \
            goto reverse;                   \
        digit = sn_fmod(number, 10.0);      \
    } while (0)

/* Writes the last digit of a whole number as the next character. */
#define PUT_DIGIT(number)                   \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 3 of 367 words differ */ \
        char letter;                        \
                                            \
        TAKE_DIGIT(number);                 \
        letter = digit + '0';               \
        digits[count] = letter;             \
    } while (0)

char *fftoa(double value, int precision, char conversion, int trim, char *sign)
{
    DoubleWords split;
    int sign_bit;
    int low;
    int mantissa;
    int exponent;
    int count;
    int point;
    int decimals;
    int last;
    int digit;
    int i;
    double epsilon;
    char *digits;

    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 12 bytes shorter */
        split.value = value;
        low = split.words.low;
    } while (0);
    sign_bit = ((unsigned int)split.words.high >> 20) & 0x800;
    exponent = ((unsigned int)split.words.high >> 20) & 0x7FF;
    mantissa = split.words.high & 0xFFFFF;
    if (exponent == 0x7FF) {
        if (mantissa == 0 && low == 0) {
            if (sign_bit)
                strcpy(D_01FE2FA0, "-Inf");
            else
                strcpy(D_01FE2FA0, "Inf");
        } else {
            strcpy(D_01FE2FA0, "NaN");
        }
        return D_01FE2FA0;
    }

    decimals = precision;
    count = 0;
    if (value < 0.0) {
        if (sign) {
            *sign = '-';
            digits = D_01FE2FA0;
        } else {
            D_01FE2FA0[0] = '-';
            digits = D_01FE2FA0 + 1;
        }
        value = 0.0 - value;
    } else {
        digits = D_01FE2FA0;
    }

    if (value >= 1.0) {
        double integer = sn_floor(value);

        value = value - integer;
        do {
            PUT_DIGIT(integer);
            integer -= digit;
            count++;
            integer *= 0.1;
        } while (integer >= 1.0);
    reverse:
        for (digit = 0, i = count - 1; digit < i; digit++, i--) {
            char saved = digits[digit];
            digits[digit] = digits[i];
            digits[i] = saved;
        }
    }

    point = count;
    if (point == 0) {
        if (conversion != 'f') {
            if (value != 0.0) {
                while ((value *= 10.0) < 1.0 && point >= -1020)
                    point--;
                point--;
            }
            if (value >= 1.0) {
                value *= 0.1;
                decimals++;
            }
        } else {
            digits[0] = '0';
            count = 1;
        }
    }

    if (point < 0)
        last = decimals;
    else if (conversion == 'f')
        last = decimals + (point > 0 ? point : 1);
    else
        last = decimals + 1;

    epsilon = 5.5511151231257827e-17;
    for (;;) {
        value *= 10.0;
        digit = value;
        value -= digit;
        epsilon *= 10.0;
        if (count < last && value >= epsilon && value <= 1.0 - epsilon)
            digits[count++] = digit + '0';
        else
            break;
    }
    if (value >= 0.5)
        digit++;
    digits[count++] = digit + '0';
    while (count <= last)
        digits[count++] = '0';

    if (!strround(digits, last + 1)) {
        digits[0] = '1';
        last++;
        point++;
    }

    if (precision != 0) {
        int dot = 1;

        if (conversion == 'f' && point >= 1)
            dot = point;
        for (count = last; count > dot; count--)
            digits[count] = digits[count - 1];
        digits[dot] = '.';
    } else {
        last--;
    }

    if (trim) {
        while (last != 0 && digits[last] == '0')
            last--;
        if (digits[last] == '.')
            last--;
    }

    if (conversion != 'f') {
        digits[++last] = conversion;
        if (point >= 0) {
            if (point != 0)
                point--;
            digits[++last] = '+';
            if (point < 10)
                digits[++last] = '0';
        } else {
            digits[++last] = '-';
            if (point > -10)
                digits[++last] = '0';
            point = -point;
        }
        last++;
        itoa(point, digits + last, 10);
    } else {
        digits[last + 1] = 0;
    }
    return D_01FE2FA0;
}
