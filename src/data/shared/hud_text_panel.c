/* Countdown that closes the message slot on expiry */
s32 message_panel_timer[2] = {0}; /* D_L01_001FC7A8 */

/* Selects intermittent display based on the timer */
u8 message_panel_blink[8] = {0}; /* D_L01_001FC7B0 */

/* Measured text width clamped during panel layout */
u32 message_panel_width[2] = {0}; /* D_L01_001FC828 */

/* Sprite drawn at the left edge of the message panel */
s32 message_panel_left_sprite[2] = {0}; /* D_L01_001FC9C0 */

/* Sprite drawn at the right edge of the message panel */
s32 message_panel_right_sprite[2] = {0}; /* D_L01_001FC9C8 */

/* Frame identifier selected by text width */
s32 message_panel_frame[2] = {0}; /* D_L01_001FC9D0 */

/* Set when the message name changes */
u8 message_panel_refresh[8] = {
#include "data_inc/D_L01_001FC9D8.inc"
};

/* Per slot byte cleared before requesting a message refresh */
u8 D_L01_001FC9E0[8] = {0}; /* D_L01_001FC9E0 */
