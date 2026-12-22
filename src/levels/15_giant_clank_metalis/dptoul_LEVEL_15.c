/* RAC5 role
 * Symbol: dptoul
 * Name: dptoul
 * Kind: recovered
 * Subsystem: Compiler support / Software floating point
 * Confidence: high
 * Behavior: Converts a double to an unsigned 32-bit integer. Returns 0 for
 *   zero, negative values, values below one and not-a-number, and the largest
 *   value for infinity and for values that do not fit.
 * Evidence: The boot program contains the same routine under the symbol
 *   dptoul. func_13F2A0 splits the double into class, sign, exponent and
 *   fraction, and the fraction is shifted by the exponent.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x13FC78, LEVEL_21.REL + 0x13FC78; 21
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x13FC78 */
typedef struct {
    unsigned int mode;
    int flag;
    int shift;
    int pad;
    unsigned long long value;
} Params;

extern void func_13F2A0(void *input, Params *output);

unsigned int dptoul(double argument)
{
    double input;
    Params params;

    input = argument;
    func_13F2A0(&input, &params);
    if ((params.mode ^ 2) == 0)
        return 0;
    if (params.mode < 2)
        return 0;
    if (params.flag != 0)
        return 0;
    if ((params.mode ^ 4) == 0)
        return -1;
    if (params.shift < 0)
        return 0;
    if (params.shift >= 0x20)
        return -1;
    if (params.shift < 0x3D)
        return (int)(params.value >> (0x3c - params.shift));
    return (int)(params.value << (params.shift - 0x3c));
}
