/* Rotation in degrees converted to radians. */
f32 multiplayer_crank_angle[1] = {
#include "data_inc/D_L16_001A22CC.inc"
};

/* Length of the offset toward or beside the crank. */
f32 multiplayer_crank_distance[1] = {
#include "data_inc/D_L16_001A22D0.inc"
};

/* Divisor for progress and time limit for the state. */
f32 multiplayer_crank_duration[1] = {
#include "data_inc/D_L16_001A22D4.inc"
};

/* Time threshold for the crank camera update. */
u32 multiplayer_crank_camera_time[5] = {
#include "data_inc/D_L16_001A22D8.inc"
};
