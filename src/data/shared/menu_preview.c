/* Preview translation and scale by grid row and column and model variant. */
PartPreviewRow weapon_part_placements[3] = {
#include "data_inc/D_L01_00204710.inc"
};

/* First key of the pair validated for the part model. */
s32 part_preview_primary_key[1] = {0}; /* D_L01_00204A18 */

/* Second key of the pair validated for the part model. */
s32 part_preview_secondary_key[1] = {0}; /* D_L01_00204A1C */

/* Field of view for perspective projection. */
f32 part_preview_fov[1] = {
#include "data_inc/D_L01_00204A20.inc"
};

/* Aspect ratio for perspective projection. */
f32 part_preview_aspect[1] = {
#include "data_inc/D_L01_00204A24.inc"
};

/* Near plane for perspective projection. */
f32 part_preview_near[1] = {
#include "data_inc/D_L01_00204A28.inc"
};

/* Far plane for perspective projection. */
f32 part_preview_far[1] = {
#include "data_inc/D_L01_00204A2C.inc"
};

/* Orthographic bounds followed by near and far planes. */
f32 part_preview_ortho_bounds[6] = {
#include "data_inc/D_L01_00204A30.inc"
};

/* Depth applied to the placement offset. */
f32 part_preview_offset_z[1] = {0}; /* D_L01_00204A48 */

/* Enables additional drawing state setup before the part preview. */
u8 D_L01_00204A4C[1] = {
#include "data_inc/D_L01_00204A4C.inc"
};

/* Added to the angle on each draw. */
f32 part_preview_spin_step[1] = {
#include "data_inc/D_L01_00204A50.inc"
};

/* Accumulated angle used to build the rotation matrix. */
f32 part_preview_angle[1] = {0}; /* D_L01_00204A54 */

/* Horizontal translation in the lift matrix. */
f32 part_preview_lift_x[1] = {0}; /* D_L01_00204A58 */

/* Depth translation in the lift matrix. */
f32 part_preview_lift_z[1] = {0}; /* D_L01_00204A5C */

/* Pushes a fresh projection and suppresses perspective. */
u8 part_preview_reset_projection[1] = {0}; /* D_L01_00204A60 */

/* Applies the orthographic bounds after the projection reset. */
u8 part_preview_use_ortho[1] = {0}; /* D_L01_00204A61 */

/* Requests perspective when the projection reset is off. */
u8 part_preview_use_perspective[18] = {
#include "data_inc/D_L01_00204A62.inc"
};
