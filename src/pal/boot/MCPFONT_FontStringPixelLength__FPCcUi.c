/* RAC5 role
 * Symbol: MCPFONT_FontStringPixelLength__FPCcUi
 * Name: MCPFONT_FontStringPixelLength
 * Kind: recovered
 * Subsystem: Memory card screen / Fonts
 * Confidence: high
 * Behavior: Accumulates glyph widths plus one per glyph in a 16-bit total.
 *   Skips control pairs and consumes a second byte on a nonzero page.
 * Evidence: The PAL boot symbol table names this function. The page
 *   helper selects the page and the glyph helper returns width in byte two.
 * Scope: SCES_550.19, BOOT 0x01E67710, one placement
 */

typedef struct {
    unsigned char field0;
    unsigned char field1;
    unsigned char width;
    unsigned char field3;
    unsigned char field4;
} MCPFONT_CharMetrics;
typedef char MCPFONT_CharMetrics_size_check[sizeof(MCPFONT_CharMetrics) == 5 ? 1 : -1];

extern int MCPFONT_GetFontPage__FUc(unsigned char character);
extern MCPFONT_CharMetrics func_1E678A0(unsigned char character, unsigned char page);

static inline int mcpfont_is_control_byte(unsigned char character) {
    return character == 0x90;
}

int MCPFONT_FontStringPixelLength__FPCcUi(const char *text, unsigned int length) {
    unsigned int i;
    unsigned short width;

    if (text == 0)
        return 0;
    for (i = 0, width = 0; i < length; ++i) {
        unsigned char character = text[i];
        int page;
        unsigned int glyph_width;

        if (mcpfont_is_control_byte(character)) {
            ++i;
            continue;
        }
        glyph_width = width + 1;
        page = MCPFONT_GetFontPage__FUc(character);
        if (page != 0)
            ++i;
        width = (unsigned short)(glyph_width + func_1E678A0((unsigned char)text[i], (unsigned char)page).width);
    }
    return width;
}
