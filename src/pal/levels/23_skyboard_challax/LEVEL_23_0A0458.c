/* RAC5 role
 * Symbol: func_0A0458
 * Name: MeasureControlString
 * Kind: inferred
 * Subsystem: Text
 * Confidence: medium
 * Behavior: Accumulates the width of glyphs and icons while skipping color
 *   commands.
 * Evidence: Command 0x95 adds 17 and ordinary characters contribute the
 *   third byte of the glyph plus one. The original name is unknown.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0A0B18
 */

struct Col {
    unsigned char a, b, c, d, e;
};
extern struct Col func_0A02B0(unsigned char idx, unsigned char sel);
extern int func_1237D8(unsigned char *p, int *used);

unsigned short func_0A0458(unsigned char *data, unsigned len)
{
    unsigned i;
    unsigned short total;
    unsigned n;
    int used;
    unsigned char c;
    int sel;
    int t1;

    if (data == 0)
        return 0;
    i = 0;
    total = 0;
    while (i < len) {
        c = data[i];
        if ((c ^ 0x90) == 0) {
            i++;
        } else if ((c ^ 0x95) == 0) {
            n = i + 1;
            used = 0;
            func_1237D8(data + n, &used);
            total += 0x11;
            i = n + used;
        } else {
            sel = c - 0x92;
            if ((unsigned char)(c - 0x92) >= 2)
                sel = 0;
            if (sel)
                i++;
            t1 = total + 1;
            total = t1 + func_0A02B0(data[i], sel).c;
        }
        i++;
    }
    return total;
}
