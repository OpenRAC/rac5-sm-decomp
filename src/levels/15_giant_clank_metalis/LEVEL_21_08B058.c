/* RAC5 role
 * Symbol: func_08B058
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
 * Evidence: func_08A140 returns the pixel width of a string, func_089E08 the
 *   texture cell, width and baseline drop of a character, and func_08D7F0 and
 *   func_08DA10 draw the textured quads. A null string draws nothing.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x08B058; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x08B058 */
struct Col {
    unsigned char a, b, c, d;
};

extern unsigned char D_00150A74;
extern unsigned int D_00150A70;
extern unsigned int *D_00150C4C;
extern unsigned char D_00150A90;
extern unsigned int D_00150C08[];
extern void *D_00150650[];
extern void *D_00150A50[];

extern int func_08A0C0(char *text);
extern int func_08A140(char *text);
extern int func_0F0F28(unsigned char *text, int *used);
extern struct Col func_089E08(unsigned char idx, unsigned char sel);
extern void func_08DA10(void *tex, short x0, short y0, short x1, short y1, unsigned int color);
extern void func_08D7F0(void *tex, short x0, short y0, short x1, short y1, unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);

/* Draws one glyph with its baseline drop and returns the pen position after it. The codes 0x80 to 0x83 use cells one line taller. */
static __inline__ short DrawGlyph(struct Col g, int sel, short x, short y, unsigned char *text, unsigned int color)
{
    int extra;

    if ((unsigned char)(*text + 0x80) <= 3) {
        extra = 1;
    } else {
        extra = 0;
    }
    func_08D7F0(D_00150A50[sel], x, y + (signed char)g.d - 0xF, x + g.c, y + (signed char)g.d, g.a, g.b, g.a + g.c, g.b + 0xF + extra, color);
    return x + (g.c + 1);
}

void func_08B058(short x, short y, unsigned char *text)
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
    if (D_00150A74 != 0) {
        color = D_00150A70;
    } else {
        color = *D_00150C4C;
    }
    D_00150A70 = color;
    i = 0;
    width = func_08A140((char *)text);
    len = func_08A0C0((char *)text);
    x -= width >> 1;
    while (i < len) {
        c = text[i];
        if ((c ^ 0x90) == 0) {
            i++;
            if (D_00150A90 != 0) {
                code = text[i] - 1;
                if ((unsigned char)code >= 0x10) {
                    color = D_00150C08[0];
                } else {
                    color = D_00150C08[code];
                }
            }
        } else if ((c ^ 0x95) == 0) {
            n = i + 1;
            used = 0;
            func_08DA10(D_00150650[func_0F0F28(text + n, &used)], x, y - 0x10, x + 0x10, y, 0xFFFFFFFF);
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
            x = DrawGlyph(func_089E08(text[i], sel), sel, x, y, &text[i], color);
        }
        i++;
    }
    D_00150A70 = color;
}
