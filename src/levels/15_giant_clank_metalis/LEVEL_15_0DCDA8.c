/* RAC5 role
 * Symbol: func_0DCDA8
 * Name: ParseConfigFloat
 * Kind: descriptive
 * Subsystem: Config / Parser
 * Confidence: high
 * Behavior: Reads a decimal number from a text, stores it and limits it to
 *   the given range. Returns 1, or 0 when the text does not hold a number. The
 *   context argument is not read.
 * Evidence: The format D_0016BEA0 is "%f". FRONTEND:0x01D5A0, which fills
 *   one configuration entry, calls it for entries of type 2 and for each
 *   element of type 8 and gives every converter its context as an argument.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0DCDA8, LEVEL_21.REL + 0x0DCDA8; 21
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0DCDA8 */
extern char D_0016BEA0[];
extern int sscanf(const char *, const char *, ...);

int func_0DCDA8(char *str, float *out, int context, float lo, float hi)
{
    if (sscanf(str, D_0016BEA0, out) != 1)
        return 0;
    if (*out < lo)
        *out = lo;
    if (hi < *out)
        *out = hi;
    return 1;
}
