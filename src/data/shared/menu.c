/* Saved float reapplied when leaving the menu */
f32 D_L01_001FCA0C[1] = {
#include "data_inc/D_L01_001FCA0C.inc"
};

/* First player float saved during pause setup */
f32 D_L01_001FCA1C[1] = {0}; /* D_L01_001FCA1C */

/* Second player float saved during pause setup */
f32 D_L01_001FCA20[1] = {0}; /* D_L01_001FCA20 */

/* Selects the aspect restoration path */
u8 D_L01_001FCA8C[1] = {0}; /* D_L01_001FCA8C */

/* Start of storage indexed by player and entry. */
u8 quick_select_entry_storage[16] = {
#include "data_inc/D_L01_002013D8.inc"
};

/* Checked first when the player accepts the options prompt. */
u8 options_primary_pending[1] = {0}; /* D_L01_00204EF4 */

/* Checked when the player accepts with the primary flag clear. */
u8 options_secondary_pending[1] = {0}; /* D_L01_00204EF5 */

/* Input checks the selected entry and updates the result. */
MenuInputState options_input_menu[1] = {
#include "data_inc/D_L01_002051C0.inc"
};

/* Selects the action taken when the pause choice is accepted. */
u8 D_L01_0020526C[1] = {0}; /* D_L01_0020526C */

/* Input checks the current item and updates the result. */
MenuInputState pause_choice_menu[1] = {
#include "data_inc/D_L01_00205538.inc"
};

/* Vertical shift applied to the message rectangle. */
s32 message_offset_y[1] = {0}; /* D_L01_00206728 */

/* Address of the additional string drawn below the message. */
u32 message_secondary_text[1] = {0}; /* D_L01_00206740 */

/* Screen records supply update and draw callbacks and mode entry and exit hooks. */
u32 mp_screen_callbacks[33] = {
#include "data_inc/D_L16_001BA9EC.inc"
};
