/* RAC5 role
 * Symbol: MCP_InitMaxCharDrop__Fv
 * Name: MCP_InitMaxCharDrop
 * Kind: recovered
 * Subsystem: Fonts
 * Confidence: high
 * Behavior: Reads the fourth signed byte of all 256 glyphs of both fonts and keeps the
 *   largest in D_001AAF1C.
 * Evidence: The symbol name and the two loops of 2 fonts and 256 glyphs. The European
 *   glyph record has five bytes.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x097C90
 */
struct Col {
    unsigned char a, b, c, d, e;
};
extern struct Col func_0974C0(unsigned char idx, unsigned char sel);
extern int D_001AAF1C;

void MCP_InitMaxCharDrop__Fv(void)
{
    unsigned int sel;
    unsigned int idx;
    int v;

    for (sel = 0; sel < 2; sel++) {
        for (idx = 0; idx < 256; idx++) {
            v = (signed char)func_0974C0(idx, sel).d;
            D_001AAF1C = D_001AAF1C < v ? v : D_001AAF1C;
        }
    }
}
