/* Upsampling shifts both texture coordinates by this amount. */
f32 halfOffset[1] = {
#include "data_inc/D_01EF10AC.inc"
};

/* Downsampling shifts both texture coordinates by this amount. */
f32 halfOffset2[1] = {0}; /* D_01EF10B0 */

/* Shifts destination columns horizontally during upsampling. */
u16 upsampleXOff[1] = {0}; /* D_01EF10C0 */

/* Offsets texture coordinates for blur tiles. */
f32 blurHalfOffset[1] = {
#include "data_inc/D_01EF10C8.inc"
};
