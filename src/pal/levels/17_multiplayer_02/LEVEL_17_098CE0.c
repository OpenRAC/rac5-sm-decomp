/* RAC5 role
 * Symbol: func_098CE0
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
 * Evidence: func_097128 returns the texture cell, width and baseline drop of
 *   a character, func_09AB10 draws a textured quad, and func_10E458 decodes
 *   the embedded icon number and its length. D_0019D3B4 keeps the previous
 *   color across calls; the accepted caller at 0x13C10 passes 0.9 for both
 *   scales.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x099690
 */

/* LEVEL_17.REL:0x099690 */
extern float D_PAL_L17_001992F8, D_PAL_L17_001992FC, D_PAL_L17_00199300;

struct Col {
    unsigned char a, b, c, d, e;
};

extern unsigned char D_0019D3B4;
extern unsigned int D_0019D3B0;
extern unsigned int *D_0019D58C;
extern unsigned char D_0019D3D0;
extern unsigned int D_0019D548[];
extern void *D_0019D390[];

extern int func_0973E0(char *text);
extern int func_10E458(unsigned char *text, int *used);
extern struct Col func_097128(unsigned char idx, unsigned char sel);
extern void func_PAL_L17_09B7D8(void *tex, short x0, short y0, short x1, short y1, unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);

static __inline__ int FontOf(unsigned char c, unsigned char isFont)
{
    return isFont ? c - 0x92 : 0;
}

static __inline__ int IsExtended(unsigned char font, unsigned char code)
{
    int result = 0;

    if (font || code >= 0xC0)
        result = 1;
    return result;
}

static __inline__ void SetOffset(int font, unsigned char code, float scale)
{
    D_PAL_L17_001992F8 = 0.0f;
    if (scale < 1.0f && scale >= 0.8f) {
        if (!font && code == 0xC7)
            D_PAL_L17_001992F8 = 0.0f;
        else
            D_PAL_L17_001992F8 = D_PAL_L17_00199300;
    } else if (scale < 0.8f) {
        if (!font && code == 0xC7)
            D_PAL_L17_001992F8 = 0.0f;
        else
            D_PAL_L17_001992F8 = D_PAL_L17_001992FC;
    }
}

void func_098CE0(short x, short y, unsigned char *text, float scaleX, float scaleY)
{
    unsigned int color;
    float pen;
    float width;
    short height;
    short glyphHeight;
    unsigned char extended, glyph;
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
    if (D_0019D3B4 != 0) {
        color = D_0019D3B0;
    } else {
        color = *D_0019D58C;
    }
    D_0019D3B0 = color;
    i = func_0973E0((char *)text) - 1;
    pen = x;
    height = scaleY * 15.0f;
    for (; i >= 0; i--) {
        c = text[i];
        sel = 0;
        if (i > 0) {
            prev = text[i - 1];
            if ((prev ^ 0x90) == 0) {
                if (D_0019D3D0 != 0) {
                    code = c - 1;
                    if ((unsigned char)code >= 0x10) {
                        color = D_0019D548[0];
                    } else {
                        color = D_0019D548[code];
                    }
                }
                i--;
                continue;
            }
            if ((prev ^ 0x95) == 0) {
                used = 0;
                func_10E458(text + (i + 1), &used);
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
        g = (font = sel, func_097128(c, font));
        /* Codes 0x80 to 0x83 use cells one line taller. */
        glyph = text[i];
        extra = (unsigned char)(glyph + 0x80) < 4;
        drop = (signed char)g.d * scaleY;
        width = g.c * scaleX;
        pen -= width + scaleX;
        if (pen < 0.0f && pen + width < 0.0f) {
            break;
        }
        glyphHeight = height;
        if (scaleY < 1.0f)
            glyphHeight += (int)((signed char)g.e * scaleY);
        extended = IsExtended(font, glyph);
        if (extended)
            SetOffset(sel, text[i], scaleY);
        bottom = y + drop;
        func_PAL_L17_09B7D8(D_0019D390[font], pen, bottom - glyphHeight, pen + width, bottom, g.a, g.b, g.a + g.c, g.b + 0xF + extra, color);
    }
    D_0019D3B0 = color;
}
