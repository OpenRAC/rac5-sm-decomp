/* RAC5 role
 * Symbol: func_088A08
 * Name: DrawHangulGlyph
 * Kind: descriptive
 * Subsystem: Text / Hangul
 * Confidence: high
 * Behavior: Draws one Hangul syllable from up to three partial glyphs at a
 *   text position and returns its width of 16. The syllable is split into its
 *   letters, and a layout number selects the variant of each letter in the
 *   font texture. Returns 0 without drawing when the code is not a Hangul
 *   syllable or has no layout.
 * Evidence: func_0888B8 splits a syllable into lead consonant, vowel and
 *   tail consonant and returns the layout number. func_08D7F0 draws one 16 by
 *   14 rectangle of the font texture D_00150A54, and the three byte tables
 *   hold the cell of each letter.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x088A08, LEVEL_21.REL + 0x088A08; 21
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x088A08 */
extern int func_0888B8(unsigned short code, unsigned char *out);
extern void func_08D7F0(void *p, short a, short b, short c, short d, int z1, int z2, int u, int v, int w);
extern void *D_00150A54;
extern unsigned char D_00150B90[];
extern unsigned char D_00150BB0[];
extern unsigned char D_00150BE8[];

int func_088A08(unsigned short code, short x, short y, unsigned int color)
{
    unsigned char buf[16];
    int n;
    int a0;
    int s2 = 0xFF;
    int s5 = 0xFF;
    short yy = y + 2;

    n = func_0888B8(code, buf);
    switch (n - 1) {
    case 0:
        a0 = 0;
        break;
    case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
        a0 = (n - 3) & 0xFF;
        s2 = 0;
        break;
    case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17:
        a0 = (n - 11) & 0xFF;
        s2 = 1;
        s5 = 0;
        break;
    default:
        return 0;
    }

    if (a0 != 0xFF) {
        int t = D_00150B90[buf[0]];
        int t1 = (((t & 1) << 7) + (a0 << 4)) & 0xFF;
        int t2 = (t << 3) & 0xF0;
        func_08D7F0(D_00150A54, x, yy - 14, x + 16, yy, t1, t2, t1 + 16, t2 + 16, color);
    }

    if (s2 != 0xFF) {
        int t = D_00150BB0[buf[1]];
        int t1 = (((t & 7) << 5) + (s2 << 4)) & 0xFF;
        int t2 = ((((unsigned int)t >> 3) << 4) - 0x60) & 0xFF;
        func_08D7F0(D_00150A54, x, yy - 14, x + 16, yy, t1, t2, t1 + 16, t2 + 16, color);
    }

    if (s5 != 0xFF) {
        int t = D_00150BE8[buf[2]];
        int t2 = ((t & 0xF0) - 0x30) & 0xFF;
        int t1 = (t & 0xF) << 4;
        func_08D7F0(D_00150A54, x, yy - 14, x + 16, yy, t1, t2, t1 + 16, t2 + 16, color);
    }

    return 16;
}
