/* First argument of the first wave drawing setup call. */
f32 D_L01_00208C84[1] = {
#include "data_inc/D_L01_00208C84.inc"
};

/* Second argument of the first wave drawing setup call. */
f32 D_L01_00208C88[1] = {
#include "data_inc/D_L01_00208C88.inc"
};

/* First argument of the second wave drawing setup call. */
f32 D_L01_00208C8C[1] = {0}; /* D_L01_00208C8C */

/* Leading float passed second to the other wave setup call. */
u32 D_L01_00208C90[2] = {
#include "data_inc/D_L01_00208C90.inc"
};

/* Selects one of five samples before advancing. */
u32 wave_surface_sample_index[4] = {
#include "data_inc/D_L01_00208C98.inc"
};

/* Normal factor selected by the number of neighbours. */
f32 wave_normal_factors[8] = {
#include "data_inc/D_L01_00226A00.inc"
};

/* Tag uploaded to the display list for the wave surface. */
WaveUploadTag wave_surface_tag[1] = {
#include "data_inc/D_L01_00226A20.inc"
};
