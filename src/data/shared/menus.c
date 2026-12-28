/* Percentage used to size the selected entry bar */
s32 menu_entry_percentage[1] = {0}; /* D_L01_001FCB54 */

/* First pointer compared with the selected entry */
u32 menu_previous_entry[2] = {
#include "data_inc/D_L01_001FDB5C.inc"
};

/* Values selected by the current options column */
s32 options_column_values[2] = {
#include "data_inc/D_L01_001FE3A0.inc"
};

/* Label identifiers indexed by the display setting */
s32 options_row_labels[5] = {
#include "data_inc/D_L01_001FEAD0.inc"
};

/* Set or cleared according to the selected item kind */
u8 D_L01_001FEAE4[1] = {0}; /* D_L01_001FEAE4 */

/* Item list and current selection used by the input handler */
MenuInputState menu_input_state[1] = {
#include "data_inc/D_L01_001FECC8.inc"
};

/* Caches the active entry to detect selection changes. */
u32 menu_last_marked_entry[3] = {
#include "data_inc/D_L01_00200390.inc"
};

/* Tracks the selection whose title was last refreshed. */
s32 menu_description_selection[3] = {
#include "data_inc/D_L01_002003A0.inc"
};

/* Menu setup writes a command and sets a flag in this block. */
u32 D_L01_00200950[] = {
#include "data_inc/D_L01_00200950.inc"
};

/* Detects changes to the entry displayed by the pause panel. */
u32 pause_panel_last_entry[2] = {
#include "data_inc/D_L01_00200B0C.inc"
};

/* Receives the icon for the first slot. */
SlotMenuItem slot_menu_first_item[1] = {
#include "data_inc/D_L01_00204A88.inc"
};

/* Receives the icon for the second slot. */
SlotMenuItem slot_menu_second_item[1] = {
#include "data_inc/D_L01_00204B70.inc"
};

/* Receives the icon for the third slot. */
SlotMenuItem slot_menu_third_item[1] = {
#include "data_inc/D_L01_00204C58.inc"
};

/* Receives the icon for the fourth slot. */
SlotMenuItem slot_menu_fourth_item[1] = {
#include "data_inc/D_L01_00204D40.inc"
};

/* Pause menu selection reads a word by entry index. */
u32 D_L01_00213180[76] = {
#include "data_inc/D_L01_00213180.inc"
};

/* Formats a localized label and a slot value. */
char slot_menu_value_format[6] = {
#include "data_inc/D_L01_00214700.inc"
};

/* Passed as text to the slot menu formatter. */
char slot_menu_default_text[4] = {
#include "data_inc/D_L01_00214710.inc"
};
