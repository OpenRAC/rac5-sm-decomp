/* Capped counter selects thresholds when the eye is slowed. */
u32 outpost_eye_slowdown_count[1] = {0}; /* D_L05_001F76BC */

/* Beam update plays this when the voice slot is free. */
ResolvedSoundSlot outpost_beam_voice_sound[1] = {0}; /* D_L05_001F76C4 */

/* Image index inserted before drawing the beam glow. */
u32 outpost_eye_glow_flags[1] = {
#include "data_inc/D_L05_001F76EC.inc"
};

/* Image index inserted before drawing the flare. */
u32 outpost_eye_flare_flags[1] = {
#include "data_inc/D_L05_001F76F0.inc"
};
