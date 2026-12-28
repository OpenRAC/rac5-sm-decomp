/* Activation fills the band slot if unset. */
SproutBand sproutomatic_band[1] = {
#include "data_inc/D_L01_00208DC0.inc"
};

/* Sproutomatic stores a reference for later use. */
u32 D_L01_00208DD0[1] = {0}; /* D_L01_00208DD0 */

/* Group pointer used to read the count and element base. */
u32 D_L01_00208DD4[1] = {0}; /* D_L01_00208DD4 */

/* The first word is read as a group pointer. */
u32 D_L01_00208DD8[] = {
#include "data_inc/D_L01_00208DD8.inc"
};

/* Sound data used when activating the Sproutomatic. */
u32 sproutomatic_activation_sample[4] = {
#include "data_inc/D_L01_00227770.inc"
};

/* Beam bands specify radii, height, speed and texture offset. */
u32 sproutomatic_bands[] = {
#include "data_inc/D_L01_00227780.inc"
};
