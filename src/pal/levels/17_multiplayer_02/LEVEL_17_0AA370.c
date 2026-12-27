/* RAC5 role
 * Symbol: func_0AA370
 * Name: DrawFormattedMenuCaption
 * Kind: descriptive
 * Subsystem: Text / Draw
 * Confidence: high
 * Behavior: Formats text 0x1748 with the supplied value and centers it at x = 240, adding
 *   the requested vertical offset.
 * Evidence: The results table in func_118D08 passes the selected player's name and an
 *   offset of 10. func_098378 draws the formatted buffer.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0AAFE8
 */
extern char *func_10E8A8(int id);
extern unsigned short D_0019E108;
extern int sprintf(char *s, const char *fmt, ...);
extern void func_098378(int a, int b, char *c);

void func_0AA370(int x, int y)
{
    char buf[128];
    char *fmt;

    fmt = func_10E8A8(0x1748);
    sprintf(buf, fmt, x);
    func_098378(0xF0, (short)(D_0019E108 + y), buf);
}
