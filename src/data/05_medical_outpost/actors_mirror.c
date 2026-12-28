/* Mirror activation looks up the class and stores its entry in the following word. */
u32 mirror_class_key[1] = {
#include "data_inc/D_L05_001F7908.inc"
};

/* First input for the first default bounding shape. */
Vec4 mirror_first_shape_vector[1] = {
#include "data_inc/D_L05_00211D78.inc"
};

/* Second input shared by both default bounding shapes. */
Vec4 mirror_shared_shape_vector[1] = {0}; /* D_L05_00211D88 */

/* First input for the second default bounding shape. */
Vec4 mirror_second_shape_vector[1] = {
#include "data_inc/D_L05_00211D98.inc"
};
