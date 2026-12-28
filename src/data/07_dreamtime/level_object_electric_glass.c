/* Electric glass reads the level from the cached record. */
ResourceSlot electric_glass_shared[1] = {0}; /* D_L07_0021CFE4 */

/* First offset copied during electric glass update. */
Vec3 electric_glass_offset_a[1] = {
#include "data_inc/D_L07_00239088.inc"
};

/* Alternate offset at the start of the block. */
PositionBlock electric_glass_offset_b[1] = {
#include "data_inc/D_L07_00239098.inc"
};
