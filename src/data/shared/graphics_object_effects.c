/* Index of the next effect draw record */
s32 effect_draw_index[1] = {0}; /* D_L01_001F6104 */

/* A higher value resets the effect draw index */
u32 effect_draw_watermark[3] = {
#include "data_inc/D_L01_001F6108.inc"
};
