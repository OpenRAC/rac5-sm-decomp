/* Level number copied into game state after the transition. */
s32 pending_level_number[1] = {
#include "data_inc/D_L01_001EF3F8.inc"
};

/* Tracks the fade and delay before changing levels. */
u32 level_exit_phase[1] = {0}; /* D_L01_001EF400 */

/* First word counts down after the exit fade. */
u8 level_exit_delay[] = {
#include "data_inc/D_L01_001EF404.inc"
};
