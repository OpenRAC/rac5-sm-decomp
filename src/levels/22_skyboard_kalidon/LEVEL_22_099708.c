/* RAC5 role
 * Symbol: func_099708
 * Name: DrawScaledTextEndingAt
 * Kind: descriptive
 * Subsystem: Text / Draw
 * Confidence: high
 * Behavior: Draws a string so that it ends at the given screen position,
 *   with separate horizontal and vertical scales, walking from the last
 *   character to the first. Code 0x90 before a character selects a color from
 *   a table when color codes are enabled, code 0x95 skips an embedded icon
 *   sequence without drawing it, and codes 0x92 and 0x93 choose the font of
 *   the next character. Every other character moves the pen left by its scaled
 *   width plus the horizontal scale and is drawn there as a quad 15 scaled
 *   lines high. It stops when a glyph would lie completely left of the screen,
 *   and stores the current color at the end.
 * Evidence: func_097B50 returns the texture cell, width and baseline drop of
 *   a character, func_09B538 draws a textured quad, and func_109530 decodes
 *   the embedded icon number and its length. D_0015B174 keeps the previous
 *   color across calls; the accepted caller at 0x13C10 passes 0.9 for both
 *   scales.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x099708; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x099708 */
struct Col {
    unsigned char a, b, c, d;
};

extern unsigned char D_0015B174;
extern unsigned int D_0015B170;
extern unsigned int *D_0015B34C;
extern unsigned char D_0015B190;
extern unsigned int D_0015B308[];
extern void *D_0015B150[];

extern int func_097E08(char *text);
extern int func_109530(unsigned char *text, int *used);
extern struct Col func_097B50(unsigned char idx, unsigned char sel);
extern void func_09B538(void *tex, short x0, short y0, short x1, short y1, unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);

static __inline__ int FontOf(unsigned char c, unsigned char isFont)
{
    return isFont ? c - 0x92 : 0;
}

/* The codes 0x80 to 0x83 use cells one line taller. */
static __inline__ int ExtraLine(unsigned char c)
{
    int extra;

    if ((unsigned char)(c + 0x80) <= 3) {
        extra = 1;
    } else {
        extra = 0;
    }
    return extra;
}

void func_099708(short x, short y, unsigned char *text, float scaleX, float scaleY)
{
    unsigned int color;
    float pen;
    float width;
    short height;
    short drop;
    int bottom;
    int i;
    int used;
    unsigned char c;
    unsigned char prev;
    int sel;
    int code;
    int isFont;
    int font;
    int extra;
    struct Col g;

    if (text == 0) {
        return;
    }
    if (D_0015B174 != 0) {
        color = D_0015B170;
    } else {
        color = *D_0015B34C;
    }
    D_0015B170 = color;
    i = func_097E08((char *)text) - 1;
    pen = x;
    height = scaleY * 15.0f;
    for (; i >= 0; i--) {
        c = text[i];
        sel = 0;
        if (i > 0) {
            prev = text[i - 1];
            if ((prev ^ 0x90) == 0) {
                if (D_0015B190 != 0) {
                    code = c - 1;
                    if ((unsigned char)code >= 0x10) {
                        color = D_0015B308[0];
                    } else {
                        color = D_0015B308[code];
                    }
                }
                i--;
                continue;
            }
            if ((prev ^ 0x95) == 0) {
                used = 0;
                func_109530(text + (i + 1), &used);
                i--;
                i -= used;
                continue;
            }
            isFont = (unsigned char)(prev - 0x92) < 2;
            if (isFont) {
                sel = FontOf(prev, isFont);
                i--;
            }
        }
        g = (font = sel, func_097B50(c, font));
        extra = ExtraLine(text[i]);
        drop = (signed char)g.d * scaleY;
        width = g.c * scaleX;
        pen -= width + scaleX;
        if (pen < 0.0f && pen + width < 0.0f) {
            break;
        }
        bottom = y + drop;
        func_09B538(D_0015B150[font], pen, bottom - height, pen + width, bottom, g.a, g.b, g.a + g.c, g.b + 0xF + extra, color);
    }
    D_0015B170 = color;
}
