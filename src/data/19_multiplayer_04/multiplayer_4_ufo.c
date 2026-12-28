/* Packed flags used to create the hit effect system. */
u32 ufo_hit_effect_flags[1] = {
#include "data_inc/D_L19_001BF02C.inc"
};

/* Registered at setup and used to start the beam. */
s32 ufo_beam_type[1] = {
#include "data_inc/D_L19_001BF040.inc"
};

/* Emits particles at the beam hit position. */
s32 ufo_hit_system[1] = {
#include "data_inc/D_L19_001BF044.inc"
};

/* Started with a stored handle and stopped when the flag clears. */
MpSoundRef ufo_active_sound[1] = {0}; /* D_L19_001BF048 */

/* Read during the drone motion and beam update. */
MpSoundRef ufo_beam_sound[1] = {0}; /* D_L19_001BF04C */

/* Played without a handle when the flag becomes active. */
MpSoundRef ufo_start_sound[1] = {0}; /* D_L19_001BF050 */
