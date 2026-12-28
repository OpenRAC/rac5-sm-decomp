/* Animated color used by options and menu pages */
MenuColorBlend menu_primary_blend[1] = {
#include "data_inc/D_L01_001FCA30.inc"
};

/* Start of the menu containing the selected option. */
u32 options_menu[1] = {
#include "data_inc/D_L01_001FE2D8.inc"
};

/* Start of the menu whose selected row controls the mission display. */
u32 mission_menu_header[1] = {
#include "data_inc/D_L01_00204E40.inc"
};

/* Cached pointer used to detect a different mission row. */
u32 mission_menu_last_entry[3] = {
#include "data_inc/D_L01_00204EE8.inc"
};

/* Formats menu text into a buffer. */
char slot_menu_text_format[3] = {
#include "data_inc/D_L01_00214708.inc"
};

/* Formats elapsed seconds as minutes and seconds. */
char mission_time_format[11] = {
#include "data_inc/D_L01_00214718.inc"
};
