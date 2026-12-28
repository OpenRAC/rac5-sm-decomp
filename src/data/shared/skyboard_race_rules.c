/* The race update finishes the run and clears this request. */
s32 skyboard_finish_requested[1] = {0}; /* D_L01_001F48C8 */

/* Message pointer passed to the race dialog. */
u32 race_dialog_text[1] = {0}; /* D_L01_0020124C */

/* Gates the dialog call and is cleared on setup. */
s32 race_dialog_enabled[1] = {0}; /* D_L01_00201254 */

/* The handler sets the leading byte. */
u8 D_L01_00201258[12] = {
#include "data_inc/D_L01_00201258.inc"
};

/* Compared with the run counter before changing the state byte. */
f32 skyboard_run_threshold[1] = {
#include "data_inc/D_L22_001668A8.inc"
};

/* Prevents the lap counter from advancing at the trigger. */
u8 skyboard_lap_increment_disabled[1] = {0}; /* D_L22_001668B4 */

/* Formats the remaining countdown in whole seconds. */
char race_countdown_format[3] = {
#include "data_inc/D_L22_0017B650.inc"
};
