/* Resolved during setup and used by the manned turret. */
MpSoundRef cannon_turret_sound[1] = {0}; /* D_L18_001BF250 */

/* Controls turret tilt and tilt rate. */
MpSpring cannon_tilt_spring[1] = {
#include "data_inc/D_L18_001D6398.inc"
};

/* Controls horizontal turret turning. */
MpSpring cannon_turn_spring[1] = {
#include "data_inc/D_L18_001D63A8.inc"
};

/* Compared with the turret forward vector. */
DataVectorSlot cannon_first_turn_axis[1] = {
#include "data_inc/D_L18_001D63B8.inc"
};

/* Used in dot and signed turn tests. */
DataVectorSlot cannon_second_turn_axis[1] = {
#include "data_inc/D_L18_001D63C8.inc"
};
