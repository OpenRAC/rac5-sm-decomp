/* First byte enables waiting for vertical blank on swap. */
u8 vram_wait_for_vblank[4] = {
#include "data_inc/D_FE_0002B17C.inc"
};

/* First word records the blank counter at the previous swap. */
s32 vram_last_vblank[5] = {
#include "data_inc/D_FE_0002B180.inc"
};
