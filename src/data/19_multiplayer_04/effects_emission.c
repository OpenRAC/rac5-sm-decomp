/* Assigned to the smoke descriptor before emission. */
u32 turret_smoke_shape[10] = {
#include "data_inc/D_L19_001D46A0.inc"
};

/* Local point transformed into the smoke position. */
MpLocalPoint turret_smoke_position[1] = {
#include "data_inc/D_L19_001D46C8.inc"
};

/* Offsets transformed for each damage emitter. */
Vec3 turret_damage_offsets[2] = {
#include "data_inc/D_L19_001D46D8.inc"
};

/* Emission speed selected by emitter index. */
MpDamageSpeeds turret_damage_speeds[1] = {
#include "data_inc/D_L19_001D46F0.inc"
};
