/* Movement helper takes these with the drone setup. */
f32 kalidon_drone_move_settings[3] = {
#include "data_inc/D_L03_00238FA8.inc"
};

/* Controls the heading update with or without a forward vector. */
f32 kalidon_drone_heading_settings[9] = {
#include "data_inc/D_L03_00238FB4.inc"
};

/* Passed with the goal state to movement helpers. */
f32 kalidon_drone_goal_settings[12] = {
#include "data_inc/D_L03_00238FD8.inc"
};

/* Four bytes passed by value with movement settings. */
u8 kalidon_drone_steps[4] = {
#include "data_inc/D_L03_00239008.inc"
};
