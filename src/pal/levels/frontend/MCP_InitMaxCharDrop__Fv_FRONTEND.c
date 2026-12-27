/* RAC5 role
 * Symbol: MCP_InitMaxCharDrop__Fv
 * Name: MCP_InitMaxCharDrop
 * Kind: recovered
 * Subsystem: Fonts
 * Confidence: high
 * Behavior: Reads the fourth signed byte of all 256 glyphs of both fonts and keeps the
 *   largest in D_0002FDDC.
 * Evidence: The symbol name and the two loops of 2 fonts and 256 glyphs. The European
 *   glyph record has five bytes.
 * Scope: SCES_550.19, FRONTEND.REL + 0x00C838
 */
struct Col {
    unsigned char a, b, c, d, e;
};
extern struct Col func_00C190(unsigned char idx, unsigned char sel);
extern int D_0002FDDC;

void MCP_InitMaxCharDrop__Fv(void)
{
    unsigned int sel;
    unsigned int idx;
    int v;

    for (sel = 0; sel < 2; sel++) {
        for (idx = 0; idx < 256; idx++) {
            v = (signed char)func_00C190(idx, sel).d;
            D_0002FDDC = D_0002FDDC < v ? v : D_0002FDDC;
        }
    }
}
