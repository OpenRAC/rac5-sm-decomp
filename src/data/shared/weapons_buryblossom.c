/* Start of a sound pointer checked before playback. */
u8 bury_blossom_sound[1] = {0}; /* D_L02_0021C4CC */

/* Sound played through the projectile voice slot. */
u32 bury_blossom_voice_sound[] = {
#include "data_inc/D_L02_0021C4D0.inc"
};

/* Parameters used with the hit point and normal. */
u32 bury_blossom_impact_settings[44] = {
#include "data_inc/D_L02_00233B38.inc"
};
