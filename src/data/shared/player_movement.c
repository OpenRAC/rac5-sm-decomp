/* First field gives the frame duration used for movement and timers. */
FrameStep frame_step_seconds[1] = {
#include "data_inc/D_L01_001EF29C.inc"
};

/* Address of player settings and progress including subtitles and sound volume. */
u32 player_settings_address[1] = {0}; /* D_L01_001F3FAC */

/* First word counts frames and supplies timing for effects. */
u32 game_frame_counter[] = {
#include "data_inc/D_L01_001F3FB8.inc"
};

/* Effect handle passed with the cone during a path ride. */
u32 path_ride_cone_handle[1] = {
#include "data_inc/D_L01_001F47BC.inc"
};

/* Effect handle used for the narrower angular interval. */
u32 D_L01_001F47CC[1] = {
#include "data_inc/D_L01_001F47CC.inc"
};

/* Effect handle used for the wider angular interval. */
u32 D_L01_001F47D0[1] = {
#include "data_inc/D_L01_001F47D0.inc"
};

/* Ground movement takes the target speed and animation limits from this pair of ranges. */
MovementAnimationRange ground_motion_ranges[2] = {
#include "data_inc/D_L01_001F47E8.inc"
};

/* Assigned to the ground movement speed target. */
f32 ground_speed_target[1] = {
#include "data_inc/D_L01_0020DE54.inc"
};

/* Compared with water height minus the probe height. */
f32 hover_water_height_threshold[1] = {
#include "data_inc/D_L01_0020DE58.inc"
};

/* Movement ranges and animation frames used on the ground. */
GroundMoveRange multiplayer_ground_ranges[2] = {
#include "data_inc/D_L16_001A2308.inc"
};

/* Assigned to the requested ground speed. */
f32 mp_ground_target_speed[1] = {
#include "data_inc/D_L16_001C2E34.inc"
};
