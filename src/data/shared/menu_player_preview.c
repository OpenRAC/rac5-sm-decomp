/* Orthographic bounds followed by near and far planes. */
f32 armor_preview_ortho_bounds[6] = {
#include "data_inc/D_L01_00202C60.inc"
};

/* Field of view for perspective projection. */
f32 armor_preview_fov[1] = {
#include "data_inc/D_L01_00202C78.inc"
};

/* Aspect ratio for perspective projection. */
f32 armor_preview_aspect[1] = {
#include "data_inc/D_L01_00202C7C.inc"
};

/* Near plane for perspective projection. */
f32 armor_preview_near[1] = {
#include "data_inc/D_L01_00202C80.inc"
};

/* Far plane for perspective projection. */
f32 armor_preview_far[1] = {
#include "data_inc/D_L01_00202C84.inc"
};

/* Enables an additional rectangle draw before the armor preview. */
u8 D_L01_00202C9C[1] = {
#include "data_inc/D_L01_00202C9C.inc"
};

/* Advanced on each armor preview draw. */
f32 D_L01_00202CA0[1] = {0}; /* D_L01_00202CA0 */

/* Texture argument used when drawing each player part. */
s32 armor_preview_part_textures[6] = {0}; /* D_L01_00202CA8 */

/* Pushes a fresh projection and suppresses perspective. */
u8 armor_preview_reset_projection[1] = {0}; /* D_L01_00202CC0 */

/* Applies the orthographic bounds after the projection reset. */
u8 armor_preview_use_ortho[1] = {0}; /* D_L01_00202CC1 */

/* Requests perspective when the projection reset is off. */
u8 armor_preview_use_perspective[14] = {
#include "data_inc/D_L01_00202CC2.inc"
};
