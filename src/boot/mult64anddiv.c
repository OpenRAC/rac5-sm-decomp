/* RAC5 role
 * Symbol: mult64anddiv
 * Name: mult64anddiv
 * Kind: recovered
 * Subsystem: Bink / Math
 * Confidence: high
 * Behavior: Multiplies two 32-bit numbers and divides the 64-bit product by
 *   a third. A power of two shifts the product, a product below 2 to the power
 *   of 32 is divided directly, and otherwise the quotient is built from two
 *   16-bit digits.
 * Evidence: The boot symbol table names this address. BinkWait, BinkOpen and
 *   BinkCopyToBufferRect call it for times, rates and picture sizes.
 * Scope: SCUS_976.15, BOOT 0x01EB0B10, one placement
 */

/* USA boot 0x01EB0B10, 300 bytes. The product has 64 bits. A divisor that is
 * a power of two shifts it, a product of 32 bits is divided at once, and any
 * other division works on two 16-bit digits.
 */
#include "ee_boot_helpers.h" /* sha256: 16646d3d8780706364254a98391a77efafa2fed44cd82058c9adeacf2358239f */

/* Settles one 16-bit digit of the quotient, which can be up to two too large, and its remainder. */
#define CorrectDigit(quotient, rest, part, divisor) \
{ \
    if (rest < part) { \
        quotient--; \
        rest += divisor; \
        if (rest >= divisor && rest < part) { \
            quotient--; \
            rest += divisor; \
        } \
    } \
    rest -= part; \
}

unsigned int mult64anddiv(unsigned int a, unsigned int b, unsigned int divisor)
{
    unsigned long product = (unsigned long)a * b;
    unsigned int high;
    unsigned int low;
    unsigned int rest;
    unsigned int rest_low;
    unsigned int divisor_high;
    unsigned int divisor_low;
    unsigned int quotient;
    unsigned int digit;
    unsigned int part;
    int shift;                          /* zero bits above the highest set bit of the divisor */

    if ((divisor & (divisor - 1)) == 0) {
        shift = divisor >> 1;
        shift = plzcw_asm(shift);
        return product >> (31 - shift);
    }
    if (product >> 32 == 0)
        return (unsigned int)product / divisor;

    shift = divisor >> 1;
    shift = plzcw_asm(shift);
    product <<= shift;
    divisor <<= shift;
    high = product >> 32;
    low = product;
    divisor_high = divisor >> 16;
    divisor_low = divisor & 0xFFFF;

    quotient = high / divisor_high;
    rest = high % divisor_high;
    part = quotient * divisor_low;
    rest = rest << 16 | low >> 16;
    CorrectDigit(quotient, rest, part, divisor);

    quotient <<= 16;
    digit = rest / divisor_high;
    rest_low = (rest % divisor_high) << 16 | (low & 0xFFFF);
    part = digit * divisor_low;
    CorrectDigit(digit, rest_low, part, divisor);
    return quotient | digit;
}
