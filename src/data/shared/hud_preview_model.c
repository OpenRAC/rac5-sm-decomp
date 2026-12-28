/* Enables extra drawing state setup before the model. */
u8 D_L01_002045BD[1] = {
#include "data_inc/D_L01_002045BD.inc"
};

/* Added to the angle on each draw. */
f32 preview_model_spin_step[1] = {
#include "data_inc/D_L01_002045C0.inc"
};

/* Accumulated angle used to build the spin matrix. */
f32 preview_model_angle[1] = {0}; /* D_L01_002045C4 */

/* Horizontal translation of the centering matrix. */
f32 preview_model_center_x[1] = {0}; /* D_L01_002045C8 */

/* Depth translation of the centering matrix. */
f32 preview_model_center_z[1] = {0}; /* D_L01_002045CC */

/* The first field supplies the depth translation of the movement matrix. */
PreviewDepthSettings preview_model_depth[1] = {
#include "data_inc/D_L01_002045D0.inc"
};
