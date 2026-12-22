/* RAC5 role
 * Symbol: func_0987F8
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
 * Evidence: func_096C40 returns the texture cell, width and baseline drop of
 *   a character, func_09A628 draws a textured quad, and func_10DB90 decodes
 *   the embedded icon number and its length. D_001AB234 keeps the previous
 *   color across calls; the accepted caller at 0x13C10 passes 0.9 for both
 *   scales.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0987F8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0987F8 */
struct Col {
    unsigned char a, b, c, d;
};

extern unsigned char D_001AB234;
extern unsigned int D_001AB230;
extern unsigned int *D_001AB40C;
extern unsigned char D_001AB250;
extern unsigned int D_001AB3C8[];
extern void *D_001AB210[];

extern int func_096EF8(char *text);
extern int func_10DB90(unsigned char *text, int *used);
extern struct Col func_096C40(unsigned char idx, unsigned char sel);
extern void func_09A628(void *tex, short x0, short y0, short x1, short y1, unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);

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

void func_0987F8(short x, short y, unsigned char *text, float scaleX, float scaleY)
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
    if (D_001AB234 != 0) {
        color = D_001AB230;
    } else {
        color = *D_001AB40C;
    }
    D_001AB230 = color;
    i = func_096EF8((char *)text) - 1;
    pen = x;
    height = scaleY * 15.0f;
    for (; i >= 0; i--) {
        c = text[i];
        sel = 0;
        if (i > 0) {
            prev = text[i - 1];
            if ((prev ^ 0x90) == 0) {
                if (D_001AB250 != 0) {
                    code = c - 1;
                    if ((unsigned char)code >= 0x10) {
                        color = D_001AB3C8[0];
                    } else {
                        color = D_001AB3C8[code];
                    }
                }
                i--;
                continue;
            }
            if ((prev ^ 0x95) == 0) {
                used = 0;
                func_10DB90(text + (i + 1), &used);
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
        g = (font = sel, func_096C40(c, font));
        extra = ExtraLine(text[i]);
        drop = (signed char)g.d * scaleY;
        width = g.c * scaleX;
        pen -= width + scaleX;
        if (pen < 0.0f && pen + width < 0.0f) {
            break;
        }
        bottom = y + drop;
        func_09A628(D_001AB210[font], pen, bottom - height, pen + width, bottom, g.a, g.b, g.a + g.c, g.b + 0xF + extra, color);
    }
    D_001AB230 = color;
}
