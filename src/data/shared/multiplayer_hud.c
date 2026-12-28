/* Opacity by gauge index. */
s32 mp_gauge_alpha[2] = {0}; /* D_L16_001B8528 */

/* Countdown by gauge index. */
s32 mp_gauge_ticks[2] = {0}; /* D_L16_001B8530 */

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

/* Opacity of the double gauge. */
s32 mp_double_gauge_alpha[1] = {0}; /* D_L16_001B854C */

/* Display opacity by gauge after pulsing or fading. */
s32 mp_fading_gauge_alpha[2] = {0}; /* D_L16_001B8560 */

/* Oscillating opacity copied to each active gauge. */
s32 mp_gauge_pulse_alpha[2] = {0}; /* D_L16_001B8568 */

/* Selects increasing or decreasing opacity for each gauge. */
u8 mp_gauge_pulse_rising[2] = {
#include "data_inc/D_L16_001B8570.inc"
};

u16 D_L16_001B8572[3] = {0}; /* D_L16_001B8572 */

/* Divides the common pulse step for each gauge. */
f32 mp_gauge_pulse_divisor[2] = {0}; /* D_L16_001B8578 */

/* Common numerator of the opacity step. */
f32 mp_gauge_pulse_scale[1] = {
#include "data_inc/D_L16_001B8580.inc"
};

u32 D_L16_001B8584[1] = {0}; /* D_L16_001B8584 */

/* Values formatted beside the gauge icons. */
u32 mp_gauge_values[2] = {0}; /* D_L16_001B8588 */

/* Second colour in each gauge blend. */
u32 mp_double_gauge_end_colours[2] = {
#include "data_inc/D_L16_001CFD28.inc"
};

/* First pair supplies the starting gauge colours. */
u32 mp_double_gauge_start_colours[32] = {
#include "data_inc/D_L16_001CFD30.inc"
};

/* Formats the value beside each gauge. */
char mp_gauge_number_format[3] = {
#include "data_inc/D_L16_001CFDB0.inc"
};
