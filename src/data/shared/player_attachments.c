/* Used to look up the placement template for an attached part. */
s32 player_attachment_template_key[1] = {
#include "data_inc/D_L01_001F4718.inc"
};

/* The part hook inserts the resource index into the key used to draw a point. */
u32 player_part_point_key[1] = {
#include "data_inc/D_L01_001F49EC.inc"
};

/* Looks up the bone matrix used by the part hook. */
s32 player_part_bone_key[1] = {
#include "data_inc/D_L01_001F49F8.inc"
};

/* Passed with the object and attachment point. */
s32 D_L01_001F49FC[9] = {
#include "data_inc/D_L01_001F49FC.inc"
};

/* A color index selects the blend target at the start. */
u32 D_L01_0020EC78[38] = {
#include "data_inc/D_L01_0020EC78.inc"
};
