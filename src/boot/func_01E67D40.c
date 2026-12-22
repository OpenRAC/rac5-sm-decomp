/* RAC5 role
 * Symbol: func_01E67D40
 * Name: GetGlyphMetrics
 * Kind: descriptive
 * Subsystem: Memory card screen / Fonts
 * Confidence: high
 * Behavior: Returns the texture position and the metrics of a glyph packed in
 *   four bytes. The column and row come from the low and high half of the
 *   character; the width and the vertical drop come from the metrics table of
 *   the requested font page.
 * Evidence: MCP_InitMaxCharDrop__Fv and MCP_FontStringPixelLength__FPCcUi call
 *   this body. D_01F4A8EC and D_01F4A8F0 hold the two metrics tables. Pages
 *   other than 0 and 1 leave the last two bytes unset, as in the original.
 * Scope: SCUS_976.15, BOOT 0x01E67D40, one placement
 */

/* USA boot 0x01E67D40, 216 bytes. Adapted from the accepted
 * src/levels/frontend/FRONTEND_00C190.c.
 */
struct Col {
    unsigned char a, b, c, d;
};

extern unsigned char (*D_01F4A8EC)[4];
extern unsigned char (*D_01F4A8F0)[4];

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
