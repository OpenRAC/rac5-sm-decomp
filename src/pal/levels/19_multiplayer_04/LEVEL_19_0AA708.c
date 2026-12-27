/* RAC5 role
 * Symbol: func_0AA708
 * Name: DrawFormattedMenuCaption
 * Kind: descriptive
 * Subsystem: Text / Draw
 * Confidence: high
 * Behavior: Formats text 0x1748 with the supplied value and centers it at x = 240, adding
 *   the requested vertical offset.
 * Evidence: The results table in func_119D00 passes the selected player's name and an
 *   offset of 10. func_098710 draws the formatted buffer.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0AB380
 */
extern char *func_10F9D0(int id);
extern unsigned short D_001ABC88;
extern int sprintf(char *s, const char *fmt, ...);
extern void func_098710(int a, int b, char *c);

void func_0AA708(int x, int y)
{
    char buf[128];
    char *fmt;

    fmt = func_10F9D0(0x1748);
    sprintf(buf, fmt, x);
    func_098710(0xF0, (short)(D_001ABC88 + y), buf);
}
