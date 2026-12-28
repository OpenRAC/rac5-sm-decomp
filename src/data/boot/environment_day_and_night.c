/* Enables the color multiplication pass. */
u8 g_RENDEREFFECT_COLORMUL_Enable[1] = {0}; /* D_01EF104C */

/* The color pass uses this packed tint. */
u32 g_RENDEREFFECT_COLORMUL_Color[1] = {
#include "data_inc/D_01EF1050.inc"
};
