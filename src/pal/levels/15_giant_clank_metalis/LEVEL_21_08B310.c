/* RAC5 role
 * Symbol: func_08B310
 * Name: DrawTextScaledCentered
 * Kind: descriptive
 * Subsystem: Text / Draw
 * Confidence: high
 * Behavior: Draws a string centered on the given screen position, with
 *   separate horizontal and vertical scales. It measures the string, scales
 *   the width and moves the pen left by half of it, then draws from left to
 *   right. Code 0x90 selects a color from a table when color codes are
 *   enabled, code 0x95 draws an embedded 16 by 16 icon, and codes 0x92 and
 *   0x93 choose the font of the next character. Drawing stops when the pen
 *   passes 480 pixels and the current color is stored at the end.
 * Evidence: func_08A140 returns the pixel width of a string, func_08A0C0 its
 *   length, func_089E08 the texture cell, width and baseline drop of a
 *   character, func_0F0F28 the icon number, and func_08D7F0 and func_08DA10
 *   draw the textured quads. A null string draws nothing.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x08BB60
 */

/* LEVEL_21.REL:0x08BB60 */
struct Col {
    unsigned char a, b, c, d, e;
};

extern float D_PAL_L21_0014CC28;
extern float D_PAL_L21_0014CC2C;
extern float D_PAL_L21_0014CC30;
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
extern void func_PAL_L21_08E470(void *tex, short x0, short y0, short x1, short y1, unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);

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
    D_PAL_L21_0014CC28 = 0.0f;
    if (scaleY < 1.0f && scaleY >= 0.8f) {
        if (font == 0 && ch == 0xC7)
            D_PAL_L21_0014CC28 = 0.0f;
        else
            D_PAL_L21_0014CC28 = D_PAL_L21_0014CC30;
    } else if (scaleY < 0.8f) {
        if (font == 0 && ch == 0xC7)
            D_PAL_L21_0014CC28 = 0.0f;
        else
            D_PAL_L21_0014CC28 = D_PAL_L21_0014CC2C;
    }
}

void func_08B310(short x, short y, unsigned char *text, float scaleX, float scaleY)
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
    if (D_00150A74 != 0) {
        color = D_00150A70;
    } else {
        color = *D_00150C4C;
    }
    D_00150A70 = color;
    i = 0;
    extent = func_08A140((char *)text) * scaleX;
    len = func_08A0C0((char *)text);
    x -= extent >> 1;
    pen = x;
    height = scaleY * 15.0f;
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
        } else {
            if ((c ^ 0x95) == 0) {
                int top = y - 16, right = x + 16;
                n = i + 1;
                used = 0;
                func_08DA10(D_00150650[func_0F0F28(text + n, &used)], pen, top, right, y, 0xFFFFFFFF);
                pen += scaleX * 17.0f;
                i = n + used;
            } else {
                sel = FontOf(c, (unsigned char)(c - 0x92) < 2);
                if (sel) {
                    i++;
                }
                g = (font = sel, func_089E08(text[i], font));
                extra = ExtraLine(text[i]);
                drop = (signed char)g.d * scaleY;
                width = g.c * scaleX;
                glyphHeight = height;
                if (scaleY < 1.0f)
                    glyphHeight += (int)((signed char)g.e * scaleY);
                if ((unsigned char)IsExtended(text[i], font))
                    SetAdjustment(text[i], sel, scaleY);
                bottom = y + drop;
                func_PAL_L21_08E470(D_00150A50[font], pen, bottom - glyphHeight, pen + width, bottom, g.a, g.b, g.a + g.c, g.b + 0xF + extra, color);
                pen += width + scaleX;
            }
            if (pen > 480.0f) {
                break;
            }
        }
        i++;
    }
    D_00150A70 = color;
}
