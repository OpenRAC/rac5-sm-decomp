/* RAC5 role
 * Symbol: func_0A9E08
 * Name: DrawFormattedMenuCaption
 * Kind: descriptive
 * Subsystem: Text / Draw
 * Confidence: high
 * Behavior: Formats text 0x1748 with the supplied value and centers it at x = 240, adding
 *   the requested vertical offset.
 * Evidence: The results table in func_118380 passes the selected player's name and an
 *   offset of 10. func_097E90 draws the formatted buffer.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0AAA80
 */
extern char *func_10DFE0(int id);
extern unsigned short D_001ABF88;
extern int sprintf(char *s, const char *fmt, ...);
extern void func_097E90(int a, int b, char *c);

void func_0A9E08(int x, int y)
{
    char buf[128];
    char *fmt;

    fmt = func_10DFE0(0x1748);
    sprintf(buf, fmt, x);
    func_097E90(0xF0, (short)(D_001ABF88 + y), buf);
}
