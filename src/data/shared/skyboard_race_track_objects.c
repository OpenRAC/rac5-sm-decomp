/* Number of vents submitted for visibility testing. */
u8 race_vent_queue_count[1] = {0}; /* D_L22_001664B8 */

/* First byte counts vents whose bounds are in view. */
u8 race_vent_visible_count[] = {
#include "data_inc/D_L22_001664B9.inc"
};

/* Texture offset for the first cone pass. */
RaceTexCoord boost_cone_first_uv_offset[1] = {
#include "data_inc/D_L22_00179068.inc"
};

/* Texture offset for the second cone pass. */
RaceTexBlock boost_cone_second_uv_offset[1] = {
#include "data_inc/D_L22_00179070.inc"
};
