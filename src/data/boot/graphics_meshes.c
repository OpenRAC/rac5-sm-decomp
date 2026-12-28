/* Static mesh drawing sets this flag during texture selection. */
u8 g_bDoubleTextures[1] = {0}; /* D_01EF1034 */

/* Material activation unpacks these channels as color offsets. */
u32 g_CurrentDynamicColor[1] = {
#include "data_inc/D_01EF5910.inc"
};

/* Material activation normalizes these channels as color scales. */
u32 g_CurrentAmbientColor[1] = {
#include "data_inc/D_01EF5914.inc"
};

/* The leading flag controls material bloom handling. */
u8 g_MATERIAL_bIgnoreMatBloom[22] = {
#include "data_inc/D_01EF591A.inc"
};

/* Starts with the tint used for static mesh rendering. */
MeshTintBlock mesh_default_tint[1] = {
#include "data_inc/D_01F1F128.inc"
};
