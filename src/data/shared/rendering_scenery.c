/* Accumulated time used in the horizontal placement formula. */
f32 scenery_position_time[2] = {
#include "data_inc/D_L01_00208F88.inc"
};

/* Time divisor for linear horizontal texture motion. */
f32 scenery_u_scroll_divisor[1] = {
#include "data_inc/D_L01_00208F90.inc"
};

/* Time divisor for the horizontal cosine term. */
f32 scenery_u_cosine_divisor[1] = {
#include "data_inc/D_L01_00208F94.inc"
};

/* Time divisor for linear vertical texture motion. */
f32 scenery_v_scroll_divisor[1] = {
#include "data_inc/D_L01_00208F98.inc"
};

/* Leading float divides time in the vertical sine term. */
u32 scenery_v_sine_divisor[4] = {
#include "data_inc/D_L01_00208F9C.inc"
};

/* Vector copied as white when drawing the model field. */
Vec4 model_field_white[1] = {
#include "data_inc/D_L01_00229DC0.inc"
};

/* Begins with the color copied for the model field. */
u32 model_field_color[34] = {
#include "data_inc/D_L01_00229DD0.inc"
};
