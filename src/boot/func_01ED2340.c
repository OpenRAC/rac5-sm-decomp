/* RAC5 role
 * Symbol: func_01ED2340
 * Name: RoundDoubleToInt
 * Kind: descriptive
 * Subsystem: Kernel / Debug output
 * Confidence: medium
 * Behavior: Converts the bit pattern of a double to an integer and ignores
 *   its sign. The value is shifted to a quarter unit and rounded up only when
 *   both extra bits are set. It returns 0 for values far below one and 9999
 *   for exponents that are too large.
 * Evidence: The body takes the exponent and the 52-bit fraction apart and
 *   adds the hidden bit. func_01ED23D0 calls it with a value scaled by 1000000
 *   to print the digits behind the point. The reason for the value 9999 is not
 *   established.
 * Scope: SCUS_976.15, BOOT 0x01ED2340, one placement
 */

/* USA boot 0x01ED2340, 144 bytes. */
int func_01ED2340(unsigned long bits)
{
    long exponent;

    exponent = (bits << 1) >> 53;
    exponent -= 0x433;
    if (exponent < -53)
        return 0;
    if (exponent >= 13)
        return 9999;
    bits = (bits << 12) >> 12;
    bits |= 0x10000000000000;
    if (exponent < 0) {
        exponent = -exponent;
        bits >>= exponent - 2;
        if ((bits & 3) == 3)
            bits = (bits >> 2) + 1;
        else
            bits >>= 2;
    } else {
        bits <<= exponent;
    }
    return bits;
}
