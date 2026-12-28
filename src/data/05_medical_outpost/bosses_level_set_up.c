/* Boss plays this sound without saving a voice. */
ResolvedSoundSlot outpost_boss_sound[1] = {0}; /* D_L05_001F775C */

/* Boss plays this sound through its voice slot. */
ResolvedSoundSlot outpost_boss_voice_sound[1] = {0}; /* D_L05_001F7760 */

/* Effect handle used with the boss matrix position. */
u32 outpost_boss_position_effect[1] = {0}; /* D_L05_001F77B0 */

/* Used to emit a single particle from the boss emitter. */
s32 outpost_boss_emitter_handle[1] = {
#include "data_inc/D_L05_001F77F0.inc"
};

/* The first word receives an image index for the boss glow. */
u32 D_L05_001F77F4[2] = {
#include "data_inc/D_L05_001F77F4.inc"
};
