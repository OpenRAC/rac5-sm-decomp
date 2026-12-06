/* USA FRONTEND.REL:0x00C510, 660-byte C alternative (6 December 2026); no matching credit.
 * Draws a text run left to right, handling colour codes, icons and glyphs.
 * pinned profile, default assembler: 660/660 bytes, 119 differing words.
 * The glyph helper returns a four-byte structure. Retail stores it byte by byte straight into the local; a plain `g = func_00C190(...)` makes this compiler unpack it into a temporary and block-copy it (lwl/lwr), because expand_assignment special-cases a bare call on the right. Writing the call inside a comma expression whose left operand has a side effect, `g = (c = text[i], func_00C190(c, sel));`, stores it directly, as retail does; the same form also fixes the glyph stores in the sibling text routine at 0x00D6F0. The rest follows the accepted FRONTEND_00C338.c idioms.
 * Left: retail reloads three of the four glyph bytes from the stack with lbu where this form reuses registers, which shifts the register allocation of the rest of the loop. Reopen with the source shape that forces those reloads (address-taken locals, block scope, pointer reads and the accepted flags were tried).
 */
struct Col {
    unsigned char a, b, c, d;
};

extern unsigned char D_0002FDF4;
extern unsigned char D_0002FE20;
extern unsigned int D_0002FDF0;
extern unsigned int *D_0002FFDC;
extern unsigned int D_0002FF98[];
extern void *D_0002FDD0[];
extern void *D_0002F9D0[];

extern int func_00C448(void *);
extern struct Col func_00C190(unsigned char idx, unsigned char sel);
extern int func_01F550(unsigned char *p, int *used);
extern void func_00EC10(void *, short, short, short, short, unsigned int);
extern void func_00EA70(void *p, short a, short b, short c, short d,
                        int e, int f, int g, int h, unsigned int color);

void func_00C510(short x, short y, unsigned char *text)
{
    unsigned int i;
    unsigned int len;
    unsigned int color;
    unsigned int n;
    int used;
    unsigned char c;
    int sel;
    int ci;
    struct Col g;

    if (text == 0)
        return;
    if (D_0002FDF4)
        color = D_0002FDF0;
    else
        color = *D_0002FFDC;
    D_0002FDF0 = color;
    i = 0;
    len = func_00C448(text);
    while (i < len) {
        c = text[i];
        if ((c ^ 0x90) == 0) {
            i++;
            if (D_0002FE20) {
                ci = text[i] - 1;
                if ((unsigned char)ci >= 16)
                    color = D_0002FF98[0];
                else
                    color = D_0002FF98[ci];
            }
        } else if ((c ^ 0x95) == 0) {
            n = i + 1;
            used = 0;
            func_00EC10(D_0002F9D0[func_01F550(text + n, &used)], x, y - 16,
                        x + 16, y, 0xFFFFFFFF);
            x += 0x11;
            i = n + used;
        } else {
            sel = c - 0x92;
            if ((unsigned char)(c - 0x92) >= 2)
                sel = 0;
            if (sel)
                i++;
            g = (c = text[i], func_00C190(c, sel));
            func_00EA70(D_0002FDD0[sel], x, y + (signed char)g.d - 15,
                        g.c + x, y + (signed char)g.d, g.a, g.b, g.c + g.a,
                        g.b + (((unsigned char)(text[i] + 0x80) <= 3) + 15),
                        color);
            x += g.c + 1;
        }
        i++;
    }
    D_0002FDF0 = color;
}
