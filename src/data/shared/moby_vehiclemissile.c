/* Streams flame using the missile flame phase. */
s32 vehicle_missile_flame_handle[1] = {
#include "data_inc/D_L04_0022272C.inc"
};

/* First word supplies the smoke stream with its own phase. */
s32 D_L04_00222730[3] = {
#include "data_inc/D_L04_00222730.inc"
};

/* Spring parameters steer two horizontal axes before normalisation. */
HeadingSpringSettings vehicle_missile_swing_settings[1] = {
#include "data_inc/D_L04_00243C98.inc"
};
