/* RAC5 role
 * Symbol: func_095EF8
 * Name: DrawHangulGlyphScaled
 * Kind: descriptive
 * Subsystem: Text / Hangul
 * Confidence: high
 * Behavior: Splits a 16-bit character into up to three glyph codes and draws
 *   one 16 by 16 texture cell for each, all at the same place, scaled by the
 *   two factors. The layout number selects the texture row used for the lead,
 *   vowel and tail cells. Returns the scaled width, or 0 when the character
 *   has no layout.
 * Evidence: func_095B78 is the function that splits a Hangul syllable into
 *   lead, vowel and tail glyph codes, and func_09AB10 draws one window of the
 *   font texture D_0019D394. The tables D_0019D4D0, D_0019D4F0 and D_0019D528
 *   give the cell of each glyph code. The meaning of the layout numbers beyond
 *   the row choice is not established here.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x095EF8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x095EF8 */
extern int func_095B78(unsigned short code, unsigned char *out);
extern void func_09AB10(void *texture, short left, short top, short right, short bottom, unsigned short u0,
                        unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);

extern void *D_0019D394;
extern unsigned char D_0019D4D0[];
extern unsigned char D_0019D4F0[];
extern unsigned char D_0019D528[];

float func_095EF8(unsigned short code, unsigned int color, float x, float y, float scale_x, float scale_y)
{
    unsigned char glyphs[16];
    int layout;
    int lead_row;
    int vowel_row = 0xFF;
    int tail_row = 0xFF;
    float width;
    float height;
    float margin;

    layout = func_095B78(code, glyphs);
    switch (layout) {
    case 1:
        lead_row = 0;
        break;
    case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10:
        lead_row = (layout - 3) & 0xFF;
        vowel_row = 0;
        break;
    case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18:
        lead_row = (layout - 11) & 0xFF;
        vowel_row = 1;
        tail_row = 0;
        break;
    default:
        return 0.0f;
    }

    width = scale_x * 16.0f;
    height = scale_y * 16.0f;
    margin = scale_y * 2.0f;
    y += margin;

    if (lead_row != 0xFF) {
        int cell = D_0019D4D0[glyphs[0]];
        int u = (((cell & 1) << 7) + (lead_row << 4)) & 0xFF;
        int v = (cell << 3) & 0xF0;

        func_09AB10(D_0019D394, x, y - height + margin, x + width, y, u, v, u + 16, v + 16, color);
    }
    if (vowel_row != 0xFF) {
        int cell = D_0019D4F0[glyphs[1]];
        int u = (((cell & 7) << 5) + (vowel_row << 4)) & 0xFF;
        int v = ((((unsigned int)cell >> 3) << 4) - 0x60) & 0xFF;

        func_09AB10(D_0019D394, x, y - height + margin, x + width, y, u, v, u + 16, v + 16, color);
    }
    if (tail_row != 0xFF) {
        int cell = D_0019D528[glyphs[2]];
        int v = ((cell & 0xF0) - 0x30) & 0xFF;
        int u = (cell & 0xF) << 4;

        func_09AB10(D_0019D394, x, y - height + margin, x + width, y, u, v, u + 16, v + 16, color);
    }
    return width;
}
