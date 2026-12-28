/* Door logic plays this preset without retaining a voice. */
SoundPointer dreamtime_door_sound_a[1] = {0}; /* D_L07_0021D55C */

/* Door logic tracks playback of the leading sound pointer. */
u32 dreamtime_door_sound_b[5] = {
#include "data_inc/D_L07_0021D560.inc"
};
