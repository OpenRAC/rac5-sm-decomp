/* The exposure meter selects a looping sound by level. */
ResolvedSoundSlot exposure_loop_sounds[3] = {0}; /* D_L01_001F4620 */

/* The exposure check consumes this flag as an alternative to a full meter. */
u8 exposure_meter_override[12] = {
#include "data_inc/D_L01_001F4780.inc"
};
