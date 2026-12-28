/* Movement settings passed with the robot torso goal. */
f32 mp_torso_path_settings[9] = {
#include "data_inc/D_L16_001D45C4.inc"
};

/* Settings passed with the robot torso target. */
f32 mp_torso_target_settings[12] = {
#include "data_inc/D_L16_001D45E8.inc"
};

/* First four bytes passed by value to the robot torso target check. */
u32 D_L16_001D4628[32] = {
#include "data_inc/D_L16_001D4628.inc"
};
