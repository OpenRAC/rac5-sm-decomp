/* RAC5 role
 * Symbol: func_0AA790
 * Name: DrawTextCentered
 * Kind: descriptive
 * Subsystem: Text / Draw
 * Confidence: high
 * Behavior: Draws a string centered on the given screen position. It
 *   measures the string, moves the pen left by half its width and draws from
 *   left to right. Code 0x90 selects a colour from a table when colour codes
 *   are enabled, code 0x95 draws an embedded 16 by 16 icon, and codes 0x92 and
 *   0x93 choose the font of the next character. The current colour is stored
 *   at the end.
 * Evidence: func_0A9878 returns the pixel width of a string, func_0A9540 the
 *   texture cell, width and baseline drop of a character, and func_0ACF28 and
 *   func_0AD148 draw the textured quads. A null string draws nothing.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0AA790; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0AA790 */
struct Col {
    unsigned char a, b, c, d;
};

extern unsigned char D_001FBDF4;
extern unsigned int D_001FBDF0;
extern unsigned int *D_001FBFCC;
extern unsigned char D_001FBE10;
extern unsigned int D_001FBF88[];
extern void *D_001FB9D0[];
extern void *D_001FBDD0[];

extern int func_0A97F8(char *text);
extern int func_0A9878(char *text);
extern int func_132060(unsigned char *text, int *used);
extern struct Col func_0A9540(unsigned char idx, unsigned char sel);
extern void func_0AD148(void *tex, short x0, short y0, short x1, short y1, unsigned int color);
extern void func_0ACF28(void *tex, short x0, short y0, short x1, short y1, unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);

/* Draws one glyph with its baseline drop and returns the pen position after it. The codes 0x80 to 0x83 use cells one line taller. */
static __inline__ short DrawGlyph(struct Col g, int sel, short x, short y, unsigned char *text, unsigned int color)
{
    int extra;

    if ((unsigned char)(*text + 0x80) <= 3) {
        extra = 1;
    } else {
        extra = 0;
    }
    func_0ACF28(D_001FBDD0[sel], x, y + (signed char)g.d - 0xF, x + g.c, y + (signed char)g.d, g.a, g.b, g.a + g.c, g.b + 0xF + extra, color);
    return x + (g.c + 1);
}

void func_0AA790(short x, short y, unsigned char *text)
{
    unsigned int color;
    unsigned int i;
    unsigned int len;
    unsigned int n;
    int used;
    unsigned char c;
    int sel;
    int code;
    short width;

    if (text == 0) {
        return;
    }
    if (D_001FBDF4 != 0) {
        color = D_001FBDF0;
    } else {
        color = *D_001FBFCC;
    }
    D_001FBDF0 = color;
    i = 0;
    width = func_0A9878((char *)text);
    len = func_0A97F8((char *)text);
    x -= width >> 1;
    while (i < len) {
        c = text[i];
        if ((c ^ 0x90) == 0) {
            i++;
            if (D_001FBE10 != 0) {
                code = text[i] - 1;
                if ((unsigned char)code >= 0x10) {
                    color = D_001FBF88[0];
                } else {
                    color = D_001FBF88[code];
                }
            }
        } else if ((c ^ 0x95) == 0) {
            n = i + 1;
            used = 0;
            func_0AD148(D_001FB9D0[func_132060(text + n, &used)], x, y - 0x10, x + 0x10, y, 0xFFFFFFFF);
            x += 0x11;
            i = n + used;
        } else {
            sel = c - 0x92;
            if ((unsigned char)(c - 0x92) >= 2) {
                sel = 0;
            }
            if (sel) {
                i++;
            }
            x = DrawGlyph(func_0A9540(text[i], sel), sel, x, y, &text[i], color);
        }
        i++;
    }
    D_001FBDF0 = color;
}
