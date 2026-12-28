/* Saved on the first tap and checked against the double tap window. */
u32 skyboard_last_tap_frame[1] = {0}; /* D_L22_001668B8 */

/* Button mask remembered until a matching second tap. */
s32 skyboard_last_tap_button[1] = {0}; /* D_L22_001668BC */

/* First word advances after each double tap check. */
u32 skyboard_tap_frame[] = {
#include "data_inc/D_L22_001668C0.inc"
};
