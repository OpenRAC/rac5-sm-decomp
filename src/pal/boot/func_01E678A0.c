/* RAC5 role
 * Symbol: func_01E678A0
 * Name: GetGlyphMetrics
 * Kind: descriptive
 * Subsystem: Memory card screen / Fonts
 * Confidence: high
 * Behavior: Returns the texture position and the metrics of a glyph packed in
 *   five bytes. The fifth byte is unset. The column and row come from the
 *   low and high halves of the character. Width and vertical drop come
 *   from the requested font page.
 * Evidence: MCPFONT_FontStringPixelLength__FPCcUi and
 *   MCPFONT_FontPrintCenterScaled__FssPCcff call this body. D_01F4A8EC and
 *   D_01F4A8F0 hold the two metrics tables. Pages other than 0 and 1 leave the
 *   width and drop unset, as in the original.
 * Scope: SCES_550.19, BOOT 0x01E675C8, one placement
 */

typedef struct {
    unsigned char field0;
    unsigned char field1;
    unsigned char width;
    unsigned char field3;
    unsigned char field4;
} MCPFONT_CharMetrics;
typedef char MCPFONT_CharMetrics_size_check[sizeof(MCPFONT_CharMetrics) == 5 ? 1 : -1];

extern unsigned char (*D_01F4A8EC)[5];
extern unsigned char (*D_01F4A8F0)[5];

MCPFONT_CharMetrics func_01E678A0(unsigned char character, unsigned char page)
{
    MCPFONT_CharMetrics result;

    result.field0 = character << 4;
    result.field1 = character & 0xf0;
    switch (page) {
    case 0:
        result.width = D_01F4A8EC[character][2];
        result.field3 = D_01F4A8EC[character][3];
        break;
    case 1:
        result.width = D_01F4A8F0[character][2];
        result.field3 = D_01F4A8F0[character][3];
        break;
    }
    {
        MCPFONT_CharMetrics copy = result;
        return copy;
    }
}
