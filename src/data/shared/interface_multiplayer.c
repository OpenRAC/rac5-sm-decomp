/* Opacity for each score box. */
s32 mp_score_box_alpha[2] = {0}; /* D_L16_001BD4C8 */

/* Value formatted in the first score box. */
u32 mp_first_box_score[1] = {0}; /* D_L16_001BD4D0 */

/* First word supplies the second score box. */
u32 mp_second_box_score[] = {
#include "data_inc/D_L16_001BD4D4.inc"
};

/* Shared number format for both score boxes. */
char mp_score_box_format[5] = {
#include "data_inc/D_L16_001D03E8.inc"
};

/* Left edge of each score box. */
s32 mp_score_box_left[2] = {
#include "data_inc/D_L16_001D03F0.inc"
};

/* Right edge of each score box. */
s32 mp_score_box_right[2] = {
#include "data_inc/D_L16_001D03F8.inc"
};

/* Top edge of each score box. */
s32 mp_score_box_top[2] = {
#include "data_inc/D_L16_001D0400.inc"
};

/* Bottom edge of each score box. */
s32 mp_score_box_bottom[2] = {
#include "data_inc/D_L16_001D0408.inc"
};

/* Base colours combined with the current opacity. */
s32 mp_score_box_colours[2] = {
#include "data_inc/D_L16_001D0410.inc"
};

/* Horizontal position for each score. */
s32 mp_score_text_x[2] = {
#include "data_inc/D_L16_001D0418.inc"
};

/* First pair supplies the vertical positions for both scores. */
s32 mp_score_text_y[32] = {
#include "data_inc/D_L16_001D0420.inc"
};
