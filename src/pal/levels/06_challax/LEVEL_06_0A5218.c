/* RAC5 role
 * Symbol: func_0A5218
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
 * Evidence: func_0A4048 returns the pixel width of a string, func_0A3FC8 its
 *   length, func_0A3D10 the texture cell, width and baseline drop of a
 *   character, func_128730 the icon number, and func_0A76F8 and func_0A7918
 *   draw the textured quads. A null string draws nothing.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0A5AF0
 */

/* LEVEL_06.REL:0x0A5AF0 */
struct Col {
    unsigned char a, b, c, d, e;
};

extern float D_PAL_L06_001E6D28;
extern float D_PAL_L06_001E6D2C;
extern float D_PAL_L06_001E6D30;
extern unsigned char D_001EACF4;
extern unsigned int D_001EACF0;
extern unsigned int *D_001EAECC;
extern unsigned char D_001EAD10;
extern unsigned int D_001EAE88[];
extern void *D_001EA8D0[];
extern void *D_001EACD0[];

extern int func_0A3FC8(char *text);
extern int func_0A4048(char *text);
extern int func_128730(unsigned char *text, int *used);
extern struct Col func_0A3D10(unsigned char idx, unsigned char sel);
extern void func_0A7918(void *tex, short x0, short y0, short x1, short y1, unsigned int color);
extern void func_PAL_L06_0A8400(void *tex, short x0, short y0, short x1, short y1, unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);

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
    D_PAL_L06_001E6D28 = 0.0f;
    if (scaleY < 1.0f && scaleY >= 0.8f) {
        if (font == 0 && ch == 0xC7)
            D_PAL_L06_001E6D28 = 0.0f;
        else
            D_PAL_L06_001E6D28 = D_PAL_L06_001E6D30;
    } else if (scaleY < 0.8f) {
        if (font == 0 && ch == 0xC7)
            D_PAL_L06_001E6D28 = 0.0f;
        else
            D_PAL_L06_001E6D28 = D_PAL_L06_001E6D2C;
    }
}

void func_0A5218(short x, short y, unsigned char *text, float scaleX, float scaleY)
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
    if (D_001EACF4 != 0) {
        color = D_001EACF0;
    } else {
        color = *D_001EAECC;
    }
    D_001EACF0 = color;
    i = 0;
    extent = func_0A4048((char *)text) * scaleX;
    len = func_0A3FC8((char *)text);
    x -= extent >> 1;
    pen = x;
    height = scaleY * 15.0f;
    while (i < len) {
        c = text[i];
        if ((c ^ 0x90) == 0) {
            i++;
            if (D_001EAD10 != 0) {
                code = text[i] - 1;
                if ((unsigned char)code >= 0x10) {
                    color = D_001EAE88[0];
                } else {
                    color = D_001EAE88[code];
                }
            }
        } else {
            if ((c ^ 0x95) == 0) {
                int top = y - 16, right = x + 16;
                n = i + 1;
                used = 0;
                func_0A7918(D_001EA8D0[func_128730(text + n, &used)], pen, top, right, y, 0xFFFFFFFF);
                pen += scaleX * 17.0f;
                i = n + used;
            } else {
                sel = FontOf(c, (unsigned char)(c - 0x92) < 2);
                if (sel) {
                    i++;
                }
                g = (font = sel, func_0A3D10(text[i], font));
                extra = ExtraLine(text[i]);
                drop = (signed char)g.d * scaleY;
                width = g.c * scaleX;
                glyphHeight = height;
                if (scaleY < 1.0f)
                    glyphHeight += (int)((signed char)g.e * scaleY);
                if ((unsigned char)IsExtended(text[i], font))
                    SetAdjustment(text[i], sel, scaleY);
                bottom = y + drop;
                func_PAL_L06_0A8400(D_001EACD0[font], pen, bottom - glyphHeight, pen + width, bottom, g.a, g.b, g.a + g.c, g.b + 0xF + extra, color);
                pen += width + scaleX;
            }
            if (pen > 480.0f) {
                break;
            }
        }
        i++;
    }
    D_001EACF0 = color;
}
