/* Color written while setting up static mesh blending */
u32 D_L01_001F623C[1] = {
#include "data_inc/D_L01_001F623C.inc"
};

/* Changes the highest visibility class to the next lower class */
u8 static_mesh_reduce_visibility[1] = {0}; /* D_L01_001F6248 */

/* Clears the mesh highlight when set */
u8 static_mesh_disable_highlight[1] = {0}; /* D_L01_001F6249 */

/* First word incremented by the static mesh renderer */
s32 static_mesh_draw_count[3] = {
#include "data_inc/D_L01_001F6250.inc"
};

/* Alpha used by shrubs and static meshes */
f32 static_geometry_alpha[1] = {
#include "data_inc/D_L01_001F629C.inc"
};
