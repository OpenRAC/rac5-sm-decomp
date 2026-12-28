/* Controls the fade of the kill message. */
s32 mp_kill_message_ticks[1] = {0}; /* D_L16_001B84D8 */

/* Packed into the high byte of the message colour. */
s32 mp_kill_message_alpha[1] = {0}; /* D_L16_001B84DC */

/* Countdown by gauge index. */
s32 mp_gauge_ticks[2] = {0}; /* D_L16_001B8530 */

/* Caption icons shared by two screens. */
MatchIconList D_L16_001B92D8[1] = {
#include "data_inc/D_L16_001B92D8.inc"
};

/* Options menu entry pointer and count passed to the button handler. */
MatchMenuCursor mp_options_menu_cursor[1] = {
#include "data_inc/D_L16_001BD3F8.inc"
};

/* First word selects the action performed by the menu buttons. */
u32 mp_options_selection[5] = {
#include "data_inc/D_L16_001BD400.inc"
};

/* First word receives the current menu colour. */
s32 mp_options_menu_colour[35] = {
#include "data_inc/D_L16_001BD414.inc"
};

/* First counter wraps when it reaches the animation threshold. */
u16 D_L16_001BD4A0[6] = {
#include "data_inc/D_L16_001BD4A0.inc"
};
