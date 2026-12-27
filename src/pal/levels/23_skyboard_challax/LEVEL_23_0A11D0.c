/* RAC5 role
 * Symbol: func_0A11D0
 * Name: DrawFixedWidthControlString
 * Kind: descriptive
 * Subsystem: HUD / Font drawing
 * Confidence: high
 * Behavior: Draws a string in cells of one fixed width, centering each glyph
 *   in its cell and scaling its width and baseline drop by two factors. Codes
 *   0x90, 0x95 and 0x92 or 0x93 select a color, draw a 16 by 16 icon and
 *   choose the font table of the next character. Stops when the pen passes x
 *   480 or the string ends, and stores the color in use in D_001CF1F0.
 * Evidence: func_0A02B0 returns texture cell, width and drop of a character,
 *   func_0A3C98 draws the quad and func_1237D8 decodes the icon number and its
 *   length. The icon is always drawn at the starting x position, not at the
 *   pen. What the switch D_001CF210 stands for is unknown; it only enables
 *   color changes.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0A19F8
 */

/* LEVEL_23.REL:0x0A19F8 */
struct Col {
    unsigned char a, b, c, d, e;
};

extern unsigned char D_001CF1F4;
extern unsigned int D_001CF1F0;
extern unsigned int *D_001CF3CC;
extern unsigned char D_001CF210;
extern unsigned int D_001CF388[];
extern void *D_001CEDD0[];
extern void *D_001CF1D0[];

extern int func_0A0568(char *text);
extern int func_1237D8(unsigned char *text, int *used);
extern struct Col func_0A02B0(unsigned char idx, unsigned char sel);
extern void func_0A3EB8(void *tex, short x0, short y0, short x1, short y1, unsigned int color);
extern void func_0A3C98(void *tex, short x0, short y0, short x1, short y1, unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);

/* Draws one glyph centred in a cell of the given width. The codes 0x80 to 0x83 use cells one line taller. */
static __inline__ void DrawGlyph(struct Col g, int sel, float x, short y, unsigned char *text, float cell, float sx, float sy, short height, unsigned int color)
{
    int extra;
    short adjusted;
    float width = g.c * sx;
    float offset = (cell - width) * 0.5f;
    float left;
    int bottom;
    short drop = (short)((signed char)g.d * sy);

    if ((unsigned char)(*text + 0x80) <= 3) {
        extra = 1;
    } else {
        extra = 0;
    }
    adjusted = height;
    if (sy < 1.0f)
        adjusted = height + (int)((signed char)g.e * sy);
    left = x + offset;
    bottom = y + drop;
    func_0A3C98(D_001CF1D0[sel], left, bottom - adjusted, left + width, bottom, g.a, g.b, g.a + g.c, g.b + 0xF + extra, color);
}

static __inline__ int FontOf(unsigned char c, unsigned char isFont)
{
    return isFont ? c - 0x92 : 0;
}

void func_0A11D0(short x, short y, char *text, float cell, float sx, float sy)
{
    unsigned int color;
    unsigned int i;
    unsigned int len;
    unsigned int n;
    int used;
    unsigned char c;
    int sel;
    short height;
    float pen;

    if (text == 0) {
        return;
    }
    if (D_001CF1F4 != 0) {
        color = D_001CF1F0;
    } else {
        color = *D_001CF3CC;
    }
    D_001CF1F0 = color;
    pen = x;
    len = func_0A0568(text);
    i = 0;
    height = sy * 15.0f;
    while (i < len) {
        c = text[i];
        if ((c ^ 0x90) == 0) {
            i++;
            if (D_001CF210 != 0) {
                color = D_001CF388[text[i]];
            }
        } else {
            if ((c ^ 0x95) == 0) {
                n = i + 1;
                used = 0;
                func_0A3EB8(D_001CEDD0[func_1237D8((unsigned char *)text + n, &used)], x, y - 0x10, x + 0x10, y, 0xFFFFFFFF);
                pen += cell;
                i = n + used;
            } else {
                sel = FontOf(c, (unsigned char)(c - 0x92) < 2);
                if (sel) {
                    i++;
                }
                DrawGlyph(func_0A02B0(text[i], sel), sel, pen, y, (unsigned char *)&text[i], cell, sx, sy, height, color);
                pen += cell;
            }
            if (pen > 480.0f) {
                break;
            }
        }
        i++;
    }
    D_001CF1F0 = color;
}
