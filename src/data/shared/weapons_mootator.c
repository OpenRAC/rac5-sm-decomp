/* Indexed value sent to the first trail and its sprite. */
u32 mootator_first_trail_values[2] = {
#include "data_inc/D_L01_00224870.inc"
};

/* Indexed value sent to the second trail and its sprite. */
u32 mootator_second_trail_values[2] = {
#include "data_inc/D_L01_00224878.inc"
};

/* Selected by upgrade when the Mootator activates. */
u32 mootator_activation_values[2] = {
#include "data_inc/D_L01_00224880.inc"
};

/* Beam length by lock state and weapon level. */
MootatorRangeRow mootator_beam_ranges[2] = {
#include "data_inc/D_L01_002248A8.inc"
};

/* Local muzzle position transformed by the weapon matrix. */
Vec4 mootator_muzzle[1] = {
#include "data_inc/D_L01_002248E8.inc"
};

/* First sample passed to the activation sound call. */
u32 mootator_activation_sample[] = {
#include "data_inc/D_L01_00224940.inc"
};

/* Used when the affected player is not local. */
char mp_mootator_remote_notice[20] = {
#include "data_inc/D_L16_001D5468.inc"
};

/* Used for the local player. */
char mp_mootator_local_notice[19] = {
#include "data_inc/D_L16_001D5480.inc"
};

/* Charge added per time step at each weapon level. */
f32 mp_mootator_charge_rates[8] = {
#include "data_inc/D_L16_001D5628.inc"
};
