/* RAC5 role
 * Symbol: func_11ED90
 * Name: ParseConfigFloat
 * Kind: descriptive
 * Subsystem: Config / Parser
 * Confidence: high
 * Behavior: Reads a decimal number from a text, stores it and limits it to
 *   the given range. Returns 1, or 0 when the text does not hold a number. The
 *   context argument is not read.
 * Evidence: The format D_0022C6A0 is "%f". FRONTEND:0x01D5A0, which fills
 *   one configuration entry, calls it for entries of type 2 and for each
 *   element of type 8 and gives every converter its context as an argument.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x11ED90; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x11ED90 */
extern char D_0022C6A0[];

extern int sscanf(const char *, const char *, ...);

int func_11ED90(void *a0, float *a1, int context, float lo, float hi)
{
    float l = lo;
    float h = hi;

    if (sscanf(a0, D_0022C6A0, a1) != 1) {
        return 0;
    }
    if (l > a1[0]) {
        a1[0] = l;
    }
    if (a1[0] > h) {
        a1[0] = h;
    }
    return 1;
}
