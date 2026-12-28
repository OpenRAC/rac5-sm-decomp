/* Local point transformed to find the debris center. */
LocalPointSlot debris_piece_center[1] = {0}; /* D_L02_00240498 */

/* Spawn key selected for each debris piece. */
s32 debris_piece_keys[4] = {
#include "data_inc/D_L02_002404A8.inc"
};

/* Parameters passed with each debris launch direction. */
u32 debris_piece_launch_settings[6] = {
#include "data_inc/D_L02_002404D0.inc"
};

/* Joint selected to position each debris object. */
s32 debris_piece_joints[34] = {
#include "data_inc/D_L02_002404E8.inc"
};
