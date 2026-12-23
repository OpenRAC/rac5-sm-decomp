/* RAC5 role
 * Symbol: func_01ED23D0
 * Name: PrintExponentForm
 * Kind: descriptive
 * Subsystem: Kernel library / Debug output
 * Confidence: high
 * Behavior: Writes a floating-point number as a fraction with a decimal
 *   exponent through an output function and returns the number of characters.
 *   Writes a minus sign for negative values, scales the value into the range
 *   from 0.1 to 1 while counting the exponent, then prints the digits and the
 *   exponent. Returns 0 when no space remains.
 * Evidence: The body at 0x01ED25A8 calls this body for floating-point
 *   conversions and func_01ED3310 prints the parts with the formats 0.%d, e+%d
 *   and e%d. The value converted to an integer is passed to func_01ED2340,
 *   which reads it as the bits of a double, so the printed digits are not
 *   those of the value.
 * Scope: SCUS_976.15, BOOT 0x01ED23D0, one placement
 */

/* USA boot 0x01ED23D0, 472 bytes. */
typedef int (*FormatOutput)(void *context, unsigned int *remaining, int ch);

extern int func_01ED2340(unsigned long bits);
extern int func_01ED3310(FormatOutput output, void *context, unsigned int *remaining,
                         const char *format, ...);

int func_01ED23D0(FormatOutput output, void *context, unsigned int *remaining, double value)
{
    int count = 0;
    int exponent = 0;
    int digits;

    if (*remaining == 0)
        return 0;
    if (value < 0.0) {
        value = 0.0 - value;
        count = 1;
        output(context, remaining, '-');
        --*remaining;
    }
    if (value < 0.1) {
        while (value < 0.1) {
            value *= 10.0;
            exponent--;
        }
    } else if (value >= 1.0) {
        while (value >= 1.0) {
            value /= 10.0;
            exponent++;
        }
    }
    digits = func_01ED2340((unsigned long)(value * 1000000.0));
    count += func_01ED3310(output, context, remaining, "0.%d", digits);
    if (exponent >= 0)
        count += func_01ED3310(output, context, remaining, "e+%d", exponent);
    else
        count += func_01ED3310(output, context, remaining, "e%d", exponent);
    return count;
}
