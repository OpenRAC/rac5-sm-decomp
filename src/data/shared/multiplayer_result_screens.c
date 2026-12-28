/* Counts down during result screen updates. */
u32 mp_result_screen_delay[1] = {0}; /* D_L16_001B8398 */

/* The result screen sets the first byte before match statistics are updated. */
u8 mp_result_stats_enabled[12] = {
#include "data_inc/D_L16_001B84E0.inc"
};
