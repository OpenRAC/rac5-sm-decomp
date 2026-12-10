/*
 * USA FRONTEND.REL:0x00B2D0, retained C attempt. 732-byte body, 181/183
 * matching words with gnu-ee-trial and the GNU EE assembler at -O2 -G0. The
 * 72-byte table at 0x1077D0 matches. First difference +0xC8. Reopen when
 * the scheduler can preserve the order of the width and height products
 * without changing the later draw blocks.
 * No matching credit.
 */
/* FRONTEND:0x00B2D0, 732 bytes. Float-positioned variant of the glyph quad drawer: decodes a character code into up to three table-driven cells, emits the quads at scaled float positions, and returns the scaled width. */

extern int func_00AF50(unsigned short code, unsigned char *out);
extern void func_00EA70(void *tex, short x0, short y0, short x1, short y1, int u0, int v0, int u1, int v1, unsigned int color);
extern void *D_0002FDD4;
extern unsigned char D_0002FF20[];
extern unsigned char D_0002FF40[];
extern unsigned char D_0002FF78[];

float func_00B2D0(unsigned short code, unsigned int color, float x, float y, float w, float h)
{
    unsigned char buf[16];
    int n;
    int a0;
    int s0 = 0xFF;
    int s3 = 0xFF;
    float f23, h16;

    n = func_00AF50(code, buf);
    switch (n - 1) {
    case 0:
        a0 = 0;
        break;
    case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
        a0 = (n - 3) & 0xFF;
        s0 = 0;
        break;
    case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17:
        a0 = (n - 11) & 0xFF;
        s0 = 1;
        s3 = 0;
        break;
    default:
        return 0.0f;
    }

    f23 = h + h;
    w *= 16.0f;
    h16 = h * 16.0f;
    y += f23;

    if (a0 != 0xFF) {
        int t = D_0002FF20[buf[0]];
        int t1 = (((t & 1) << 7) + (a0 << 4)) & 0xFF;
        int t2 = (t << 3) & 0xF0;
        func_00EA70(D_0002FDD4, (short)x, (short)((y - h16) + f23), (short)(x + w), (short)y, t1, t2, t1 + 16, t2 + 16, color);
    }

    if (s0 != 0xFF) {
        int t = D_0002FF40[buf[1]];
        int t1 = (((t & 7) << 5) + (s0 << 4)) & 0xFF;
        int t2 = ((((unsigned int)t >> 3) << 4) - 0x60) & 0xFF;
        func_00EA70(D_0002FDD4, (short)x, (short)((y - h16) + f23), (short)(x + w), (short)y, t1, t2, t1 + 16, t2 + 16, color);
    }

    if (s3 != 0xFF) {
        int t = D_0002FF78[buf[2]];
        int t2 = ((t & 0xF0) - 0x30) & 0xFF;
        int t1 = (t & 0xF) << 4;
        func_00EA70(D_0002FDD4, (short)x, (short)((y - h16) + f23), (short)(x + w), (short)y, t1, t2, t1 + 16, t2 + 16, color);
    }

    return w;
}
