/* Tower update passes this handle with the object position. */
s32 dreamtime_tower_effect_handle[1] = {0}; /* D_L07_0021D0BC */

/* First sound resolved for the tower update. */
SoundPointer dreamtime_tower_sound_a[1] = {0}; /* D_L07_0021D0F8 */

/* Tower update uses the second sound pointer at the start. */
u32 dreamtime_tower_sound_b[3] = {
#include "data_inc/D_L07_0021D0FC.inc"
};
