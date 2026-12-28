/* Transformed to locate the muzzle and its turning glow. */
Vec4 blitz_muzzle_offset[1] = {
#include "data_inc/D_L01_002072C0.inc"
};

/* Used for the larger turning glow. */
u32 blitz_glow_outer_descriptor[1] = {
#include "data_inc/D_L01_002072D0.inc"
};

/* Used for the smaller counterrotating glow. */
u32 blitz_glow_inner_descriptor[1] = {
#include "data_inc/D_L01_002072D4.inc"
};

/* Played by the weapon update with a voice handle. */
u32 blitz_gun_sound[1] = {0}; /* D_L01_002072DC */

/* Passed by address when updating the bolt between its endpoints. */
char D_L01_002072F8[2] = {
#include "data_inc/D_L01_002072F8.inc"
};

/* Emitter handles indexed by shot level. */
s32 blitz_puff_emitters[2] = {
#include "data_inc/D_L01_00207340.inc"
};

/* Style selected by shot level for trace and impact puffs. */
BlitzPuffStyle blitz_puff_styles[2] = {
#include "data_inc/D_L01_00207348.inc"
};

/* Table argument supplied when weapons request tracks. */
u32 weapon_track_request_input[8] = {
#include "data_inc/D_L01_0020F588.inc"
};

/* Target search settings passed with the muzzle position. */
u32 blitz_gun_probe[10] = {
#include "data_inc/D_L01_0021D040.inc"
};

/* Weapon level selects the multiplier for the target search range. */
f32 blitz_gun_range_scales[8] = {
#include "data_inc/D_L01_0021D068.inc"
};

/* Color bank for the three muzzle flares. */
BlitzFlashColors blitz_gun_flash_colors[2] = {
#include "data_inc/D_L01_0021D088.inc"
};

/* Starts with a sample passed on Blitz Gun activation. */
u32 D_L01_0021D0A0[34] = {
#include "data_inc/D_L01_0021D0A0.inc"
};

/* Primary shot trace colors by level. */
u32 blitz_primary_trace_colors[2] = {
#include "data_inc/D_L01_0021D1A0.inc"
};

/* Secondary trace colors before alpha masking. */
u32 blitz_secondary_trace_colors[2] = {
#include "data_inc/D_L01_0021D1A8.inc"
};

/* Colors used for the wider shot trace. */
u32 blitz_wide_trace_colors[2] = {
#include "data_inc/D_L01_0021D1B0.inc"
};

/* Flash color at the shot endpoint by level. */
u32 blitz_end_flash_colors[2] = {
#include "data_inc/D_L01_0021D1B8.inc"
};

/* Secondary trace option by shot level. */
s32 blitz_trace_options[2] = {
#include "data_inc/D_L01_0021D1C0.inc"
};

/* Flash options indexed by shot level and flash layer. */
BlitzFlashOptions blitz_flash_options[2] = {
#include "data_inc/D_L01_0021D1C8.inc"
};

/* The leading entries set the shot limit and effect durations. */
u32 D_L01_0021D1E0[32] = {
#include "data_inc/D_L01_0021D1E0.inc"
};
