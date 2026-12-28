/* Controls acceleration and braking during pursuit. */
MpSpring mp_chase_speed_spring[1] = {
#include "data_inc/D_L17_001C6E20.inc"
};

/* Controls the approach to the desired chase direction. */
MpSpringBlock mp_chase_direction_spring[1] = {
#include "data_inc/D_L17_001C6E30.inc"
};
