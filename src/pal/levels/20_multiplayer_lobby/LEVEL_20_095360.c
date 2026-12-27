/* RAC5 role
 * Symbol: func_095360
 * Name: DrawFormattedMenuCaption
 * Kind: descriptive
 * Subsystem: Text / Draw
 * Confidence: high
 * Behavior: Formats text 0x1748 with the supplied value and centers it at x = 240, adding
 *   the requested vertical offset.
 * Evidence: The results table in func_0EB738 passes the selected player's name and an
 *   offset of 10. func_083578 draws the formatted buffer.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x095F68
 */
extern char *func_0E2118(int id);
extern unsigned short D_0010D1E8;
extern int sprintf(char *s, const char *fmt, ...);
extern void func_083578(int a, int b, char *c);

void func_095360(int x, int y)
{
    char buf[128];
    char *fmt;

    fmt = func_0E2118(0x1748);
    sprintf(buf, fmt, x);
    func_083578(0xF0, (short)(D_0010D1E8 + y), buf);
}
