/* RAC5 role
 * Symbol: func_00D298
 * Name: DrawTextScaledCentered
 * Kind: descriptive
 * Subsystem: Text / Draw
 * Confidence: high
 * Behavior: Draws a string centered on the given screen position, with
 *   separate horizontal and vertical scales. It measures the string, scales
 *   the width and moves the pen left by half of it, then draws from left to
 *   right. Code 0x90 selects a color from a table when color codes are
 *   enabled, code 0x95 draws an embedded 16 by 16 icon, and codes 0x92 and
 *   0x93 choose the font of the next character. The fifth glyph byte adjusts the
 *   height below full scale. A nonzero font or a code of at least 0xC0
 *   triggers a scale-dependent offset adjustment. Drawing stops when the pen
 *   passes 480 pixels and the current color is stored at the end.
 * Evidence: func_00C4C8 returns the pixel width of a string, func_00C448 its
 *   length, func_00C190 the texture cell, width and baseline drop of a
 *   character, func_01F550 the icon number, and func_PAL_FE_00F548 and func_00EC10
 *   draw the textured quads. A null string draws nothing.
 * Scope: SCES_550.19, FRONTEND.REL + 0x00D9C0
 */

/* FRONTEND.REL:0x00D9C0 */
struct Col {
    unsigned char a, b, c, d, e;
};

extern float D_PAL_FE_0002C268;
extern float D_PAL_FE_0002C26C;
extern float D_PAL_FE_0002C270;
extern unsigned char D_0002FDF4;
extern unsigned int D_0002FDF0;
extern unsigned int *D_0002FFDC;
extern unsigned char D_0002FE20;
extern unsigned int D_0002FF98[];
extern void *D_0002F9D0[];
extern void *D_0002FDD0[];

extern int func_00C448(char *text);
extern int func_00C4C8(char *text);
extern int func_01F550(unsigned char *text, int *used);
extern struct Col func_00C190(unsigned char idx, unsigned char sel);
extern void func_00EC10(void *tex, short x0, short y0, short x1, short y1, unsigned int color);
extern void func_PAL_FE_00F548(void *tex, short x0, short y0, short x1, short y1, unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);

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

static __inline__ int FontOf(unsigned char c, unsigned char isFont)
{
    return isFont ? c - 0x92 : 0;
}

static __inline__ int IsExtended(unsigned char ch, unsigned char font)
{
    int result = 0;

    if (font || ch >= 0xC0)
        result = 1;
    return result;
}

static __inline__ void SetAdjustment(unsigned char ch, int font, float scaleY)
{
    D_PAL_FE_0002C268 = 0.0f;
    if (scaleY < 1.0f && scaleY >= 0.8f) {
        if (font == 0 && ch == 0xC7)
            D_PAL_FE_0002C268 = 0.0f;
        else
            D_PAL_FE_0002C268 = D_PAL_FE_0002C270;
    } else if (scaleY < 0.8f) {
        if (font == 0 && ch == 0xC7)
            D_PAL_FE_0002C268 = 0.0f;
        else
            D_PAL_FE_0002C268 = D_PAL_FE_0002C26C;
    }
}

void func_00D298(short x, short y, unsigned char *text, float scaleX, float scaleY)
{
    unsigned int color;
    float pen;
    short extent;
    short height;
    short glyphHeight;
    unsigned int i;
    unsigned int len;
    unsigned int n;
    int used;
    unsigned char c;
    int sel;
    int code;
    float width;
    short drop;
    int bottom;
    int extra;
    int font;
    struct Col g;

    if (text == 0) {
        return;
    }
    if (D_0002FDF4 != 0) {
        color = D_0002FDF0;
    } else {
        color = *D_0002FFDC;
    }
    D_0002FDF0 = color;
    i = 0;
    extent = func_00C4C8((char *)text) * scaleX;
    len = func_00C448((char *)text);
    x -= extent >> 1;
    pen = x;
    height = scaleY * 15.0f;
    while (i < len) {
        c = text[i];
        if ((c ^ 0x90) == 0) {
            i++;
            if (D_0002FE20 != 0) {
                code = text[i] - 1;
                if ((unsigned char)code >= 0x10) {
                    color = D_0002FF98[0];
                } else {
                    color = D_0002FF98[code];
                }
            }
        } else {
            if ((c ^ 0x95) == 0) {
                int top = y - 16, right = x + 16;
                n = i + 1;
                used = 0;
                func_00EC10(D_0002F9D0[func_01F550(text + n, &used)], pen, top, right, y, 0xFFFFFFFF);
                pen += scaleX * 17.0f;
                i = n + used;
            } else {
                sel = FontOf(c, (unsigned char)(c - 0x92) < 2);
                if (sel) {
                    i++;
                }
                g = (font = sel, func_00C190(text[i], font));
                extra = ExtraLine(text[i]);
                drop = (signed char)g.d * scaleY;
                width = g.c * scaleX;
                glyphHeight = height;
                if (scaleY < 1.0f)
                    glyphHeight += (int)((signed char)g.e * scaleY);
                if ((unsigned char)IsExtended(text[i], font))
                    SetAdjustment(text[i], sel, scaleY);
                bottom = y + drop;
                func_PAL_FE_00F548(D_0002FDD0[font], pen, bottom - glyphHeight, pen + width, bottom, g.a, g.b, g.a + g.c, g.b + 0xF + extra, color);
                pen += width + scaleX;
            }
            if (pen > 480.0f) {
                break;
            }
        }
        i++;
    }
    D_0002FDF0 = color;
}
