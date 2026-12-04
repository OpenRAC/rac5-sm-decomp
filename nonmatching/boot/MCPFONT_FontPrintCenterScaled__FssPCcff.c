/* USA boot 0x01E67AE0. Independently recovered scaled font layout and drawing.
 * The gnu-ee-trial isolated SN link emits 608 bytes against 604.
 * The first difference is at entry. The four-byte glyph result passes through
 * a separate aggregate copy. Reopen on a direct return destination with the
 * same glyph-helper ABI and an unchanged packed layout.
 */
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
extern MCPFONT_CharMetrics func_1E678A0(unsigned char character, unsigned char page);
extern void MCPFONT_DrawTextureSimpleArea__FUissssUsUsUsUsUi(
    unsigned int texture, short x0, short y0, short x1, short y1,
    unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);

static inline int is_control_byte(unsigned char character)
{
    return character == 0x90;
}

void MCPFONT_FontPrintCenterScaled__FssPCcff(short center, short baseline, const char *text,
                                            float scale_x, float scale_y)
{
    unsigned int color;
    unsigned int count;
    unsigned int i;
    short scaled_width;
    short height;
    float x;

    if (text == 0)
        return;
    color = mcpfont_color;
    scaled_width = (short)(int)((float)MCPFONT_FontStringPixelLength__FPCc(text) * scale_x);
    count = MCPFONT_FontStringLength__FPCc(text);
    x = (short)(center - (scaled_width >> 1));
    height = (short)(int)(scale_y * 16.0f);

    for (i = 0; i < count; ++i) {
        unsigned char character = text[i];
        int page;
        MCPFONT_CharMetrics glyph;
        float width;
        short bottom;

        if (is_control_byte(character)) {
            color = mcpfont_color;
            continue;
        }
        page = MCPFONT_GetFontPage__FUc(character);
        if (page != 0)
            ++i;
        glyph = func_1E678A0((unsigned char)text[i], (unsigned char)page);
        width = (float)glyph.width * scale_x;
        bottom = baseline + (short)(int)((float)(signed char)glyph.field3 * scale_y);
        MCPFONT_DrawTextureSimpleArea__FUissssUsUsUsUsUi(
            D_01F61B68[page], (short)(int)x, bottom - height, (short)(int)(x + width), bottom,
            glyph.field0, glyph.field1, glyph.field0 + glyph.width, glyph.field1 + 16, color);
        x += width + scale_x;
        if (480.0f < x)
            break;
    }
}
