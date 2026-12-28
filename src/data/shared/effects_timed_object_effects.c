/* Bounds and indexes the active timed effect records. */
u32 timed_effect_count[1] = {0}; /* D_L01_001F60B4 */

/* Played with the voice slot of a new timed effect. */
u32 timed_effect_sound[3] = {
#include "data_inc/D_L01_001F60B8.inc"
};

/* Timed effect setup caches a sound pointer. */
u32 D_L01_0020896C[1] = {0}; /* D_L01_0020896C */

/* First word holds the sound played by the timed effect. */
u32 D_L04_00220E4C[10] = {
#include "data_inc/D_L04_00220E4C.inc"
};
