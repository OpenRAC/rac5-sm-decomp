/* Image handle used to draw the scope background */
u32 scope_overlay_image[1] = {
#include "data_inc/D_L01_001FC6C4.inc"
};

/* Image handle drawn repeatedly along the scope edge */
u32 scope_tick_image[1] = {
#include "data_inc/D_L01_001FC6C8.inc"
};

/* Per player countdown used by the fade update */
s32 scope_fade_timer[2] = {0}; /* D_L01_001FC6D0 */

/* Per player opacity packed into the high color byte */
s32 scope_alpha[2] = {0}; /* D_L01_001FC6D8 */

/* Fraction determining the number of scope marks */
f32 scope_fill[2] = {0}; /* D_L01_001FC6E0 */

/* Base color combined with opacity for the crosshair */
s32 scope_cross_color[5] = {
#include "data_inc/D_L01_001FC6E8.inc"
};
