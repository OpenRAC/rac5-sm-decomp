/* Enables an extra branch during light merging */
u8 D_L01_001F62A0[1] = {0}; /* D_L01_001F62A0 */

/* Packed color unpacked into ambient light channels */
u32 light_ambient[1] = {
#include "data_inc/D_L01_001F62D4.inc"
};

/* Number of point lights available for selection */
u32 dynamic_point_light_count[1] = {0}; /* D_L01_001F62E0 */

/* Leading pointer used to transform light directions */
LightTransformState light_transform[1] = {
#include "data_inc/D_L01_001F62EC.inc"
};

/* Receives the first element of the world matrix */
f32 light_mesh_scale_value[1] = {
#include "data_inc/D_L01_001F635C.inc"
};

/* Dot product threshold used in light selection */
f32 light_dot_threshold[1] = {
#include "data_inc/D_L01_001F6360.inc"
};
