/* Played on creation of a trail object. */
SoundPointer dreamtime_trail_sound[1] = {0}; /* D_L07_0021BB90 */

/* Leading sound pointer used for nonzero trail kinds. */
u32 dreamtime_trail_variant_sound[2] = {
#include "data_inc/D_L07_0021BB94.inc"
};

/* Trail creation uses these settings between aim and tail. */
u32 dreamtime_trail_preset[38] = {
#include "data_inc/D_L07_00234F80.inc"
};
