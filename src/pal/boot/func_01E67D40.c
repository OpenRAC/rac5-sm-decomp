/* RAC5 role
 * Symbol: func_01E67D40
 * Name: GetGlyphMetrics
 * Kind: descriptive
 * Subsystem: Memory card screen / Fonts
 * Confidence: high
 * Behavior: Returns the texture position and the metrics of a glyph packed in
 *   five bytes. The fifth byte is unset. The column and row come from the
 *   low and high halves of the character. Width and vertical drop come
 *   from the requested font page.
 * Evidence: MCP_InitMaxCharDrop__Fv and MCP_FontStringPixelLength__FPCcUi call
 *   this body. D_01F4A8EC and D_01F4A8F0 hold the two metrics tables. Pages
 *   other than 0 and 1 leave the width and drop unset, as in the original.
 * Scope: SCES_550.19, BOOT 0x01E67AA8, one placement
 */

struct Col {
    unsigned char a, b, c, d, e;
};

extern unsigned char (*D_01F4A8EC)[5];
extern unsigned char (*D_01F4A8F0)[5];

struct Col func_01E67D40(unsigned char idx, unsigned char sel)
{
    struct Col glyph;
    struct Col result;

    glyph.a = idx << 4;
    glyph.b = idx & 0xf0;
    switch (sel) {
    case 0:
        glyph.c = D_01F4A8EC[idx][2];
        glyph.d = D_01F4A8EC[idx][3];
        break;
    case 1:
        glyph.c = D_01F4A8F0[idx][2];
        glyph.d = D_01F4A8F0[idx][3];
        break;
    }
    result = glyph;
    return result;
}
