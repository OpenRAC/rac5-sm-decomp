/* USA LEVEL_01.REL:0x0AA460, 816 bytes. Draws fixed-advance glyphs and inline icons with font and color directives.
 * Pinned GCC -O2 -G0 with GNU EE as and SN ld: 804 linked bytes,
 * 165 differing words by position, first differing byte +0x0.
 * Reopen when the next source hypothesis can be tested. Resolve the shared 0ACF28 trailing parameter and the atlas option table across callers before trying a separate glyph-versus-icon scheduling form.
 */

struct Col {
    unsigned char a, b, c, d;
};

extern unsigned int D_001FBDF0;
extern unsigned char D_001FBDF4;
extern unsigned char D_001FBE10;
extern unsigned int *D_001FBFCC;
extern unsigned int D_001FBF88[];
extern int D_001FB9D0[];
extern void *D_001FBDD0[];
extern int func_0A97F8(void *text);
extern int func_132060(unsigned char *text, int *used);
extern struct Col func_0A9540(unsigned char glyph, unsigned char font);
extern void func_0AD148(void *image, short left, short top, short right, short bottom, int color);
extern void func_0ACF28(void *image, short left, short top, short right, short bottom,
                        int u, int v, int u_end, int v_end, int color);

void func_0AA460(short x, short y, unsigned char *text, float advance, float sx, float sy)
{
    unsigned int color, length, i;
    float pen;
    short height;

    if (!text)
        return;
    if (D_001FBDF4)
        color = D_001FBDF0;
    else
        color = *D_001FBFCC;
    D_001FBDF0 = color;
    pen = x;
    length = func_0A97F8(text);
    height = (short)(int)(sy * 15.0f);
    for (i = 0; i < length; i++) {
        if (text[i] == 0x90) {
            i++;
            if (D_001FBE10)
                color = D_001FBF88[(signed char)text[i]];
            continue;
        }
        if (text[i] == 0x95) {
            int used = 0;
            int icon = func_132060(text + ++i, &used);
            pen += advance;
            func_0AD148((void *)D_001FB9D0[icon], x, y - 16, x + 16, y, -1);
            i += used;
        } else {
            unsigned char font = 0;
            unsigned char glyph;
            struct Col metrics;
            float width, left, right;
            int baseline, atlas_height;

            if (text[i] == 0x93) {
                font = 1;
                i++;
            }
            glyph = text[i];
            metrics = func_0A9540(glyph, font);
            atlas_height = (unsigned char)(text[i] + 0x80) <= 3 ? 16 : 15;
            width = metrics.c * sx;
            left = pen + (advance - width) * 0.5f;
            baseline = y + (short)(int)((signed char)metrics.d * sy);
            right = left + width;
            pen += advance;
            func_0ACF28(D_001FBDD0[font], (short)(int)left, baseline - height,
                        (short)(int)right, baseline, metrics.a, metrics.b,
                        metrics.a + metrics.c, metrics.b + atlas_height, color);
        }
        if (480.0f < pen)
            break;
    }
    D_001FBDF0 = color;
}
