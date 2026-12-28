/* Quadword submitted for sprites and indexed strips */
DrawQuadword draw_list_tag[1] = {
#include "data_inc/D_L01_001F67D0.inc"
};

/* Pairs of words read as wide settings through blend indices. */
BlendSetting draw_blend_settings[8] = {
#include "data_inc/D_L01_002109F8.inc"
};

/* Selects two blend settings for the draw layer. */
DrawBlendPair draw_blend_pairs[9] = {
#include "data_inc/D_L01_00210A38.inc"
};

/* Primitive selected by batch shape. */
u32 draw_shape_primitives[4] = {
#include "data_inc/D_L01_00210A80.inc"
};
