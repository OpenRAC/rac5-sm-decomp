/* Packed identifier used to draw step markers. */
u32 mp_step_marker_id[1] = {
#include "data_inc/D_L16_001BE00C.inc"
};

/* Factors used with the current step to select marker size. */
f32 mp_step_marker_factors[6] = {
#include "data_inc/D_L16_001D6688.inc"
};

/* Distances along the marker direction. */
f32 mp_step_marker_offsets[6] = {
#include "data_inc/D_L16_001D66A0.inc"
};
