/* Offset from the flinger position used to place the player. */
Vec3 bot_flinger_player_offset[1] = {
#include "data_inc/D_L02_00233038.inc"
};

/* Spring for movement components. */
MotionSpring bot_flinger_move_spring[1] = {
#include "data_inc/D_L02_00233048.inc"
};

/* Spring used for horizontal heading. */
MotionSpring bot_flinger_heading_spring[1] = {
#include "data_inc/D_L02_00233058.inc"
};

/* Spring for the clamped vertical heading. */
MotionSpring bot_flinger_vertical_spring[1] = {
#include "data_inc/D_L02_00233078.inc"
};

/* Spring controlling lean while steering. */
MotionSpring bot_flinger_lean_spring[1] = {
#include "data_inc/D_L02_00233098.inc"
};
