/* RAC5 role
 * Symbol: func_0B0890
 * Name: DrawScaledTextClipped
 * Kind: descriptive
 * Subsystem: Text / Drawing
 * Confidence: high
 * Behavior: Draws a string at a screen position with separate horizontal and
 *   vertical scales and a width limit. It handles the embedded color, icon and
 *   font codes, stops before the glyph that would pass the limit and then
 *   draws the glyph of code 0x89 as an ellipsis; it also stops at x 480. The
 *   final color is stored for the next string.
 * Evidence: Glyph cells come from func_0AFE50, icons from func_138410 with
 *   func_0B3A58, and glyphs go to func_0B3838; the text width from func_0B0188
 *   is compared with the limit. Sibling functions draw the same codes without
 *   a width limit.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0B0890; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0B0890 */
struct Col {
    unsigned char a, b, c, d;
};

extern unsigned char D_00210DB4;
extern unsigned int D_00210DB0;
extern unsigned int *D_00210F8C;
extern unsigned char D_00210DD0;
extern unsigned int D_00210F48[];
extern void *D_00210990[];
extern void *D_00210D90[];

extern int func_0B0108(char *text);
extern int func_0B0188(char *text);
extern int func_138410(unsigned char *text, int *used);
extern struct Col func_0AFE50(unsigned char idx, unsigned char sel);
extern void func_0B3A58(void *tex, short x0, short y0, short x1, short y1, unsigned int color);
extern void func_0B3838(void *tex, short x0, short y0, short x1, short y1, unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);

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

void func_0B0890(short x, short y, unsigned char *text, int limit, float scaleX, float scaleY)
{
    unsigned int color;
    float pen;
    float room;
    float cutoff;
    float width;
    short height;
    short drop;
    unsigned int i;
    unsigned int len;
    unsigned int n;
    unsigned char c;
    int clip;
    int cut;
    int sel;
    int code;
    int bottom;
    int extra;
    int font;
    int dotsFont;
    struct Col dots;
    struct Col g;
    int used;

    if (text == 0) {
        return;
    }
    if (D_00210DB4 != 0) {
        color = D_00210DB0;
    } else {
        color = *D_00210F8C;
    }
    D_00210DB0 = color;
    pen = x;
    len = func_0B0108((char *)text);
    clip = 1;
    height = scaleY * 15.0f;
    dots = (dotsFont = 0, func_0AFE50(0x89, dotsFont));
    room = limit * scaleX;
    cutoff = room * scaleX + pen - dots.c;
    if (!(room < (short)func_0B0188((char *)text) * scaleX)) {
        clip = 0;
    }
    cut = 0;
    i = 0;
    while (i < len) {
        c = text[i];
        if ((c ^ 0x90) == 0) {
            i++;
            if (D_00210DD0 != 0) {
                code = text[i] - 1;
                if ((unsigned char)code >= 0x10) {
                    color = D_00210F48[0];
                } else {
                    color = D_00210F48[code];
                }
            }
        } else {
            if ((c ^ 0x95) == 0) {
                if (cutoff < pen) {
                    cut = 1;
                    break;
                }
                n = i + 1;
                used = 0;
                func_0B3A58(D_00210990[func_138410(text + n, &used)], pen, y - 0x10, x + 0x10, y, 0xFFFFFFFF);
                pen += scaleX * 17.0f;
                i = n + used;
            } else {
                sel = FontOf(c, (unsigned char)(c - 0x92) < 2);
                if (sel) {
                    i++;
                }
                g = (font = sel, func_0AFE50(text[i], font));
                extra = ExtraLine(text[i]);
                drop = (signed char)g.d * scaleY;
                width = g.c * scaleX;
                if (clip && cutoff < pen + width) {
                    cut = 1;
                    break;
                }
                bottom = y + drop;
                func_0B3838(D_00210D90[font], pen, bottom - height, pen + width, bottom, g.a, g.b, g.a + g.c, g.b + 0xF + extra, color);
                pen += width + scaleX;
            }
            if (pen > 480.0f) {
                break;
            }
        }
        i++;
    }
    if (cut) {
        short drop = (signed char)dots.d * scaleY;
        float width = dots.c * scaleX;
        int bottom = y + drop;

        func_0B3838(D_00210D90[dotsFont], pen, bottom - height, pen + width, bottom, dots.a, dots.b, dots.a + dots.c, dots.b + 0xF, color);
    }
    D_00210DB0 = color;
}
