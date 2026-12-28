/* First value tested before drawing the player preview */
s32 D_L01_001FCAE4[1] = {0}; /* D_L01_001FCAE4 */

/* Second value tested before drawing the player preview */
s32 D_L01_001FCAE8[1] = {0}; /* D_L01_001FCAE8 */

/* Vertical field of view for the player preview */
f32 player_preview_fov[1] = {
#include "data_inc/D_L01_001FCAEC.inc"
};

/* Perspective aspect ratio for the player preview */
f32 player_preview_aspect[1] = {
#include "data_inc/D_L01_001FCAF0.inc"
};

/* Near plane of the player preview perspective */
f32 player_preview_near[1] = {
#include "data_inc/D_L01_001FCAF4.inc"
};

/* Far plane of the player preview perspective */
f32 player_preview_far[1] = {
#include "data_inc/D_L01_001FCAF8.inc"
};

/* Position and scale override for the player model */
PreviewPlacement player_preview_placement[1] = {
#include "data_inc/D_L01_001FCB00.inc"
};

/* Orthographic bounds of the player preview */
PreviewOrtho player_preview_ortho[1] = {
#include "data_inc/D_L01_001FCB10.inc"
};

/* Enables extra draw state setup for the player preview */
u8 D_L01_001FCB28[1] = {
#include "data_inc/D_L01_001FCB28.inc"
};

/* Float advanced each time the player preview is drawn */
f32 player_preview_accumulator[1] = {0}; /* D_L01_001FCB2C */

/* Light pointer saved for each attached model */
u32 player_attachment_lights[6] = {0}; /* D_L01_001FCB30 */

/* Selects the projection branch that can load orthographic bounds */
u8 player_preview_projection_override[1] = {0}; /* D_L01_001FCB48 */

/* Enables loading the orthographic projection */
u8 player_preview_use_ortho[1] = {0}; /* D_L01_001FCB49 */

/* Leading byte requests perspective when the override is clear */
u8 player_preview_use_perspective[10] = {
#include "data_inc/D_L01_001FCB4A.inc"
};

/* Model layouts indexed by page and item */
PreviewPage menu_preview_pages[2] = {
#include "data_inc/D_L01_001FEDB8.inc"
};

/* Column index in the selection table */
s32 quick_select_column[1] = {0}; /* D_L01_001FEE58 */

/* Row index in the selection table */
s32 quick_select_row[1] = {0}; /* D_L01_001FEE5C */

/* First value tested before drawing the menu preview */
s32 D_L01_001FEEE8[1] = {0}; /* D_L01_001FEEE8 */

/* Second value tested before drawing the menu preview */
s32 D_L01_001FEEEC[1] = {0}; /* D_L01_001FEEEC */

/* Vertical field of view for the menu preview */
f32 menu_preview_fov[1] = {
#include "data_inc/D_L01_001FEEF0.inc"
};

/* Perspective aspect ratio for the menu preview */
f32 menu_preview_aspect[1] = {
#include "data_inc/D_L01_001FEEF4.inc"
};

/* Near plane of the menu preview perspective */
f32 menu_preview_near[1] = {
#include "data_inc/D_L01_001FEEF8.inc"
};

/* Far plane of the menu preview perspective */
f32 menu_preview_far[1] = {
#include "data_inc/D_L01_001FEEFC.inc"
};

/* Orthographic bounds of the menu preview */
PreviewOrtho menu_preview_ortho[1] = {
#include "data_inc/D_L01_001FEF00.inc"
};

/* Enables extra draw state setup for the menu model */
u8 D_L01_001FEF18[1] = {
#include "data_inc/D_L01_001FEF18.inc"
};

/* Rotation added on each preview draw */
f32 menu_preview_angle_step[1] = {
#include "data_inc/D_L01_001FEF1C.inc"
};

/* Running angle used to build the rotation matrix */
f32 menu_preview_angle[1] = {0}; /* D_L01_001FEF20 */

/* Horizontal pivot offset for the menu model */
f32 menu_preview_pivot_x[1] = {0}; /* D_L01_001FEF24 */

/* Depth offset of the menu model pivot */
f32 menu_preview_pivot_z[1] = {0}; /* D_L01_001FEF28 */

/* Sets the depth of the model position. */
f32 menu_model_preview_z[1] = {0}; /* D_L01_001FEF2C */

/* Pushes an identity projection and suppresses perspective. */
u8 menu_model_preview_reset_projection[1] = {0}; /* D_L01_001FEF30 */

/* Applies the orthographic range after resetting the projection. */
u8 menu_model_preview_use_ortho[1] = {0}; /* D_L01_001FEF31 */

/* Requests perspective when the reset path is off. */
u8 menu_model_preview_use_perspective[10] = {
#include "data_inc/D_L01_001FEF32.inc"
};

/* Maps the lookup result to a player preview part. */
u32 preview_part_ids[8] = {
#include "data_inc/D_L01_0020B478.inc"
};
