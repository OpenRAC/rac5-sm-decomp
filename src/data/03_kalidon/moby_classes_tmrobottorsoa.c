/* The torso caches and plays a sound through the first word. */
u32 D_L03_00221E4C[12] = {
#include "data_inc/D_L03_00221E4C.inc"
};

/* Turn helper receives these with the walker rates. */
f32 kalidon_torso_turn_settings[9] = {
#include "data_inc/D_L03_0024418C.inc"
};

/* Main walker settings used for movement and turning. */
KalidonWalkerTuning kalidon_torso_movement[1] = {
#include "data_inc/D_L03_002441B0.inc"
};

/* Alternate settings for the same turn helper. */
KalidonWalkerTuning kalidon_torso_alt_movement[1] = {
#include "data_inc/D_L03_002441E0.inc"
};

/* Animation bytes passed together to path and turn helpers. */
WalkerAnimations kalidon_torso_animations[1] = {
#include "data_inc/D_L03_00244220.inc"
};

/* Opening spring coefficients of the path settings. */
WalkerSpring kalidon_torso_path_spring[1] = {
#include "data_inc/D_L03_00245B00.inc"
};

/* Turn helper receives these with the second walker rates. */
f32 kalidon_second_torso_turn_settings[9] = {
#include "data_inc/D_L03_00245B0C.inc"
};

/* Main movement settings for the second torso update. */
KalidonWalkerTuning kalidon_second_torso_movement[1] = {
#include "data_inc/D_L03_00245B30.inc"
};

/* Alternate turning settings for the second torso update. */
KalidonWalkerTuning kalidon_second_torso_alt_movement[1] = {
#include "data_inc/D_L03_00245B60.inc"
};

/* Turn helper takes these with the explicit facing vector. */
f32 kalidon_torso_facing_settings[4] = {
#include "data_inc/D_L03_00245B90.inc"
};

/* Animation bytes for the second torso update. */
WalkerAnimations kalidon_second_torso_animations[1] = {
#include "data_inc/D_L03_00245BA0.inc"
};
