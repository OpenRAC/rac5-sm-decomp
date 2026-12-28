/* Horizontal shift from the rectangle center to the requested position. */
s32 prompt_offset_x[1] = {0}; /* D_L01_0020664C */

/* Vertical shift from the rectangle center to the requested position. */
s32 prompt_offset_y[1] = {0}; /* D_L01_00206650 */

/* Selects the layout used to draw the prompt strings. */
s32 prompt_display_mode[1] = {
#include "data_inc/D_L01_00206658.inc"
};

/* Countdown that temporarily hides text while the system is busy. */
s32 prompt_busy_delay[1] = {0}; /* D_L01_00206660 */

/* Address of the first string drawn in the prompt. */
u32 prompt_first_line[1] = {0}; /* D_L01_00206668 */

/* Address of the second string drawn in the prompt. */
u32 prompt_second_line[1] = {0}; /* D_L01_0020666C */

/* Countdown before the prompt begins processing input. */
s32 prompt_start_delay[1] = {0}; /* D_L01_00206674 */

/* Selects the active panel and its text anchors. */
s32 prompt_layout_index[1] = {0}; /* D_L01_00206680 */

/* Panel records indexed to draw the frame and locate text. */
u32 prompt_layouts[] = {
#include "data_inc/D_L01_00206688.inc"
};

/* Formats two fields for the message panel. */
char pal_hud_message_format[5] = {
#include "data_inc/D_PAL_L01_00215E10.inc"
};
