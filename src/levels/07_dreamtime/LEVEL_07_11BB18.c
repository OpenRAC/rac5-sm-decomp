/* RAC5 role
 * Symbol: func_11BB18
 * Name: ParseConfigBoolean
 * Kind: descriptive
 * Subsystem: Config / Parser
 * Confidence: high
 * Behavior: Reads a truth value from a text and stores it as one byte. The
 *   first letter of the lowercase text decides: t, y or 1 is true; f, 0, o, n
 *   or ! is false. Any other text is compared with the words true, on, yes,
 *   false, off and no. Returns 1, or 0 with a stored false when nothing fits.
 *   The context argument is not read.
 * Evidence: func_11B858 copies the text in lowercase, and D_0022C428 to
 *   D_0022C450 are the six words. FRONTEND:0x01D5A0, which fills one
 *   configuration entry, calls it for entries of type 3 and gives every
 *   converter its context as an argument.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x11BB18; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x11BB18 */
extern char D_0022C428[];
extern char D_0022C430[];
extern char D_0022C438[];
extern char D_0022C440[];
extern char D_0022C448[];
extern char D_0022C450[];
extern int strcasecmp(const char *a, const char *b);
extern char *func_11B858(const char *src, char *buf);

int func_11BB18(const char *src, char *out, int context)
{
    char buf[0x200];

    func_11B858(src, buf);
    if (buf[0] == 't' || buf[0] == 'y' || buf[0] == '1')
        goto yes;
    if (buf[0] == 'f' || buf[0] == '0' || buf[0] == 'o' || buf[0] == 'n' || buf[0] == '!')
        goto no;
    if (!strcasecmp(buf, D_0022C428) || !strcasecmp(buf, D_0022C430) || !strcasecmp(buf, D_0022C438)) {
yes:
        *out = 1;
        return 1;
    }
    if (!strcasecmp(buf, D_0022C440) || !strcasecmp(buf, D_0022C448) || !strcasecmp(buf, D_0022C450))
        goto no;
    *out = 0;
    return 0;
no:
    *out = 0;
    return 1;
}
