/* Selected for the first water mesh pass. */
u32 mp_water_texture[1] = {
#include "data_inc/D_L17_001B123C.inc"
};

/* First effect handle used with the water radius. */
s32 mp_water_primary_effect[1] = {
#include "data_inc/D_L17_001B1240.inc"
};

/* Second effect handle also used for the optional radius. */
s32 mp_water_secondary_effect[1] = {
#include "data_inc/D_L17_001B1244.inc"
};

/* Effect handle used with a position and a matrix axis. */
s32 mp_water_directional_effect[1] = {
#include "data_inc/D_L17_001B1248.inc"
};

/* Played through the water state sound slot. */
DataAddress mp_water_loop_sound[1] = {0}; /* D_L17_001B124C */

/* Matching a record identifier selects the place index. */
MpWaterKeys mp_water_place_keys[1] = {
#include "data_inc/D_L17_001B1250.inc"
};

u8 D_L17_001C752F[1] = {0}; /* D_L17_001C752F */

/* Translations copied into the water matrices in order. */
Vec3 mp_water_origins[6] = {
#include "data_inc/D_L17_001C7530.inc"
};

/* Rotation angles paired with the water origins. */
f32 mp_water_angles[6] = {
#include "data_inc/D_L17_001C7578.inc"
};

/* Effect radius indexed by water placement. */
f32 mp_water_radii[6] = {
#include "data_inc/D_L17_001C7590.inc"
};

/* Copied into the effect matrix by placement. */
Vec3 mp_water_effect_positions[6] = {
#include "data_inc/D_L17_001C75A8.inc"
};

/* Beginning of the optional water radii indexed by place. */
u8 mp_water_optional_radii[9] = {
#include "data_inc/D_L17_001C75F0.inc"
};

char D_L17_001C75F9[151] = {
#include "data_inc/D_L17_001C75F9.inc"
};
