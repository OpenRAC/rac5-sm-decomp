/* Used to emit a flash at the projectile position. */
s32 projectile_hit_emitter[1] = {
#include "data_inc/D_L01_00207128.inc"
};

/* Initialized before use in the hit flash call. */
u32 projectile_flash_settings[4] = {
#include "data_inc/D_L01_00207130.inc"
};

/* Four inputs for the first spin channel. */
f32 hit_effect_first_spin[4] = {
#include "data_inc/D_L01_0021B908.inc"
};

/* Starts with four inputs for the second spin channel. */
u32 D_L01_0021B918[34] = {
#include "data_inc/D_L01_0021B918.inc"
};
