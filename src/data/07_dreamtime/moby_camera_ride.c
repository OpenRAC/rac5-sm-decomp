/* Handle passed with endpoints and color to draw lines. */
s32 dreamtime_ride_line_handle[1] = {
#include "data_inc/D_L07_0021D0AC.inc"
};

/* Leading float advances the blend and changes sign. */
u32 camera_ride_blend_step[3] = {
#include "data_inc/D_L07_0021D0B0.inc"
};

/* Ride update offsets the position along the local axes. */
AlignedPoint camera_ride_local_offset[1] = {0}; /* D_L07_00239E68 */

/* Ride update supplies these settings with the spring and direction. */
u32 camera_ride_spring_settings[4] = {
#include "data_inc/D_L07_00239E78.inc"
};
