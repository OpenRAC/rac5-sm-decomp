/* Allows nearby lights to share a group based on direction. */
u8 light_grouping_enabled[1] = {0}; /* D_01EF5850 */

/* The lighting pass extracts packed channels from the leading color. */
u32 g_LIGHT_Ambient[2] = {
#include "data_inc/D_01EF5864.inc"
};

/* Reset clears the point light count used by the lighting loop. */
s32 G_nDynamicPointLights[1] = {0}; /* D_01EF5870 */

/* The leading pointer optionally transforms grouped light directions. */
LightTransformData g_pLightTransform[1] = {
#include "data_inc/D_01EF587C.inc"
};

/* Static mesh rendering copies the first world matrix component here. */
f32 g_LIGHT_MeshScaleValue[1] = {
#include "data_inc/D_01EF58BC.inc"
};

/* The leading threshold must be exceeded to combine light directions. */
f32 light_group_dot_threshold[2] = {
#include "data_inc/D_01EF58C0.inc"
};
