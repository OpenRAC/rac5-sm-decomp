/* RAC5 role
 * Symbol: func_0F7878
 * Name: ParseConfigInteger
 * Kind: descriptive
 * Subsystem: Config / Parser
 * Confidence: high
 * Behavior: Reads a signed whole number from a text, stores it and limits it
 *   to the given range. Returns 1, or 0 when the text does not hold a number.
 *   The context argument is not read.
 * Evidence: The format D_001CDB50 is "%d". FRONTEND:0x01D5A0, which fills
 *   one configuration entry, calls it for entries of type 0 and for each
 *   element of type 6 and gives every converter its context as an argument.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0F7878; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0F7878 */
extern int sscanf(const char *, const char *, ...);
extern char D_001CDB50[];

int func_0F7878(const char *text, int *value, int minimum, int maximum, int context)
{
    if (sscanf(text, D_001CDB50, value) == 1) {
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
