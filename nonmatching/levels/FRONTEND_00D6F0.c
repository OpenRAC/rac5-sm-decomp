/* FRONTEND.REL:0x00D6F0 draws encoded glyphs from the right edge of a text run. */
typedef struct Col {
    unsigned char a;
    unsigned char b;
    unsigned char c;
    unsigned char d;
} Glyph;

extern unsigned int D_0002FDD0[];
extern unsigned int D_0002FDF0;
extern unsigned char D_0002FDF4;
extern unsigned char D_0002FE20;
extern unsigned int D_0002FF98[];
extern unsigned int *D_0002FFDC;

extern int func_00C448(const unsigned char *);
extern int func_01F550(const unsigned char *, int *);
extern Glyph func_00C190(unsigned char, unsigned char);
extern void func_00EA70(unsigned int, short, short, short, short, unsigned char,
                        unsigned char, int, int, unsigned int);

void func_00D6F0(short x, short y, const unsigned char *text)
{
    unsigned int color;
    int cursor;
    unsigned char style = 0;

    if (text == 0)
        return;
    if (D_0002FDF4 != 0)
        color = D_0002FDF0;
    else {
        color = *D_0002FFDC;
        D_0002FDF0 = color;
    }

    for (cursor = func_00C448(text) - 1; cursor >= 0; cursor--) {
        unsigned char character = text[cursor];
        Glyph glyph;
        int edge;
        short baseline;

        if (cursor > 0) {
            unsigned char prefix = text[cursor - 1];

            if (prefix == 0x90) {
                int color_index = character - 1;

                if (D_0002FE20 != 0)
                    color = (unsigned char)color_index < 16 ? D_0002FF98[color_index] : D_0002FF98[0];
                cursor--;
                continue;
            }
            if (prefix == 0x95) {
                int length = 0;

                func_01F550(text + cursor + 1, &length);
                cursor -= 1 + length;
                continue;
            }
            if ((unsigned char)(prefix + 0x6e) < 2) {
                style = prefix - 0x92;
                cursor--;
            }
        }

        glyph = func_00C190(character, style);
        edge = (unsigned char)(text[cursor] + 0x80) <= 3;
        x = (short)(x - (glyph.c + 1));
        if (x < 0 && x + glyph.c < 0)
            break;
        baseline = (short)(y + (signed char)glyph.d);
        func_00EA70(D_0002FDD0[style], x, (short)(baseline - 15),
                    (short)(x + glyph.c), baseline, glyph.a, glyph.b,
                    glyph.c + glyph.a, glyph.b + edge + 15, color);
    }
    D_0002FDF0 = color;
}

/* USA REL, pinned -O2 -G0. 21 isolated placements.
 * Representative body 588/600 bytes, 143 differing words, first difference +0x0.
 * Remaining work
 * Compare glyph parsing and style dispatch with the retained scaled renderer and confirm
 * palette and glyph table access order.
 */
