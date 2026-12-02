/* USA SCUS_976.15, 0x01E66C50, 100-byte body.
 * Sets the transition graphics state once and establishes the default VRAM
 * offset and viewport.
 */
extern unsigned char D_01EDDAAC;
extern void SYSTEM_InitGraphicsMCP__Fi(int);
extern void VRAM_SetOffset__Fii(int, int);
extern void VRAM_SetViewport__Fiiii(int, int, int, int);

void func_01E66C50(int init_graphics)
{
    if (D_01EDDAAC)
        return;
    if (init_graphics)
        SYSTEM_InitGraphicsMCP__Fi(0);
    D_01EDDAAC = 1;
    VRAM_SetOffset__Fii(0x700, 0x730);
    VRAM_SetViewport__Fiiii(0x800, 0x800, 0x200, 0x1a0);
}
