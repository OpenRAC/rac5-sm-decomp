/* RAC5 role
 * Symbol: func_111EB8
 * Name: ParseConfigBoolean
 * Kind: descriptive
 * Subsystem: Config / Parser
 * Confidence: high
 * Behavior: Reads a truth value from a text and stores it as one byte. The
 *   first letter of the lowercase text decides: t, y or 1 is true; f, 0, o, n
 *   or ! is false. Any other text is compared with the words true, on, yes,
 *   false, off and no. Returns 1, or 0 with a stored false when nothing fits.
 *   The context argument is not read.
 * Evidence: func_111BF8 copies the text in lowercase, and D_00201328 to
 *   D_00201350 are the six words. FRONTEND:0x01D5A0, which fills one
 *   configuration entry, calls it for entries of type 3 and gives every
 *   converter its context as an argument.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x111EB8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x111EB8 */
extern char D_00201328[];
extern char D_00201330[];
extern char D_00201338[];
extern char D_00201340[];
extern char D_00201348[];
extern char D_00201350[];
extern int strcasecmp(const char *a, const char *b);
extern char *func_111BF8(const char *src, char *buf);

int func_111EB8(const char *src, char *out, int context)
{
    char buf[0x200];

    func_111BF8(src, buf);
    if (buf[0] == 't' || buf[0] == 'y' || buf[0] == '1')
        goto yes;
    if (buf[0] == 'f' || buf[0] == '0' || buf[0] == 'o' || buf[0] == 'n' || buf[0] == '!')
        goto no;
    if (!strcasecmp(buf, D_00201328) || !strcasecmp(buf, D_00201330) || !strcasecmp(buf, D_00201338)) {
yes:
        *out = 1;
        return 1;
    }
    if (!strcasecmp(buf, D_00201340) || !strcasecmp(buf, D_00201348) || !strcasecmp(buf, D_00201350))
        goto no;
    *out = 0;
    return 0;
no:
    *out = 0;
    return 1;
}
