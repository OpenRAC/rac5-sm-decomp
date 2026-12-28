/* Identifies the active kind of queued message. */
s32 message_screen_kind[1] = {0}; /* D_L01_0020671C */

/* Text key of the active queued message. */
s32 message_screen_key[1] = {0}; /* D_L01_00206720 */

/* Counts down while the message overlay is drawn. */
s32 message_screen_ticks[1] = {0}; /* D_L01_0020672C */

/* Counts down before the message can advance. */
s32 message_delay[1] = {0}; /* D_L01_00206734 */

/* Set on confirmation and cleared at the start of each message update. */
s32 message_confirm_pressed[1] = {0}; /* D_L01_00206744 */

/* Allows a specific queued message through while busy. */
u8 message_force_display[1] = {0}; /* D_L01_00206748 */

/* Blocks normal messages during options changes. */
u8 message_display_blocked[1] = {0}; /* D_L01_00206749 */

/* Selects the next panel when text exceeds its bounds. */
s32 message_layout_index[1] = {0}; /* D_L01_0020674C */

/* Panel and button handles indexed by message layout. */
MessagePanelLayout message_layouts[6] = {
#include "data_inc/D_L01_00206750.inc"
};
