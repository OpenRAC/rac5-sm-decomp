/* State entry sets the speed target used during player updates. */
f32 player_state_speed_target[1] = {
#include "data_inc/D_L01_001F45EC.inc"
};

/* The movement animation selector reads speed limits from three ranges. */
MovementAnimationRange player_motion_ranges[3] = {
#include "data_inc/D_L01_001F4638.inc"
};

/* Wading uses the second range for animation playback. */
MovementAnimationRange player_wading_ranges[2] = {
#include "data_inc/D_L01_001F4690.inc"
};

/* Player state changes pass the second range to the animation helper. */
u32 player_state_motion_ranges[] = {
#include "data_inc/D_L01_001F46C8.inc"
};

/* State entry takes horizontal coordinates from the saved object. */
s32 player_position_source[1] = {0}; /* D_L01_001F4728 */

/* Lower argument for the random target height. */
f32 player_height_target_min[1] = {0}; /* D_L01_001F4744 */

/* Upper argument for the random target height. */
f32 player_height_target_max[1] = {
#include "data_inc/D_L01_001F4748.inc"
};

/* Upper bound applied to the angle during player update. */
f32 player_angle_limit[1] = {
#include "data_inc/D_L01_001F474C.inc"
};

/* Lower bound applied to the idle value. */
f32 player_idle_floor[1] = {
#include "data_inc/D_L01_001F4750.inc"
};

/* Scales the computed vertical velocity. */
f32 player_vertical_velocity_scale[1] = {
#include "data_inc/D_L01_001F4758.inc"
};

/* Scales the centered ratio before taking its tangent. */
f32 player_tangent_angle_scale[1] = {
#include "data_inc/D_L01_001F475C.inc"
};

/* Scales the initial advance of the float timer. */
f32 player_float_initial_rate[1] = {
#include "data_inc/D_L01_001F4760.inc"
};

/* Stored alongside the initial advance of the float timer. */
f32 D_L01_001F4764[1] = {
#include "data_inc/D_L01_001F4764.inc"
};

/* Elapsed fraction above which the middle or final rate applies. */
f32 player_float_middle_threshold[1] = {
#include "data_inc/D_L01_001F4768.inc"
};

/* Scales the middle advance of the float timer. */
f32 player_float_middle_rate[1] = {
#include "data_inc/D_L01_001F476C.inc"
};

/* Stored alongside the middle advance of the float timer. */
f32 D_L01_001F4770[1] = {
#include "data_inc/D_L01_001F4770.inc"
};

/* Elapsed fraction above which the final rate applies. */
f32 player_float_final_threshold[1] = {
#include "data_inc/D_L01_001F4774.inc"
};

/* Scales the final advance of the float timer. */
f32 player_float_final_rate[1] = {
#include "data_inc/D_L01_001F4778.inc"
};

/* Stored alongside the final advance of the float timer. */
f32 D_L01_001F477C[1] = {
#include "data_inc/D_L01_001F477C.inc"
};

/* The player copies the leading vector into the beam scale. */
u32 D_L01_0020E3E0[36] = {
#include "data_inc/D_L01_0020E3E0.inc"
};

/* Passed with the body when starting a sparkle effect. */
char player_sparkle_argument[2] = {
#include "data_inc/D_L01_0020F6C8.inc"
};

/* The movement routine selects a speed range from this table. */
PlayerMoveSettings multiplayer_variable_range_moves[1] = {
#include "data_inc/D_L16_001A2170.inc"
};

/* Movement settings used with a fixed animation range. */
PlayerMoveSettings multiplayer_fixed_range_moves[1] = {
#include "data_inc/D_L16_001A21C8.inc"
};

/* First endpoint of the varying target height. */
f32 multiplayer_sink_height_a[1] = {0}; /* D_L16_001A227C */

/* Second endpoint of the varying target height. */
f32 multiplayer_sink_height_b[1] = {
#include "data_inc/D_L16_001A2280.inc"
};

/* Caps the angle in radians before its sign is chosen. */
f32 multiplayer_sink_angle_limit[1] = {
#include "data_inc/D_L16_001A2284.inc"
};

/* Lower bound applied to the speed limit. */
f32 multiplayer_min_speed_limit[1] = {
#include "data_inc/D_L16_001A2288.inc"
};

/* Scales vertical velocity during a flip. */
f32 multiplayer_flip_velocity[1] = {
#include "data_inc/D_L16_001A2290.inc"
};

/* Scales the angle used to compute the flip slope. */
f32 multiplayer_flip_angle[1] = {
#include "data_inc/D_L16_001A2294.inc"
};

/* Rate of the flip timer in the initial phase. */
f32 multiplayer_flip_initial_rate[1] = {
#include "data_inc/D_L16_001A2298.inc"
};

/* Vertical motion multiplier in the initial phase. */
f32 multiplayer_flip_initial_scale[1] = {
#include "data_inc/D_L16_001A229C.inc"
};

/* Progress threshold for the middle phase. */
f32 multiplayer_flip_middle_start[1] = {
#include "data_inc/D_L16_001A22A0.inc"
};

/* Rate of the flip timer in the middle phase. */
f32 multiplayer_flip_middle_rate[1] = {
#include "data_inc/D_L16_001A22A4.inc"
};

/* Vertical motion multiplier in the middle phase. */
f32 multiplayer_flip_middle_scale[1] = {
#include "data_inc/D_L16_001A22A8.inc"
};

/* Progress threshold for the final phase. */
f32 multiplayer_flip_final_start[1] = {
#include "data_inc/D_L16_001A22AC.inc"
};

/* Rate of the flip timer in the final phase. */
f32 multiplayer_flip_final_rate[1] = {
#include "data_inc/D_L16_001A22B0.inc"
};

/* Vertical motion multiplier in the final phase. */
f32 multiplayer_flip_final_scale[1] = {
#include "data_inc/D_L16_001A22B4.inc"
};

/* The first three components are scaled to set the player effect size. */
MatchEffectSize mp_player_effect_size[1] = {
#include "data_inc/D_L16_001C33C0.inc"
};
