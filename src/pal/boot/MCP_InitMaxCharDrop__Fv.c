/* RAC5 role
 * Symbol: MCP_InitMaxCharDrop__Fv
 * Name: MCP_InitMaxCharDrop
 * Kind: recovered
 * Subsystem: Memory card screen / Fonts
 * Confidence: high
 * Behavior: Raises the maximum character drop across both font pages.
 * Evidence: The PAL boot symbol table names this function. It tests
 *   byte three of each glyph as signed against D_01EDDB04.
 * Scope: SCES_550.19, BOOT 0x01E67BB0, one placement
 */

struct Col {
    unsigned char a, b, c, d, e;
};
extern struct Col func_01E67D40(unsigned char idx, unsigned char sel);
extern int D_01EDDB04;

void MCP_InitMaxCharDrop__Fv(void)
{
    unsigned int sel;
    unsigned int idx;
    int v;

    for (sel = 0; sel < 2; sel++) {
        for (idx = 0; idx < 256; idx++) {
            v = (signed char)func_01E67D40(idx, sel).d;
            D_01EDDB04 = D_01EDDB04 < v ? v : D_01EDDB04;
        }
    }
}
