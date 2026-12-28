/* Look at point computed from the eye and lift */
ShadowTarget shadow_camera_target[1] = {0}; /* D_L01_001F62B8 */

/* Set after updating the shadow camera matrices */
u8 shadow_camera_ready[1] = {
#include "data_inc/D_L01_001F62D8.inc"
};

/* First float weights the shadow camera blend */
ShadowBlend shadow_blend_weight[1] = {
#include "data_inc/D_L01_001F6364.inc"
};

/* Shadow camera setup reads the initial up vector. */
u32 D_L01_0020FFF0[40] = {
#include "data_inc/D_L01_0020FFF0.inc"
};
