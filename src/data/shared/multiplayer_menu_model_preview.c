/* Orthographic bounds passed in projection order. */
f32 multiplayer_preview_ortho[6] = {
#include "data_inc/D_L16_001AA370.inc"
};

/* Field of view passed to perspective setup. */
f32 multiplayer_preview_fov[1] = {
#include "data_inc/D_L16_001AA388.inc"
};

/* Aspect ratio passed to perspective setup. */
f32 multiplayer_preview_aspect[1] = {
#include "data_inc/D_L16_001AA38C.inc"
};

/* Near plane for the preview projection. */
f32 multiplayer_preview_near[1] = {
#include "data_inc/D_L16_001AA390.inc"
};

/* Far plane for the preview projection. */
f32 multiplayer_preview_far[1] = {
#include "data_inc/D_L16_001AA394.inc"
};

/* Eye position for the model preview. */
LevelPoint multiplayer_preview_eye[1] = {
#include "data_inc/D_L16_001AA398.inc"
};

/* Look target for the model preview. */
LevelPoint multiplayer_preview_target[1] = {
#include "data_inc/D_L16_001AA3A8.inc"
};

/* Entries passed to the mesh routine by player part. */
s32 multiplayer_preview_parts[6] = {0}; /* D_L16_001AA3B8 */

/* Enables the initial matrix push. */
u8 multiplayer_preview_push[1] = {0}; /* D_L16_001AA3D0 */

/* Selects orthographic projection after the matrix push. */
u8 multiplayer_preview_use_ortho[1] = {0}; /* D_L16_001AA3D1 */

/* Requests a matrix push if the initial push was skipped. */
u8 multiplayer_preview_extra_push[10] = {
#include "data_inc/D_L16_001AA3D2.inc"
};
