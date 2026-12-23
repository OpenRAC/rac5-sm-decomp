/* RAC5 role
 * Symbol: func_0F90B8
 * Name: ParseConfigUnsigned
 * Kind: descriptive
 * Subsystem: Config / Parser
 * Confidence: high
 * Behavior: Reads an unsigned whole number from a text, stores it and limits
 *   it to the given range; a maximum of 0 means no upper limit. Returns 1, or
 *   0 when the text does not hold a number. The context argument is not read.
 * Evidence: The format D_001CC5D8 is "%u". FRONTEND:0x01D5A0, which fills
 *   one configuration entry, calls it for entries of type 1 and for each
 *   element of type 7 and gives every converter its context as an argument.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0F90B8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0F90B8 */
extern char D_001CC5D8[];

extern int sscanf(const char *, const char *, ...);

int func_0F90B8(void *text, unsigned int *value, unsigned int lo,
               unsigned int hi, int context)
{
    if (sscanf(text, D_001CC5D8, value) != 1)
        return 0;
    if (*value < lo)
        *value = lo;
    if (hi != 0 && *value > hi)
        *value = hi;
    return 1;
}
