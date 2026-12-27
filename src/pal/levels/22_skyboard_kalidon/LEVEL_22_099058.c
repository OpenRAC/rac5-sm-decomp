/* RAC5 role
 * Symbol: func_099058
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
 * Evidence: func_097E88 returns the pixel width of a string, func_097E08 its
 *   length, func_097B50 the texture cell, width and baseline drop of a
 *   character, func_109530 the icon number, and func_09B538 and func_09B758
 *   draw the textured quads. A null string draws nothing.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0998D0
 */

/* LEVEL_22.REL:0x0998D0 */
struct Col {
    unsigned char a, b, c, d, e;
};

extern float D_PAL_L22_00156EA8;
extern float D_PAL_L22_00156EAC;
extern float D_PAL_L22_00156EB0;
extern unsigned char D_0015B174;
extern unsigned int D_0015B170;
extern unsigned int *D_0015B34C;
extern unsigned char D_0015B190;
extern unsigned int D_0015B308[];
extern void *D_0015AD50[];
extern void *D_0015B150[];

extern int func_097E08(char *text);
extern int func_097E88(char *text);
extern int func_109530(unsigned char *text, int *used);
extern struct Col func_097B50(unsigned char idx, unsigned char sel);
extern void func_09B758(void *tex, short x0, short y0, short x1, short y1, unsigned int color);
extern void func_PAL_L22_09C1E0(void *tex, short x0, short y0, short x1, short y1, unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);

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
    D_PAL_L22_00156EA8 = 0.0f;
    if (scaleY < 1.0f && scaleY >= 0.8f) {
        if (font == 0 && ch == 0xC7)
            D_PAL_L22_00156EA8 = 0.0f;
        else
            D_PAL_L22_00156EA8 = D_PAL_L22_00156EB0;
    } else if (scaleY < 0.8f) {
        if (font == 0 && ch == 0xC7)
            D_PAL_L22_00156EA8 = 0.0f;
        else
            D_PAL_L22_00156EA8 = D_PAL_L22_00156EAC;
    }
}

void func_099058(short x, short y, unsigned char *text, float scaleX, float scaleY)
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
    if (D_0015B174 != 0) {
        color = D_0015B170;
    } else {
        color = *D_0015B34C;
    }
    D_0015B170 = color;
    i = 0;
    extent = func_097E88((char *)text) * scaleX;
    len = func_097E08((char *)text);
    x -= extent >> 1;
    pen = x;
    height = scaleY * 15.0f;
    while (i < len) {
        c = text[i];
        if ((c ^ 0x90) == 0) {
            i++;
            if (D_0015B190 != 0) {
                code = text[i] - 1;
                if ((unsigned char)code >= 0x10) {
                    color = D_0015B308[0];
                } else {
                    color = D_0015B308[code];
                }
            }
        } else {
            if ((c ^ 0x95) == 0) {
                int top = y - 16, right = x + 16;
                n = i + 1;
                used = 0;
                func_09B758(D_0015AD50[func_109530(text + n, &used)], pen, top, right, y, 0xFFFFFFFF);
                pen += scaleX * 17.0f;
                i = n + used;
            } else {
                sel = FontOf(c, (unsigned char)(c - 0x92) < 2);
                if (sel) {
                    i++;
                }
                g = (font = sel, func_097B50(text[i], font));
                extra = ExtraLine(text[i]);
                drop = (signed char)g.d * scaleY;
                width = g.c * scaleX;
                glyphHeight = height;
                if (scaleY < 1.0f)
                    glyphHeight += (int)((signed char)g.e * scaleY);
                if ((unsigned char)IsExtended(text[i], font))
                    SetAdjustment(text[i], sel, scaleY);
                bottom = y + drop;
                func_PAL_L22_09C1E0(D_0015B150[font], pen, bottom - glyphHeight, pen + width, bottom, g.a, g.b, g.a + g.c, g.b + 0xF + extra, color);
                pen += width + scaleX;
            }
            if (pen > 480.0f) {
                break;
            }
        }
        i++;
    }
    D_0015B170 = color;
}
