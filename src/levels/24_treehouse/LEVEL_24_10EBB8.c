/* RAC5 role
 * Symbol: func_10EBB8
 * Name: ParseConfigInteger
 * Kind: descriptive
 * Subsystem: Config / Parser
 * Confidence: high
 * Behavior: Reads a signed whole number from a text, stores it and limits it
 *   to the given range. Returns 1, or 0 when the text does not hold a number.
 *   The context argument is not read.
 * Evidence: The format D_001E8490 is "%d". FRONTEND:0x01D5A0, which fills
 *   one configuration entry, calls it for entries of type 0 and for each
 *   element of type 6 and gives every converter its context as an argument.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x10EBB8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x10EBB8 */
extern int sscanf(const char *, const char *, ...);
extern char D_001E8490[];

int func_10EBB8(const char *text, int *value, int minimum, int maximum, int context)
{
    if (sscanf(text, D_001E8490, value) == 1) {
        if (*value < minimum) {
            *value = minimum;
        }
        if (maximum < *value) {
            *value = maximum;
        }
        return 1;
    }
    return 0;
}
