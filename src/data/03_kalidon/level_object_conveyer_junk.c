/* First sound in the conveyor set, played through the group voice. */
u32 conveyor_moving_sound[1] = {0}; /* D_L03_0021FB04 */

/* Position supplied for machine sound playback. */
Vec3 conveyor_machine_sound_position[1] = {
#include "data_inc/D_L03_00237890.inc"
};

/* Starts with a machine sound position. */
u32 D_L03_002378A0[34] = {
#include "data_inc/D_L03_002378A0.inc"
};
