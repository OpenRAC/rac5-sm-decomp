/* Width settings and points used for turret trails. */
TurretTrailStyle giant_clank_turret_trail[1] = {
#include "data_inc/D_L15_0015CB28.inc"
};

/* Local positions for the turret trails. */
Vec3 giant_clank_turret_trail_offsets[2] = {
#include "data_inc/D_L15_001700C8.inc"
};

/* Points transformed before adding turret lights. */
Vec3 giant_clank_turret_light_points[6] = {
#include "data_inc/D_L15_00170108.inc"
};

/* Radius multipliers indexed by turret light. */
f32 giant_clank_turret_light_scales[6] = {
#include "data_inc/D_L15_00170150.inc"
};
