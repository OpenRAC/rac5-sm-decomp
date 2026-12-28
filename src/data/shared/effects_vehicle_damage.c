/* Health sprite drawing takes the leading float after the health fraction. */
u32 D_L01_0020DA2C[31] = {
#include "data_inc/D_L01_0020DA2C.inc"
};

/* Used to stream smoke at the requested rate. */
s32 vehicle_damage_smoke_handle[1] = {
#include "data_inc/D_L04_00222D1C.inc"
};

/* Used for a damage burst of the requested size. */
s32 vehicle_damage_burst_handle[1] = {
#include "data_inc/D_L04_00222D20.inc"
};

/* First word caches the sound played through the damage slot. */
u32 D_L04_00222D24[3] = {
#include "data_inc/D_L04_00222D24.inc"
};

/* Passed with transform and velocity to the damage update. */
s32 metalis_damage_transform_param[1] = {
#include "data_inc/D_L04_00244798.inc"
};

/* Effect mode selects the stored vector or a scaled copy. */
ModeEffectPreset D_L04_00244830[1] = {
#include "data_inc/D_L04_00244830.inc"
};

/* Damage stage selects a smoke rate starting at the first stage. */
f32 vehicle_damage_smoke_rates[4] = {
#include "data_inc/D_L04_00245378.inc"
};

/* Burst descriptor takes its colours from this address. */
u32 D_L04_00245388[40] = {
#include "data_inc/D_L04_00245388.inc"
};
