/* First source vector for the direction matrix */
Vec4 light_direction_first[1] = {
#include "data_inc/D_L01_001F6308.inc"
};

/* Second source vector for the direction matrix */
Vec4 light_direction_second[1] = {
#include "data_inc/D_L01_001F6318.inc"
};

/* First color vector copied into the lighting matrix */
Vec4 light_color_first[1] = {
#include "data_inc/D_L01_001F6328.inc"
};

/* Second color vector copied into the lighting matrix */
LightColorBlock light_color_second[1] = {
#include "data_inc/D_L01_001F6338.inc"
};

/* First vector copied into the light setup. */
PaddedDirection light_block_first_vector[1] = {
#include "data_inc/D_L01_0020FFC0.inc"
};

/* Second vector copied into the light setup. */
PaddedDirection light_block_second_vector[1] = {
#include "data_inc/D_L01_0020FFD0.inc"
};

/* Factor copied when uploading a light block. */
Vec4 light_block_factor[1] = {
#include "data_inc/D_L01_0020FFE0.inc"
};
