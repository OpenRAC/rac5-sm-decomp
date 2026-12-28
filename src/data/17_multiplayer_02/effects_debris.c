/* Object creation identifiers indexed by debris kind. */
u32 spawn_debris_models[12] = {
#include "data_inc/D_L17_001C97E0.inc"
};

/* Local launch directions transformed by the source matrix. */
Vec3 spawn_debris_directions[12] = {
#include "data_inc/D_L17_001C9930.inc"
};

/* Rotation angles indexed by debris kind. */
f32 spawn_debris_angles[12] = {
#include "data_inc/D_L17_001C99C0.inc"
};

/* Ranges used to randomize launch speed and lifetime. */
MpDebrisSettings spawn_debris_settings[1] = {
#include "data_inc/D_L17_001C99F0.inc"
};
