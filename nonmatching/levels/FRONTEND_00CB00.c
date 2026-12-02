/* FRONTEND.REL:0x00CB00, pinned / gnu-ee-trial.
 * Linked size is 1220 bytes. Retail size is 1248 bytes. The first differing word is at +0x8.
 * Recover the cutoff and ellipsis loop lifetimes using the neighboring scaled text routines.
 */
struct Col {
    unsigned char a, b, c;
    unsigned char d;
};

struct Texture;

extern unsigned char D_0002FDF4;
extern unsigned char D_0002FE20;
extern unsigned int D_0002FDF0;
extern unsigned int *D_0002FFDC;
extern unsigned int D_0002FF98[];
extern struct Texture *D_0002FDD0[];
extern struct Texture *D_0002F9D0[];

extern int func_00C448(void *text);
extern int func_00C4C8(void *text);
extern struct Col func_00C190(unsigned char code, unsigned char font);
extern int func_01F550(unsigned char *text, int *used);
extern void func_00EC10(void *texture, short x0, short y0, short x1, short y1,
                         int color);
extern void func_00EA70(void *texture, short x0, short y0, short x1, short y1,
                         int u0, int v0, int u1, int v1, int color);

void func_00CB00(short x, short y, unsigned char *text, int width_limit,
                  float scale_x, float scale_y)
{
    unsigned int index = 0;
    unsigned int length;
    unsigned int color;
    float pen_x = x;
    short glyph_height;
    short icon_right = x + 16;
    short icon_top = y - 16;
    struct Col ellipsis;
    float available;
    float cutoff;
    int clip_glyphs;
    int draw_ellipsis = 0;

    if (!text)
        return;

    color = D_0002FDF4 ? D_0002FDF0 : D_0002FFDC[0];
    D_0002FDF0 = color;
    length = func_00C448(text);
    glyph_height = (short)(int)(scale_y * 15.0f);
    ellipsis = func_00C190(0x89, 0);
    available = width_limit * scale_x;
    cutoff = pen_x + available * scale_x - ellipsis.c;
    clip_glyphs = available < (short)func_00C4C8(text) * scale_x;

    while (index < length) {
        unsigned char code = text[index];

        if (code == 0x90) {
            ++index;
            if (D_0002FE20) {
                int color_index = text[index] - 1;
                color = D_0002FF98[(unsigned char)color_index < 16 ? color_index : 0];
            }
        } else if (code == 0x95) {
            int used = 0;
            int icon;

            if (cutoff < pen_x) {
                draw_ellipsis = 1;
                break;
            }
            icon = func_01F550(text + ++index, &used);
            func_00EC10(D_0002F9D0[icon], (short)(int)pen_x, icon_top, icon_right, y, -1);
            pen_x += scale_x * 17.0f;
            index += used;
            if (pen_x > 480.0f)
                break;
        } else {
            struct Col glyph;
            int font = code - 0x92;
            int height;
            float width;
            int bottom;

            if ((unsigned char)font >= 2)
                font = 0;
            if (font)
                ++index;
            glyph = func_00C190(text[index], font);
            height = (unsigned char)(text[index] + 0x80) <= 3 ? 16 : 15;
            width = glyph.c * scale_x;
            bottom = y + (short)(int)((signed char)glyph.d * scale_y);
            if (clip_glyphs && cutoff < pen_x + width) {
                draw_ellipsis = 1;
                break;
            }
            func_00EA70(D_0002FDD0[font], (short)(int)pen_x, bottom - glyph_height,
                        (short)(int)(pen_x + width), bottom, glyph.a, glyph.b,
                        glyph.c + glyph.a, glyph.b + height, color);
            pen_x += width + scale_x;
            if (pen_x > 480.0f)
                break;
        }
        ++index;
    }

    if (draw_ellipsis) {
        float width = ellipsis.c * scale_x;
        int bottom = y + (short)(int)((signed char)ellipsis.d * scale_y);

        func_00EA70(D_0002FDD0[0], (short)(int)pen_x, bottom - glyph_height,
                    (short)(int)(pen_x + width), bottom, ellipsis.a, ellipsis.b,
                    ellipsis.c + ellipsis.a, ellipsis.b + 15, color);
    }
    D_0002FDF0 = color;
}
