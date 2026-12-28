/* Opacity by gauge index. */
s32 mp_gauge_alpha[2] = {0}; /* D_L16_001B8528 */

/* Left edge shared by both gauge draws. */
s32 mp_gauge_left[1] = {
#include "data_inc/D_L16_001B8538.inc"
};

/* Right edge shared by both gauge draws. */
s32 mp_gauge_right[1] = {
#include "data_inc/D_L16_001B853C.inc"
};

/* Top edge shared by both gauge draws. */
s32 mp_gauge_top[1] = {
#include "data_inc/D_L16_001B8540.inc"
};

/* Bottom edge shared by both gauge draws. */
s32 mp_gauge_bottom[1] = {
#include "data_inc/D_L16_001B8544.inc"
};

/* Per gauge flags controlling the extra icon. */
u8 mp_gauge_show_icon[4] = {
#include "data_inc/D_L16_001B8548.inc"
};
