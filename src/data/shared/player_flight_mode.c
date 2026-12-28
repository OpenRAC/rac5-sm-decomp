/* Tested when selecting the flight slope. */
u8 D_L01_001F48BC[1] = {
#include "data_inc/D_L01_001F48BC.inc"
};

/* Allows boost while the control countdown is positive. */
f32 flight_boost_override[1] = {
#include "data_inc/D_L01_001F48CC.inc"
};

/* A positive count restricts flight controls until it expires. */
s32 flight_control_countdown[1] = {0}; /* D_L01_001F48D0 */

/* Tricks select this row for turn and pitch response. */
f32 flight_trick_handling[14] = {
#include "data_inc/D_L01_001F48D8.inc"
};

/* Flight controls use this row for the alternate mode. */
f32 flight_mode_handling[7] = {
#include "data_inc/D_L01_001F4910.inc"
};

/* Flight uses this row for speed and pitch response outside tricks and the alternate mode. */
FlightHandling flight_default_handling[1] = {
#include "data_inc/D_L01_001F4948.inc"
};

/* A nonnegative leading word prevents the flight update from continuing. */
s32 D_L01_001F497C[5] = {
#include "data_inc/D_L01_001F497C.inc"
};
