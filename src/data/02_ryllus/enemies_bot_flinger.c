/* Settings passed to the body rescaling routine. */
f32 flinger_body_scale_a[10] = {
#include "data_inc/D_L02_0021C400.inc"
};

/* Alternate settings passed to the body rescaling routine. */
f32 flinger_body_scale_b[9] = {
#include "data_inc/D_L02_0021C428.inc"
};

/* Activation inserts a shared index into this packed word. */
u32 D_L02_0021C44C[1] = {
#include "data_inc/D_L02_0021C44C.inc"
};

/* Pointer to the first target in the asset. */
u32 bot_flinger_target_begin[1] = {0}; /* D_L02_0021C450 */

/* Pointer just past the last target in the asset. */
u32 bot_flinger_target_end[2] = {
#include "data_inc/D_L02_0021C454.inc"
};

/* Spring for restoring the scale vector. */
MotionSpring bot_flinger_scale_spring[1] = {
#include "data_inc/D_L02_00233088.inc"
};

/* Address passed with the object on a flinger state change. */
s32 D_L02_002330A8[6] = {
#include "data_inc/D_L02_002330A8.inc"
};

/* Beam settings used when changing the flinger state. */
u32 bot_flinger_beam_settings[38] = {
#include "data_inc/D_L02_002330C0.inc"
};
