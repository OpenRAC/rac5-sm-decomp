/* RAC5 role
 * Symbol: func_097840
 * Name: DrawControlString
 * Kind: descriptive
 * Subsystem: Front end / Font drawing
 * Confidence: high
 * Behavior: Draws a string glyph by glyph from the given pen position. Code
 *   0x90 followed by an index selects a color, code 0x95 followed by an
 *   encoded number draws a 16 by 16 icon and advances 17 units, and codes 0x92
 *   and 0x93 choose the font table of the next character. The color in use is
 *   stored in D_001AAF30 at the start and at the end; a null string draws
 *   nothing.
 * Evidence: func_0974C0 returns texture cell, width and baseline drop of a
 *   character, func_09AEA8 and func_09B0C8 draw textured quads, and
 *   func_10F580 decodes the icon number and its length. The same three codes
 *   are walked by the accepted length routine at 0x00C338. Which setting
 *   D_001AAF50 represents is unknown; it only enables color changes.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x097840; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x097840 */
struct Col {
    unsigned char a, b, c, d;
};

extern unsigned char D_001AAF34;
extern unsigned int D_001AAF30;
extern unsigned int *D_001AB10C;
extern unsigned char D_001AAF50;
extern unsigned int D_001AB0C8[];
extern void *D_001AAB10[];
extern void *D_001AAF10[];

extern int func_097778(char *text);
extern int func_10F580(unsigned char *text, int *used);
extern struct Col func_0974C0(unsigned char idx, unsigned char sel);
extern void func_09B0C8(void *tex, short x0, short y0, short x1, short y1, unsigned int color);
extern void func_09AEA8(void *tex, short x0, short y0, short x1, short y1, unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);

/* Draws one glyph with its baseline drop and returns the pen position after it. The codes 0x80 to 0x83 use cells one line taller. */
static __inline__ short DrawGlyph(struct Col g, int sel, short x, short y, unsigned char *text, unsigned int color)
{
    int extra;

    if ((unsigned char)(*text + 0x80) <= 3) {
        extra = 1;
    } else {
        extra = 0;
    }
    func_09AEA8(D_001AAF10[sel], x, y + (signed char)g.d - 0xF, x + g.c, y + (signed char)g.d, g.a, g.b, g.a + g.c, g.b + 0xF + extra, color);
    return x + (g.c + 1);
}

void func_097840(short x, short y, unsigned char *text)
{
    unsigned int color;
    unsigned int i;
    unsigned int len;
    unsigned int n;
    int used;
    unsigned char c;
    int sel;
    int code;

    if (text == 0) {
        return;
    }
    if (D_001AAF34 != 0) {
        color = D_001AAF30;
    } else {
        color = *D_001AB10C;
    }
    D_001AAF30 = color;
    len = func_097778((char *)text);
    i = 0;
    while (i < len) {
        c = text[i];
        if ((c ^ 0x90) == 0) {
            i++;
            if (D_001AAF50 != 0) {
                code = text[i] - 1;
                if ((unsigned char)code >= 0x10) {
                    color = D_001AB0C8[0];
                } else {
                    color = D_001AB0C8[code];
                }
            }
        } else if ((c ^ 0x95) == 0) {
            n = i + 1;
            used = 0;
            func_09B0C8(D_001AAB10[func_10F580(text + n, &used)], x, y - 0x10, x + 0x10, y, 0xFFFFFFFF);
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
            x = DrawGlyph(func_0974C0(text[i], sel), sel, x, y, &text[i], color);
        }
        i++;
    }
    D_001AAF30 = color;
}
