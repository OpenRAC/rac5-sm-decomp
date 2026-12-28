/* Points to surface records indexed by ground and contact queries. */
u32 surface_table_base[1] = {0}; /* D_L01_00206DA4 */

/* First dot product threshold when snapping to ground. */
f32 landing_first_dot_limit[1] = {
#include "data_inc/D_L01_0020E254.inc"
};

/* Second dot product threshold when snapping to ground. */
f32 landing_second_dot_limit[1] = {
#include "data_inc/D_L01_0020E258.inc"
};

/* Compared by key with the ground material name. */
char ground_material_lookup_name[5] = {
#include "data_inc/D_L01_0020E3B0.inc"
};
