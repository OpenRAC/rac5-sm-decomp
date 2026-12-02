/*
 * USA boot [0x01E67D40, 0x01E67E18).
 * Adapted from src/levels/frontend/FRONTEND_00C190.c for the USA boot.
 * The two symbols designate the font table pointers in g_McpGlobals.
 * The isolated SN link reproduces all 216 bytes with the pinned GNU compiler
 * at -O2 -G0 and Ps2EeAs. Complete boot qualification is pending.
 * Selector values other than 0 and 1 leave both metrics bytes unset in
 * the retail body. Its observed callers supply only these two selectors.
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
