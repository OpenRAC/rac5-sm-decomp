/* The group adjusts and mirrors the depth for paired glows. */
Vec3 glow_group_offset[1] = {
#include "data_inc/D_L01_00206EC0.inc"
};

/* Mirrored in depth for a pair of glows. */
Vec3 glow_group_pair_offset[1] = {
#include "data_inc/D_L01_00206ED0.inc"
};

/* Shared pool passed to the glow creation calls. */
u32 glow_group_pool[1] = {
#include "data_inc/D_L01_00206EE0.inc"
};

/* First vector passed with the glow owner. */
Vec3 glow_group_first_offset[1] = {
#include "data_inc/D_L01_00218148.inc"
};

/* Second vector passed with the glow owner. */
Vec3 glow_group_second_offset[1] = {
#include "data_inc/D_L01_00218158.inc"
};

/* Glow groups read opacity words and glow drawing reads the final pair as lengths. */
u32 D_L01_00218168[8] = {
#include "data_inc/D_L01_00218168.inc"
};
