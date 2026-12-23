/* RAC5 role
 * Symbol: func_116CE0
 * Name: ParseConfigBoolean
 * Kind: descriptive
 * Subsystem: Config / Parser
 * Confidence: high
 * Behavior: Reads a truth value from a text and stores it as one byte. The
 *   first letter of the lowercase text decides: t, y or 1 is true; f, 0, o, n
 *   or ! is false. Any other text is compared with the words true, on, yes,
 *   false, off and no. Returns 1, or 0 with a stored false when nothing fits.
 *   The context argument is not read.
 * Evidence: func_116A20 copies the text in lowercase, and D_002206A8 to
 *   D_002206D0 are the six words. FRONTEND:0x01D5A0, which fills one
 *   configuration entry, calls it for entries of type 3 and gives every
 *   converter its context as an argument.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x116CE0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x116CE0 */
extern char D_002206A8[];
extern char D_002206B0[];
extern char D_002206B8[];
extern char D_002206C0[];
extern char D_002206C8[];
extern char D_002206D0[];
extern int strcasecmp(const char *a, const char *b);
extern char *func_116A20(const char *src, char *buf);

int func_116CE0(const char *src, char *out, int context)
{
    char buf[0x200];

    func_116A20(src, buf);
    if (buf[0] == 't' || buf[0] == 'y' || buf[0] == '1')
        goto yes;
    if (buf[0] == 'f' || buf[0] == '0' || buf[0] == 'o' || buf[0] == 'n' || buf[0] == '!')
        goto no;
    if (!strcasecmp(buf, D_002206A8) || !strcasecmp(buf, D_002206B0) || !strcasecmp(buf, D_002206B8)) {
yes:
        *out = 1;
        return 1;
    }
    if (!strcasecmp(buf, D_002206C0) || !strcasecmp(buf, D_002206C8) || !strcasecmp(buf, D_002206D0))
        goto no;
    *out = 0;
    return 0;
no:
    *out = 0;
    return 1;
}
