/* RAC5 role
 * Symbol: func_116C38
 * Name: ParseConfigBoolean
 * Kind: descriptive
 * Subsystem: Config / Parser
 * Confidence: high
 * Behavior: Reads a truth value from a text and stores it as one byte. The
 *   first letter of the lowercase text decides: t, y or 1 is true; f, 0, o, n
 *   or ! is false. Any other text is compared with the words true, on, yes,
 *   false, off and no. Returns 1, or 0 with a stored false when nothing fits.
 *   The context argument is not read.
 * Evidence: func_116978 copies the text in lowercase, and D_00230628 to
 *   D_00230650 are the six words. FRONTEND:0x01D5A0, which fills one
 *   configuration entry, calls it for entries of type 3 and gives every
 *   converter its context as an argument.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x116C38; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x116C38 */
extern char D_00230628[];
extern char D_00230630[];
extern char D_00230638[];
extern char D_00230640[];
extern char D_00230648[];
extern char D_00230650[];
extern int strcasecmp(const char *a, const char *b);
extern char *func_116978(const char *src, char *buf);

int func_116C38(const char *src, char *out, int context)
{
    char buf[0x200];

    func_116978(src, buf);
    if (buf[0] == 't' || buf[0] == 'y' || buf[0] == '1')
        goto yes;
    if (buf[0] == 'f' || buf[0] == '0' || buf[0] == 'o' || buf[0] == 'n' || buf[0] == '!')
        goto no;
    if (!strcasecmp(buf, D_00230628) || !strcasecmp(buf, D_00230630) || !strcasecmp(buf, D_00230638)) {
yes:
        *out = 1;
        return 1;
    }
    if (!strcasecmp(buf, D_00230640) || !strcasecmp(buf, D_00230648) || !strcasecmp(buf, D_00230650))
        goto no;
    *out = 0;
    return 0;
no:
    *out = 0;
    return 1;
}
