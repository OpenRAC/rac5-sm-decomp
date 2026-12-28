/* Local axis rotated when steering the projectile. */
Vec3 projectile_steering_axis[1] = {
#include "data_inc/D_L01_002261D8.inc"
};

/* Steering limit indexed by aim rate. */
u32 projectile_steering_limits[] = {
#include "data_inc/D_L01_002261E8.inc"
};

/* Effect argument selected by projectile level. */
f32 aimed_projectile_effect_values[3] = {
#include "data_inc/D_L01_00226E10.inc"
};

u32 D_L05_001F764C[3] = {
#include "data_inc/D_L05_001F764C.inc"
};
