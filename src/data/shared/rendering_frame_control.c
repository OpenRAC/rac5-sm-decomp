/* Counter passed to the frame swap and incremented afterwards. */
s32 frame_swap_count[1] = {0}; /* D_L01_001F6840 */

/* Flag updated from the recent frame rates using separate set and clear tests */
u8 frame_rate_hysteresis[1] = {
#include "data_inc/D_L01_001F68BC.inc"
};

/* Selects a slot in the circular frame sample table */
u32 frame_sample_index[1] = {0}; /* D_L01_001F68C0 */

/* First word compared with the latest frame reading before being replaced */
s32 frame_previous_reading[4] = {
#include "data_inc/D_L01_001F68C4.inc"
};
