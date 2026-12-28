/* Number formatted beside the counter icon */
s32 counter_panel_value[2] = {0}; /* D_L01_001FC7E0 */

/* Fade state for each counter panel */
HudFadeSlot counter_panel_slots[2] = {
#include "data_inc/D_L01_001FC8B8.inc"
};

/* Decaying scale adjustment for the counter icon */
f32 counter_icon_pulse[2] = {0}; /* D_L01_001FC998 */

/* Formats the capped counter display. */
char counter_limit_format[4] = {
#include "data_inc/D_L01_00212150.inc"
};

/* Formats an indexed counter value. */
char counter_value_format[3] = {
#include "data_inc/D_L01_00212158.inc"
};

/* Formats the count on the counter panel. */
char counter_count_format[4] = {
#include "data_inc/D_L01_00212160.inc"
};
