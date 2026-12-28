/* Scales player reach and shot speed. */
f32 blaster_reach_scale[1] = {
#include "data_inc/D_L01_0020720C.inc"
};

/* Subtracted from reach for candidate searches. */
f32 blaster_reach_margin[1] = {
#include "data_inc/D_L01_00207210.inc"
};

/* Played at the shot position when available. */
u32 blaster_shot_sound[1] = {0}; /* D_L01_00207214 */

/* Target search settings indexed by blaster level. */
BlasterAim blaster_aim_settings[2] = {
#include "data_inc/D_L01_0021CAC0.inc"
};
