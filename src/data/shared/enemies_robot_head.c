/* Path parameters passed with the goal and waypoint. */
f32 robot_head_path_settings[3] = {
#include "data_inc/D_L01_00228990.inc"
};

/* Turn parameters passed with the desired direction. */
f32 robot_head_turn_settings[9] = {
#include "data_inc/D_L01_0022899C.inc"
};

/* Speed and turn settings for robot head movement. */
RobotHeadTuning robot_head_move_tuning[1] = {
#include "data_inc/D_L01_002289C0.inc"
};

/* Four bytes passed by value to path movement. */
u8 robot_head_gait[4] = {
#include "data_inc/D_L01_00228A20.inc"
};
