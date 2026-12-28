/* Enables an extra view pass using the current camera. */
u8 D_L01_001EF409[1] = {
#include "data_inc/D_L01_001EF409.inc"
};

/* Gates calls between draw layers in the view renderer. */
u8 D_L01_001EF40A[1] = {
#include "data_inc/D_L01_001EF40A.inc"
};

/* Enables the extra call after processing the flagged slots. */
u8 D_L01_001EF40B[1] = {
#include "data_inc/D_L01_001EF40B.inc"
};

/* Frame update sets this flag before the guarded render stages. */
u8 D_L01_001EF40C[1] = {
#include "data_inc/D_L01_001EF40C.inc"
};

/* View rendering saves the query result for later passes. */
s32 D_L01_001EF424[1] = {
#include "data_inc/D_L01_001EF424.inc"
};

/* Render state flag set for planar mirrors */
u8 D_L01_001F63D8[1] = {0}; /* D_L01_001F63D8 */

/* State reapplied by the view and menu renderers */
s32 saved_render_state[1] = {0}; /* D_L01_001F63DC */
