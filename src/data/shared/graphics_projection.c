/* Reset during projection setup. */
s32 D_L01_001FBE04[1] = {0}; /* D_L01_001FBE04 */

/* Default projection for the alternate aspect ratio. */
Matrix hud_projection_alternate[1] = {
#include "data_inc/D_L01_001FBFF0.inc"
};

/* Default projection for the first aspect ratio. */
Matrix hud_projection_primary[1] = {
#include "data_inc/D_L01_001FC030.inc"
};

/* Address of the matrix shifted for the first aspect ratio. */
u32 hud_primary_projection_address[1] = {
#include "data_inc/D_L01_001FC0F0.inc"
};

/* Address of the matrix shifted for the alternate aspect ratio. */
u32 hud_alternate_projection_address[1] = {
#include "data_inc/D_L01_001FC0F4.inc"
};

/* Prevents repeating matrix setup until reset. */
u8 hud_projection_initialized[1] = {0}; /* D_L01_001FC0F8 */

/* Horizontal and vertical shift used without a caller offset. */
f32 hud_projection_default_offset[2] = {0}; /* D_L01_001FC100 */

/* Address of the current horizontal and vertical shifts. */
u32 hud_projection_offset_address[1] = {
#include "data_inc/D_L01_001FC108.inc"
};

/* Leading bytes of the first shifted projection selected by mode. */
u8 multiplayer_projection_a[5] = {
#include "data_inc/D_L16_001AA0B0.inc"
};

/* Leading bytes of the alternate shifted projection selected by mode. */
u8 multiplayer_projection_b[5] = {
#include "data_inc/D_L16_001AA0F0.inc"
};
