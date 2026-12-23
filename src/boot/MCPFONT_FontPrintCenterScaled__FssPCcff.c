/* RAC5 role
 * Symbol: MCPFONT_FontPrintCenterScaled__FssPCcff
 * Name: MCPFONT_FontPrintCenterScaled
 * Kind: recovered
 * Subsystem: Memory card screen / Fonts
 * Confidence: high
 * Behavior: Draws a text centered on a column with separate horizontal and
 *   vertical scales. The start column is the center minus half of the scaled
 *   text width. Each glyph is drawn 16 lines high, scaled, and shifted down by
 *   its own offset, and the column moves on by the scaled glyph width plus one
 *   scaled unit. Byte 0x90 reloads the current font color, a byte that selects
 *   a second font page is skipped, and drawing stops past column 480.
 * Evidence: The boot symbol table names this address.
 *   MCPFONT_FontStringPixelLength gives the width, MCPFONT_GetFontPage the
 *   page, func_01E678A0 the glyph record and MCPFONT_DrawTextureSimpleArea
 *   draws it. D_01F61B68 holds one texture per page.
 * Scope: SCUS_976.15, BOOT 0x01E67AE0, one placement
 */

/* USA boot 0x01E67AE0, 604 bytes. */
typedef struct {
    unsigned char field0;
    unsigned char field1;
    unsigned char width;
    unsigned char field3;
} MCPFONT_CharMetrics;

extern unsigned int mcpfont_color;
extern int D_01F61B68[2];
extern int MCPFONT_FontStringPixelLength__FPCc(const char *text);
extern int MCPFONT_FontStringLength__FPCc(const char *text);
extern int MCPFONT_GetFontPage__FUc(unsigned char character);
extern MCPFONT_CharMetrics func_01E678A0(unsigned char character, unsigned char page);
extern void MCPFONT_DrawTextureSimpleArea__FUissssUsUsUsUsUi(
    unsigned int texture, short x0, short y0, short x1, short y1,
    unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);

static inline int IsColorReset(unsigned char character)
{
    return character == 0x90;
}

static inline float DrawGlyph(MCPFONT_CharMetrics glyph, int page, float x, short baseline, short height,
                              float scale_x, float scale_y, unsigned int color)
{
    float advance = glyph.width * scale_x;
    short offset = (signed char)glyph.field3 * scale_y;

    MCPFONT_DrawTextureSimpleArea__FUissssUsUsUsUsUi(D_01F61B68[page], x, baseline + offset - height, x + advance,
                                                     baseline + offset, glyph.field0, glyph.field1,
                                                     glyph.field0 + glyph.width, glyph.field1 + 16, color);
    return advance;
}

void MCPFONT_FontPrintCenterScaled__FssPCcff(short center, short baseline, const char *text,
                                            float scale_x, float scale_y)
{
    unsigned int color;
    unsigned int count;
    unsigned int i;
    short width;
    short height;
    float x;

    if (text == 0)
        return;
    color = mcpfont_color;
    width = MCPFONT_FontStringPixelLength__FPCc(text) * scale_x;
    count = MCPFONT_FontStringLength__FPCc(text);
    x = (short)(center - (width >> 1));
    height = 16.0f * scale_y;

    for (i = 0; i < count; i++) {
        unsigned char character = text[i];

        if (IsColorReset(character)) {
            color = mcpfont_color;
        } else {
            int page = MCPFONT_GetFontPage__FUc(character);

            if (page != 0)
                i++;
            x += DrawGlyph(func_01E678A0(text[i], page), page, x, baseline, height, scale_x, scale_y, color) +
                 scale_x;
            if (x > 480.0f)
                break;
        }
    }
}
