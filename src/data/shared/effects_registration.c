/* First packed key for the initial burst pair. */
u32 mutant_cow_first_key[1] = {
#include "data_inc/D_L01_002087AC.inc"
};

/* Second packed key for the initial burst pair. */
u32 mutant_cow_second_key[1] = {
#include "data_inc/D_L01_002087B0.inc"
};

/* First registered group passed to burst emission. */
s32 mutant_cow_first_group[1] = {
#include "data_inc/D_L01_002087B4.inc"
};

/* Second registered group passed to burst emission. */
s32 mutant_cow_second_group[1] = {
#include "data_inc/D_L01_002087B8.inc"
};

/* Effect handle used with position and forward direction. */
s32 mutant_cow_direction_handle[1] = {
#include "data_inc/D_L01_002087BC.inc"
};

/* Start and range limits for the first mutant cow curve. */
GradientLimits mutant_cow_decal_limits[1] = {
#include "data_inc/D_L01_00208830.inc"
};

/* First packed key for the alternate burst pair. */
u32 mutant_cow_alt_first_key[1] = {
#include "data_inc/D_L01_00208854.inc"
};

/* Second packed key for the alternate burst pair. */
u32 mutant_cow_alt_second_key[1] = {
#include "data_inc/D_L01_00208858.inc"
};

/* First group of the alternate burst pair. */
s32 mutant_cow_alt_first_group[1] = {
#include "data_inc/D_L01_0020885C.inc"
};

/* Second group of the alternate burst pair. */
s32 mutant_cow_alt_second_group[1] = {
#include "data_inc/D_L01_00208860.inc"
};

/* Alternate handle used with position and direction. */
s32 mutant_cow_alt_direction_handle[1] = {
#include "data_inc/D_L01_00208864.inc"
};

/* Start and range limits for the alternate mutant cow curve. */
GradientLimits mutant_cow_alt_decal_limits[1] = {
#include "data_inc/D_L01_002088D8.inc"
};

/* The range helper squares the first two floats and stores the scaled difference. */
u32 mutant_cow_decal_range[5] = {
#include "data_inc/D_L01_00209280.inc"
};

/* Registered handle passed with both effect settings. */
s32 D_L01_0020929C[1] = {
#include "data_inc/D_L01_0020929C.inc"
};

/* Registered handle copied into the effect tail. */
s32 D_L01_002092A4[1] = {
#include "data_inc/D_L01_002092A4.inc"
};

/* Start and range limits for the shared emission curve. */
GradientLimits shared_decal_limits[1] = {
#include "data_inc/D_L01_002093D8.inc"
};

/* Start and range limits for the alternate emission curve. */
GradientLimits alternate_decal_limits[1] = {
#include "data_inc/D_L01_002093F8.inc"
};

/* Setup inserts a texture number into the first key of the effect pair. */
u32 mutant_cow_first_particle_key[1] = {
#include "data_inc/D_L03_0022175C.inc"
};

/* Setup inserts a texture number into the second key of the effect pair. */
u32 mutant_cow_second_particle_key[1] = {
#include "data_inc/D_L03_00221760.inc"
};
