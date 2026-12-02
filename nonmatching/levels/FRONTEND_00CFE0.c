/* FRONTEND.REL:0x00CFE0, pinned / gnu-ee-trial.
 * Linked size is 704 bytes. Retail size is 692 bytes. The first differing word is at +0x0.
 * Recover width truncation and the centered pen position before comparing the shared loop.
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

void func_00CFE0(short x, short y, unsigned char *text)
{
    unsigned int index = 0;
    unsigned int length;
    unsigned int color;
    short icon_top = y - 16;

    if (!text)
        return;

    color = D_0002FDF4 ? D_0002FDF0 : D_0002FFDC[0];
    D_0002FDF0 = color;
    x -= (short)func_00C4C8(text) >> 1;
    length = func_00C448(text);
    if (!length)
        return;

    do {
        unsigned char code = text[index];

        if (code == 0x90) {
            ++index;
            if (D_0002FE20) {
                int color_index = text[index] - 1;
                if ((unsigned char)color_index < 16)
                    color = D_0002FF98[color_index];
                else
                    color = D_0002FF98[0];
            }
        } else if (code == 0x95) {
            int used = 0;
            int icon = func_01F550(text + ++index, &used);

            func_00EC10(D_0002F9D0[icon], x, icon_top, x + 16, y, -1);
            x += 17;
            index += used;
        } else {
            struct Col glyph;
            int font = code - 0x92;
            int height;

            if ((unsigned char)font >= 2)
                font = 0;
            if (font)
                ++index;
            glyph = func_00C190(text[index], font);
            height = (unsigned char)(text[index] + 0x80) <= 3 ? 16 : 15;
            func_00EA70(D_0002FDD0[font], x, y + (signed char)glyph.d - 15,
                        x + glyph.c, y + (signed char)glyph.d, glyph.a, glyph.b,
                        glyph.c + glyph.a, glyph.b + height, color);
            x += glyph.c + 1;
        }
    } while (++index < length);

    D_0002FDF0 = color;
}
