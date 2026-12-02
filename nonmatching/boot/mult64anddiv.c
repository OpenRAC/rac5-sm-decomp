/* USA boot mult64anddiv (300 body bytes).
 * Isolated gnu-ee-trial link gives 544 bytes and 130 differing words.
 * The first differing word starts at byte 8.
 * Measure a C route that emits the R5900 leading-sign count and HI/LO product.
 */
/* The normalizing count is the number of leading zeros in divisor >> 1,
 * excluding its sign bit. The original power-of-two path also handles zero.
 */
static __inline__ unsigned int normalization_shift(unsigned int divisor)
{
    unsigned int shift = 0;

    if ((divisor & 0xffff0000u) == 0) {
        divisor <<= 16;
        shift += 16;
    }
    if ((divisor & 0xff000000u) == 0) {
        divisor <<= 8;
        shift += 8;
    }
    if ((divisor & 0xf0000000u) == 0) {
        divisor <<= 4;
        shift += 4;
    }
    if ((divisor & 0xc0000000u) == 0) {
        divisor <<= 2;
        shift += 2;
    }
    if ((divisor & 0x80000000u) == 0)
        ++shift;
    return shift;
}

unsigned int mult64anddiv(unsigned int a, unsigned int b, unsigned int divisor)
{
    unsigned long long product = (unsigned long long)a * b;
    unsigned int high;
    unsigned int low;
    unsigned int q_high;
    unsigned int q_low;
    unsigned int residual;
    unsigned int trial;
    unsigned int divisor_high;
    unsigned int divisor_low;
    unsigned int shift;

    if ((divisor & (divisor - 1)) == 0)
        return product >> (31 - normalization_shift(divisor));

    high = product >> 32;
    if (high == 0)
        return (unsigned int)product / divisor;

    shift = normalization_shift(divisor);
    product <<= shift;
    divisor <<= shift;
    divisor_high = divisor >> 16;
    divisor_low = divisor & 0xffff;
    high = product >> 32;
    low = product;

    q_high = high / divisor_high;
    residual = ((high % divisor_high) << 16) | (low >> 16);
    trial = q_high * divisor_low;
    if (residual < trial) {
        residual += divisor;
        --q_high;
        if (residual >= divisor && residual < trial) {
            --q_high;
            residual += divisor;
        }
    }
    residual -= trial;

    q_low = residual / divisor_high;
    residual = ((residual % divisor_high) << 16) | (low & 0xffff);
    trial = q_low * divisor_low;
    if (residual < trial) {
        residual += divisor;
        --q_low;
        if (residual >= divisor && residual < trial)
            --q_low;
    }
    return (q_high << 16) | q_low;
}
