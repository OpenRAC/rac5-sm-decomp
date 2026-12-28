/* Secondary preset used by sampled particles. */
u32 giant_clank_sampled_preset[6] = {
#include "data_inc/D_L15_0015BE88.inc"
};

/* Secondary preset used by target facing particles. */
u32 giant_clank_facing_preset[6] = {
#include "data_inc/D_L15_0015CB10.inc"
};

/* Initial state selected by sampled particle configuration. */
s32 giant_clank_sampled_states[2] = {0}; /* D_L15_0016FB08 */

/* Callback table assigned to sampled particles. */
u8 giant_clank_sampled_callbacks[40] = {
#include "data_inc/D_L15_0016FB10.inc"
};

/* Callback table for target facing particles. */
u8 giant_clank_facing_callbacks[40] = {
#include "data_inc/D_L15_001701A0.inc"
};
