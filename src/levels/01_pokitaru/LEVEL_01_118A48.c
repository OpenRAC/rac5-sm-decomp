/* RAC5 role
 * Symbol: func_118A48
 * Name: ParseConfigFloat
 * Kind: descriptive
 * Subsystem: Config / Parser
 * Confidence: high
 * Behavior: Reads a decimal number from a text, stores it and limits it to
 *   the given range. Returns 1, or 0 when the text does not hold a number. The
 *   context argument is not read.
 * Evidence: The format D_00217720 is "%f". FRONTEND:0x01D5A0, which fills
 *   one configuration entry, calls it for entries of type 2 and for each
 *   element of type 8 and gives every converter its context as an argument.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x118A48; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x118A48 */
extern char D_00217720[];
extern int sscanf(const char *, const char *, ...);

int func_118A48(void *a0, float *a1, int context, float f12, float f13)
{
    if (sscanf(a0, D_00217720, a1) != 1) {
        return 0;
    }
    if (*a1 < f12) {
        *a1 = f12;
    }
    if (f13 < *a1) {
        *a1 = f13;
    }
    return 1;
}
