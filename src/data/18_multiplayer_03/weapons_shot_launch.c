/* Played with the firing object and sound parameters. */
MpSoundRef cannon_weapon_shot_sound[1] = {0}; /* D_L18_001BF264 */

/* Right and forward offsets applied to the launch frame. */
MpBarrelShift cannon_launch_shift[1] = {
#include "data_inc/D_L18_001D4988.inc"
};

/* Transformed into the firing position. */
Vec4 cannon_shot_origin[1] = {
#include "data_inc/D_L18_001D65E8.inc"
};
