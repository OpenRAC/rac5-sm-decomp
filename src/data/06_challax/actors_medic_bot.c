/* Path follower uses these values with the current waypoint. */
f32 medic_bot_path_settings[3] = {
#include "data_inc/D_L06_00212260.inc"
};

/* Forward alignment uses the leading spring settings. */
f32 medic_bot_forward_settings[9] = {
#include "data_inc/D_L06_0021226C.inc"
};

/* Path movement uses these values with the outside flag. */
f32 medic_bot_path_step[3] = {
#include "data_inc/D_L06_00212290.inc"
};

/* Turn toward a point is tested against an alignment threshold. */
f32 medic_bot_point_turn[9] = {
#include "data_inc/D_L06_0021229C.inc"
};

/* Movement result controls the next medic bot action. */
f32 medic_bot_path_move[12] = {
#include "data_inc/D_L06_002122C0.inc"
};

/* Color passed to the medic bot path follower. */
ColorBytes medic_bot_path_color[1] = {
#include "data_inc/D_L06_002122F0.inc"
};

/* Start of the held object handlers selected by class. */
u32 medic_bot_handlers_start[3] = {
#include "data_inc/D_L06_002122F8.inc"
};
