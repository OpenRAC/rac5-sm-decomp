/* Second endpoint for the trail end color. */
u32 charge_trail_second_color[1] = {
#include "data_inc/D_L01_00208C70.inc"
};

/* First endpoint for the trail end color. */
u32 charge_trail_first_color[1] = {
#include "data_inc/D_L01_00208C74.inc"
};

/* Packed word patched during effect setup. */
u32 D_L01_00208C7C[1] = {
#include "data_inc/D_L01_00208C7C.inc"
};

/* Sound pointer resolved during rocket setup. */
u32 shock_rocket_sound[1] = {0}; /* D_L01_00208CFC */

/* First packed texture patched for rocket drawing. */
u32 shock_rocket_first_texture[1] = {
#include "data_inc/D_L01_00208D00.inc"
};

/* Second packed texture patched for rocket drawing. */
u32 shock_rocket_second_texture[] = {
#include "data_inc/D_L01_00208D04.inc"
};

/* Search range for nearby chain targets by level. */
f32 shock_rocket_chain_ranges[8] = {
#include "data_inc/D_L01_00226DF0.inc"
};
