/* Display opacity by gauge after pulsing or fading. */
s32 mp_fading_gauge_alpha[2] = {0}; /* D_L16_001B8560 */

/* Oscillating opacity copied to each active gauge. */
s32 mp_gauge_pulse_alpha[2] = {0}; /* D_L16_001B8568 */

/* Selects increasing or decreasing opacity for each gauge. */
u8 mp_gauge_pulse_rising[2] = {
#include "data_inc/D_L16_001B8570.inc"
};

/* Divides the common pulse step for each gauge. */
f32 mp_gauge_pulse_divisor[2] = {0}; /* D_L16_001B8578 */

/* Common numerator of the opacity step. */
f32 mp_gauge_pulse_scale[1] = {
#include "data_inc/D_L16_001B8580.inc"
};
