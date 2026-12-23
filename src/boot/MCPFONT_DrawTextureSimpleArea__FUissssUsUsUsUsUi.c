/* RAC5 role
 * Symbol: MCPFONT_DrawTextureSimpleArea__FUissssUsUsUsUsUi
 * Name: MCPFONT_DrawTextureSimpleArea
 * Kind: recovered
 * Subsystem: Memory card screen / Fonts
 * Confidence: high
 * Behavior: Selects the given texture and draws one textured rectangle at
 *   the first corner, with the size given by the difference of the two
 *   corners. The four unsigned texture coordinates are converted to float, the
 *   caller's color is used, and the last argument is always 0xFFFFFF.
 * Evidence: The boot symbol table names this address and its parameter
 *   types. TEXMGR_SetCurrent__FUi selects the texture and
 *   UTIL_DrawTexturedRect__FssssffffUiUi queues the rectangle. No direct call
 *   was reviewed, and the meaning of the constant 0xFFFFFF is not established.
 * Scope: SCUS_976.15, BOOT 0x01E676A8, one placement
 */

/* USA boot 0x01E676A8, 244 bytes. */
extern void TEXMGR_SetCurrent__FUi(unsigned int texture);
extern void UTIL_DrawTexturedRect__FssssffffUiUi(short x, short y, short width, short height,
                                                 float u0, float v0, float u1, float v1,
                                                 unsigned int color, unsigned int mask);

void MCPFONT_DrawTextureSimpleArea__FUissssUsUsUsUsUi(unsigned int texture, short x0, short y0,
                                                      short x1, short y1, unsigned short u0,
                                                      unsigned short v0, unsigned short u1,
                                                      unsigned short v1, unsigned int color)
{
    TEXMGR_SetCurrent__FUi(texture);
    UTIL_DrawTexturedRect__FssssffffUiUi(x0, y0, x1 - x0, y1 - y0, u0, v0, u1, v1, color,
                                         0xFFFFFF);
}
