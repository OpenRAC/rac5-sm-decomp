/* Passed to the path routine at the start of a phase. */
f32 nanobot_path_settings[12] = {
#include "data_inc/D_L09_0020D7E0.inc"
};

/* Used to move the bot in the alternate phase branch. */
f32 nanobot_motion_settings[12] = {
#include "data_inc/D_L09_0020D810.inc"
};

/* Supplies the follower transform setup and precedes its count. */
u32 nanobot_follower_config[11] = {
#include "data_inc/D_L09_0020D850.inc"
};
