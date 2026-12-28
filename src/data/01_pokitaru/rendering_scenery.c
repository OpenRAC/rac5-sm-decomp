/* Base grid spacing before applying the model scale. */
f32 scenery_cell_size[1] = {
#include "data_inc/D_L01_00208F7C.inc"
};

/* Horizontal scale also used to compute grid spacing. */
f32 scenery_model_scale[1] = {
#include "data_inc/D_L01_00208F80.inc"
};

/* Accumulated time used to oscillate vertical scale. */
f32 scenery_scale_time[1] = {0}; /* D_L01_00208F84 */

/* First vector copied when drawing the model field. */
Vec3 model_field_first_vector[1] = {
#include "data_inc/D_L01_00229D90.inc"
};

/* Second vector copied when drawing the model field. */
Vec3 model_field_second_vector[1] = {
#include "data_inc/D_L01_00229DA0.inc"
};

/* Third vector copied when drawing the model field. */
Vec3 model_field_third_vector[1] = {
#include "data_inc/D_L01_00229DB0.inc"
};
