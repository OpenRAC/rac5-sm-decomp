/* First byte of the sound pointer used during teleportation. */
u8 teleporter_sound_prefix[1] = {0}; /* D_L01_00208E4C */

/* Settings used with the teleporter effect point. */
u32 teleporter_effect_settings[6] = {
#include "data_inc/D_L01_00228060.inc"
};

/* Beam settings include the hold time used for the next state. */
TeleporterBeamData teleporter_beam_settings[1] = {
#include "data_inc/D_L01_00228078.inc"
};
