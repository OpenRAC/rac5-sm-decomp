/* Sound pointer for the flight voice. */
u32 dropship_flight_sound[1] = {0}; /* D_L01_0020764C */

/* Sound pointer for the departure voice. */
u32 dropship_leave_sound[7] = {
#include "data_inc/D_L01_00207650.inc"
};

/* The dropship transforms the leading vector into a placement. */
u32 D_L01_00220248[36] = {
#include "data_inc/D_L01_00220248.inc"
};
