/* Initialize the linear VRAM allocator and clear its 19 per-type totals. */
extern unsigned int g_vram_state[19];
extern int g_vram_field18;
extern unsigned int g_vram_field1C;
extern void VRAM_InitGraphics__Fv(void);
extern void *memset(void *dst, int value, unsigned int size);

void VRAM_Initialize__Fv(void) {
    memset(g_vram_state, 0, 0x4C);
    g_vram_field18 = 0;
    g_vram_field1C = 0x2D8000;
    VRAM_InitGraphics__Fv();
}
