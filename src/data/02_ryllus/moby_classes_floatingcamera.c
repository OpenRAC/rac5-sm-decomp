/* Byte guarding floating camera initialization. */
u8 floating_camera_initialized[1] = {0}; /* D_L02_0021CB0C */

/* Configuration shared by camera activation and effect emission. */
u32 floating_camera_effect_config[6] = {
#include "data_inc/D_L02_00238778.inc"
};
