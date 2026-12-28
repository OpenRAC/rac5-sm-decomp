/* Thresher checks the state of this linked object. */
ResourceSlot thresher_linked_object[1] = {0}; /* D_L08_00252744 */

/* Local position transformed for the linked blade. */
f32 thresher_a_blade_offset[4] = {
#include "data_inc/D_L08_00276CE0.inc"
};

/* Lower corner of the local damage box. */
f32 thresher_a_box_low[4] = {
#include "data_inc/D_L08_00276CF0.inc"
};

/* Start of the upper corner of the local damage box. */
char thresher_a_box_high_start[5] = {
#include "data_inc/D_L08_00276D00.inc"
};
