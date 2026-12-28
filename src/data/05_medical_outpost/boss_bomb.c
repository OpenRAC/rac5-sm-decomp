/* Bomb update plays the sound resolved during setup. */
ResolvedSoundSlot outpost_bomb_sound[1] = {0}; /* D_L05_001F771C */

/* Width and height are set to the same marker size. */
BombMarker outpost_bomb_marker[1] = {
#include "data_inc/D_L05_001F7738.inc"
};

/* Acceleration vector used with initial velocity and elapsed time along the bomb path. */
f32 outpost_bomb_acceleration[4] = {
#include "data_inc/D_L05_00210F50.inc"
};
