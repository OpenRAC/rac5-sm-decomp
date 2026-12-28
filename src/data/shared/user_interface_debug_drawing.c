/* Countdown reloaded between sprite movement steps */
s32 hud_sprite_step_delay[1] = {
#include "data_inc/D_L01_001FC130.inc"
};

/* Index into pairs of sprite movement steps */
s32 hud_sprite_move_index[1] = {0}; /* D_L01_001FC134 */

/* Horizontal position advanced by the movement table */
f32 hud_sprite_test_x[1] = {
#include "data_inc/D_L01_001FC138.inc"
};

/* Vertical position advanced by the movement table */
f32 hud_sprite_test_y[1] = {
#include "data_inc/D_L01_001FC13C.inc"
};

/* Scales both components of the movement step */
f32 hud_sprite_move_scale[1] = {
#include "data_inc/D_L01_001FC140.inc"
};

/* Scales the turn table increment */
f32 hud_sprite_turn_scale[1] = {
#include "data_inc/D_L01_001FC144.inc"
};

/* Accumulated rotation of the test sprite */
f32 hud_sprite_test_angle[1] = {0}; /* D_L01_001FC148 */

/* Byte shifted into different color channels */
u8 hud_sprite_color_component[1] = {0}; /* D_L01_001FC14C */

/* Increment added to the cycling color component */
u8 hud_sprite_color_step[1] = {
#include "data_inc/D_L01_001FC14D.inc"
};
