/* RAC5 role
 * Symbol: func_0F7970
 * Name: ParseConfigFloat
 * Kind: descriptive
 * Subsystem: Config / Parser
 * Confidence: high
 * Behavior: Reads a decimal number from a text, stores it and limits it to
 *   the given range. Returns 1, or 0 when the text does not hold a number. The
 *   context argument is not read.
 * Evidence: The format D_001CDB60 is "%f". FRONTEND:0x01D5A0, which fills
 *   one configuration entry, calls it for entries of type 2 and for each
 *   element of type 8 and gives every converter its context as an argument.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0F7970; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0F7970 */
extern char D_001CDB60[];
extern int sscanf(const char *, const char *, ...);

int func_0F7970(void *a0, float *a1, int context, float v0, float v1)
{
    if (sscanf(a0, D_001CDB60, a1) != 1) {
        return 0;
    }
    if (a1[0] < v0) {
        a1[0] = v0;
    }
    if (a1[0] > v1) {
        a1[0] = v1;
    }
    return 1;
}
