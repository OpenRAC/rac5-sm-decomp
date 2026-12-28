/* Pickup activation matches an identifier to a weapon and its dimensions. */
PickupPreset challax_pickup_presets[5] = {
#include "data_inc/D_L06_00216C88.inc"
};

/* First emitter parameter for each pickup effect. */
f32 pickup_emitter_first[2] = {
#include "data_inc/D_L06_00216CE0.inc"
};

/* Lower endpoint used to compute the midpoint and half range. */
f32 pickup_emitter_min[2] = {
#include "data_inc/D_L06_00216CE8.inc"
};

/* Upper endpoint used to compute the midpoint and half range. */
f32 pickup_emitter_max[2] = {
#include "data_inc/D_L06_00216CF0.inc"
};

/* First pair supplies the last parameter of each pickup emitter. */
u32 pickup_emitter_fourth[32] = {
#include "data_inc/D_L06_00216CF8.inc"
};
