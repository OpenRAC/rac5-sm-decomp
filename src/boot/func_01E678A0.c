/* RAC5 role
 * Symbol: func_01E678A0
 * Name: GetGlyphMetrics
 * Kind: descriptive
 * Subsystem: Memory card screen / Fonts
 * Confidence: high
 * Behavior: Returns the texture position and the metrics of a glyph packed in
 *   four bytes. The column and row come from the low and high half of the
 *   character; the width and the vertical drop come from the metrics table of
 *   the requested font page.
 * Evidence: MCPFONT_FontStringPixelLength__FPCcUi and
 *   MCPFONT_FontPrintCenterScaled__FssPCcff call this body. D_01F4A8EC and
 *   D_01F4A8F0 hold the two metrics tables. Pages other than 0 and 1 leave the
 *   last two bytes unset, as in the original.
 * Scope: SCUS_976.15, BOOT 0x01E678A0, one placement
 */

/* USA boot 0x01E678A0, 216 bytes. The same code stands at 0x01E67D40 for the
 * other text routines.
 */
typedef struct {
    unsigned char field0;
    unsigned char field1;
    unsigned char width;
    unsigned char field3;
} MCPFONT_CharMetrics;
typedef char MCPFONT_CharMetrics_size_check[sizeof(MCPFONT_CharMetrics) == 4 ? 1 : -1];

extern unsigned char (*D_01F4A8EC)[4];
extern unsigned char (*D_01F4A8F0)[4];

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
