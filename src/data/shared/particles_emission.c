/* Leading kind byte of the source passed to beam setup. */
char D_L01_00207690[2] = {
#include "data_inc/D_L01_00207690.inc"
};

/* Particle creation reads the leading handle. */
s32 D_L01_00209668[] = {
#include "data_inc/D_L01_00209668.inc"
};

/* First word supplies packed drawing flags at both endpoints. */
u32 D_L04_002225E4[2] = {
#include "data_inc/D_L04_002225E4.inc"
};

/* Created on first use for a particle burst. */
s32 metalis_burst_handle[1] = {
#include "data_inc/D_L04_002227FC.inc"
};

/* Created on first use for ring emission. */
s32 metalis_ring_handle[1] = {
#include "data_inc/D_L04_00222800.inc"
};

/* Created on first use for particle spray. */
s32 metalis_spray_handle[1] = {
#include "data_inc/D_L04_00222804.inc"
};

/* Initialised by address and passed with the ring centre. */
u32 metalis_ring_settings[19] = {
#include "data_inc/D_L04_00222808.inc"
};

/* Burst descriptor points to this preset. */
u32 metalis_particle_burst_preset[14] = {
#include "data_inc/D_L04_00244868.inc"
};
