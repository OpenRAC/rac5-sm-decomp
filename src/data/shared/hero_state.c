/* Set at deployment and used as a speed target. */
f32 multiplayer_deploy_speed[1] = {
#include "data_inc/D_L16_001A2120.inc"
};

/* Duration assigned on entry to the jump state. */
f32 multiplayer_jump_duration[1] = {
#include "data_inc/D_L16_001A2264.inc"
};

/* Numerator used to compute the downward pull. */
f32 multiplayer_jump_pull_scale[1] = {
#include "data_inc/D_L16_001A2268.inc"
};

/* Multiplies the computed pull to set gravity. */
f32 multiplayer_jump_gravity_scale[1] = {
#include "data_inc/D_L16_001A226C.inc"
};

/* Used to compute the half interval for the pull. */
f32 multiplayer_jump_time_scale[1] = {
#include "data_inc/D_L16_001A2270.inc"
};

/* Rate passed to the jump animation call. */
f32 multiplayer_jump_playback_rate[1] = {
#include "data_inc/D_L16_001A2274.inc"
};

/* Blend passed to the jump animation call. */
f32 multiplayer_jump_blend[1] = {
#include "data_inc/D_L16_001A2278.inc"
};
