/* Time thresholds indexed by movement step. */
f32 robot_torso_step_times[2] = {
#include "data_inc/D_L01_00228DF0.inc"
};

/* Turn parameters used by the robot torso. */
f32 robot_torso_turn_settings[4] = {
#include "data_inc/D_L01_00228DF8.inc"
};

/* Movement spring shared by path followers. */
MotionSpring D_L01_00228E08[1] = {
#include "data_inc/D_L01_00228E08.inc"
};

/* Settings for turning toward the movement direction. */
f32 robot_torso_direction_settings[9] = {
#include "data_inc/D_L01_00228E14.inc"
};

/* Movement and turn springs followed by speed settings. */
RobotTorsoTuning robot_torso_move_tuning[1] = {
#include "data_inc/D_L01_00228E38.inc"
};

/* Turn parameters passed with the look direction. */
f32 robot_torso_look_settings[4] = {
#include "data_inc/D_L01_00228E68.inc"
};

/* Animation choices for walking, running, stopping and turning. */
RobotGait robot_torso_gait[1] = {
#include "data_inc/D_L01_00228E78.inc"
};
