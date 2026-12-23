/* RAC5 role
 * Symbol: func_114A68
 * Name: ParseConfigFloat
 * Kind: descriptive
 * Subsystem: Config / Parser
 * Confidence: high
 * Behavior: Reads a decimal number from a text, stores it and limits it to
 *   the given range. Returns 1, or 0 when the text does not hold a number. The
 *   context argument is not read.
 * Evidence: The format D_00206620 is "%f". FRONTEND:0x01D5A0, which fills
 *   one configuration entry, calls it for entries of type 2 and for each
 *   element of type 8 and gives every converter its context as an argument.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x114A68; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x114A68 */
extern char D_00206620;

extern int sscanf(const char *, const char *, ...);

int func_114A68(const char *a0, float *a1, int context, float lo, float hi)
{
    if (sscanf(a0, &D_00206620, a1) != 1) {
        return 0;
    }
    if (*a1 < lo) {
        *a1 = lo;
    }
    if (*a1 > hi) {
        *a1 = hi;
    }
    return 1;
}
