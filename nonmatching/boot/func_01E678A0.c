/* USA boot [0x01E678A0, 0x01E67978). Packs four glyph metrics into the return value.
 * The original callers use unsigned width and interpret the last byte as a
 * signed vertical drop when drawing. The page helper yields only 0 or 1.
 * Other page values leave the two table-provided fields unset in retail.
 * The pointers occupy offsets 0x1AC and 0x1B0 of g_McpGlobals. Boot loads them
 * directly; the level counterpart at FRONTEND:0x00C190 uses a holder pointer.
 * The isolated SN link with pinned GNU -O2 -G0 and Ps2EeAs reproduces all
 * 216 bytes. There is no byte difference. Integration needs the two data
 * bindings and review alongside the identical boot body at 0x01E67D40.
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
