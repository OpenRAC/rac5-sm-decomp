/* Started when the steering sound slot is empty. */
MpSoundRef mounted_steering_sound[1] = {0}; /* D_L17_001B1570 */

/* Adjusts both horizontal components of the forward vector. */
MpSpring mounted_turn_spring[1] = {
#include "data_inc/D_L17_001C82E8.inc"
};

/* Adjusts tilt and its rate. */
MpSpring mounted_tilt_spring[1] = {
#include "data_inc/D_L17_001C8318.inc"
};
