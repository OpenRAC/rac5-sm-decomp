/* Turning parameters used with the target position. */
f32 mp_robot_head_turn_settings[9] = {
#include "data_inc/D_L16_001D769C.inc"
};

/* Passed with the robot head target and animations. */
u32 mp_robot_head_target_settings[16] = {
#include "data_inc/D_L16_001D76C0.inc"
};

/* First four bytes copied as animation settings for the target check. */
u32 D_L16_001D7720[34] = {
#include "data_inc/D_L16_001D7720.inc"
};
