/* The sparkle allocator checks capacity before incrementing the count. */
u32 sparkle_effect_count[1] = {0}; /* D_L01_001F60EC */

/* Setup sets the flag checked by the sparkle effect. */
u8 sparkle_effect_enabled[16] = {
#include "data_inc/D_L01_001F60F4.inc"
};
