/* RAC5 role
 * Symbol: MCP_FontStringPixelLength__FPCcUi
 * Name: MCP_FontStringPixelLength
 * Kind: recovered
 * Subsystem: Memory card screen / Fonts
 * Confidence: high
 * Behavior: Accumulates glyph widths plus one per glyph in a 16-bit total.
 *   Skips control pairs and consumes a second byte on a nonzero page.
 * Evidence: The PAL boot symbol table names this function. The page
 *   helper selects the page and the glyph helper returns width in byte two.
 * Scope: SCES_550.19, BOOT 0x01E67D20, one placement
 */

struct Col {
    unsigned char a, b, c, d, e;
};

extern int MCP_GetFontPage__FUc(unsigned char);
extern struct Col func_01E67D40(unsigned char, unsigned char);

int MCP_FontStringPixelLength__FPCcUi(const char *text, unsigned int count) {
    unsigned int width;
    unsigned int i;
    int page;

    if (text == 0)
        return 0;
    for (i = 0, width = 0; i < count; ++i) {
        if (text[i] == (char)0x90) {
            ++i;
            continue;
        }
        ++width;
        page = MCP_GetFontPage__FUc((unsigned char)text[i]);
        /* FAKEMATCH: Keep width in s0 across both calls. GCC otherwise swaps it with the index. */
        __asm__ __volatile__("" : "+r"(width));
        if (page != 0)
            ++i;
        width = (unsigned short)(width + func_01E67D40((unsigned char)text[i], (unsigned char)page).c);
    }
    return width;
}
