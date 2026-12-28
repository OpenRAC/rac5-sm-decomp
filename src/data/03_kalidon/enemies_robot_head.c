/* Turn update uses the rates and optional direction. */
f32 kalidon_robot_head_turn_settings[9] = {
#include "data_inc/D_L03_00243D8C.inc"
};

/* Supplied with the robot head goal for movement. */
f32 robot_head_goal_settings[12] = {
#include "data_inc/D_L03_00243DB0.inc"
};

/* Four bytes passed together to the path and goal helpers. */
u8 robot_head_movement_bytes[4] = {
#include "data_inc/D_L03_00243E10.inc"
};
