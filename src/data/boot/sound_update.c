/* Sound updates scale this setting for the music mixer. */
f32 g_music_volume[1] = {
#include "data_inc/D_01EF69A4.inc"
};

/* Sound updates multiply this volume by the voice range. */
f32 g_vo_volume[1] = {
#include "data_inc/D_01EF69A8.inc"
};

/* Level sound initialization and shutdown change this ownership state. */
s32 g_SoundCtrl[1] = {0}; /* D_01EF69BC */
