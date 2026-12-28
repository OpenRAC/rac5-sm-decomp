/* The renderer stores the view index for other drawing routines. */
s32 current_view_index[1] = {0}; /* D_L01_001EF418 */

/* Identifier looked up for the countdown label */
s32 hud_countdown_label_id[1] = {0}; /* D_L01_001FC700 */

/* Remaining time split into minutes seconds and hundredths */
f32 hud_countdown_seconds[1] = {
#include "data_inc/D_L01_001FC704.inc"
};

/* Opacity of the countdown display */
s32 hud_countdown_alpha[1] = {0}; /* D_L01_001FC708 */

/* Horizontal origin of the countdown label */
s32 hud_countdown_x[1] = {
#include "data_inc/D_L01_001FC70C.inc"
};

/* Vertical origin of the countdown label */
s32 hud_countdown_y[1] = {
#include "data_inc/D_L01_001FC710.inc"
};

/* Custom countdown label buffer */
char hud_countdown_text[128] = {0}; /* D_L01_001FC718 */

/* First byte selects the custom countdown label */
u8 hud_countdown_custom_label[16] = {
#include "data_inc/D_L01_001FC798.inc"
};

/* Formats the minutes of the countdown. */
char countdown_minutes_format[3] = {
#include "data_inc/D_L01_00212020.inc"
};

/* Measured and drawn after the minutes. */
char countdown_minutes_separator[2] = {
#include "data_inc/D_L01_00212028.inc"
};

/* Formats whole seconds and hundredths. */
char countdown_digits_format[5] = {
#include "data_inc/D_L01_00212030.inc"
};

/* Drawn before the fractional digits. */
char countdown_fraction_separator[2] = {
#include "data_inc/D_L01_00212038.inc"
};

/* Starts with countdown bands holding limits periods and alternating colors. */
u32 D_L01_00212040[44] = {
#include "data_inc/D_L01_00212040.inc"
};
