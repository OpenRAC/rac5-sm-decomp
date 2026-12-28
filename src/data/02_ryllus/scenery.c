u32 D_L02_0021C46C[1] = {0}; /* D_L02_0021C46C */

/* Effect settings passed with the boulder and effect point. */
u32 boulder_effect_type[6] = {
#include "data_inc/D_L02_0021C470.inc"
};

/* Settings include the visible and hidden durations. */
BoulderSettings boulder_timing[1] = {
#include "data_inc/D_L02_0021C488.inc"
};

/* Distance added or subtracted each statue update. */
f32 statue_distance_step[1] = {
#include "data_inc/D_L02_0021D5EC.inc"
};

/* Upper bound used to clamp statue travel. */
StatueTravelData statue_distance_limit[1] = {
#include "data_inc/D_L02_0021D5F0.inc"
};

/* Handle passed with the wall cutscene cone. */
u32 wall_cutscene_cone_handle[1] = {
#include "data_inc/D_L02_0021D61C.inc"
};

/* Sound played by the wall cutscene. */
u32 wall_cutscene_sound[3] = {
#include "data_inc/D_L02_0021D620.inc"
};

/* Groups of floats copied into triples of pieces. */
f32 debris_template_pieces[96] = {
#include "data_inc/D_L02_002354B0.inc"
};

/* Repeated resource names. */
AssetCategoriesAfter48 D_L02_00235630[1] = {
#include "data_inc/D_L02_00235630.inc"
};

/* Allocation label for the object pool. */
char elevator_rings_allocation_file[38] = {
#include "data_inc/D_L02_00237BA8.inc"
};

u16 D_L02_00237BCE[1] = {0}; /* D_L02_00237BCE */

u32 D_L02_0023A8B4[1] = {0}; /* D_L02_0023A8B4 */

/* Starts with stiffness, damping and the lift spring limit. */
SpringBlock lift_platform_spring[1] = {
#include "data_inc/D_L02_0023A8B8.inc"
};

/* Shown after repeated wall attempts. */
char ryllus_wall_help[17] = {
#include "data_inc/D_L02_0023ABA0.inc"
};

u8 D_L02_0023B4CB[5] = {0}; /* D_L02_0023B4CB */

/* Reference direction for the wall cutscene dot product. */
Vec2 wall_cutscene_direction[1] = {
#include "data_inc/D_L02_0023B4D0.inc"
};

/* Quaternion used to interpolate the camera rotation. */
Vec4 wall_camera_rotation[1] = {
#include "data_inc/D_L02_0023B4D8.inc"
};

/* Position used to compute the step from the object. */
VectorSlot wall_cutscene_destination[1] = {
#include "data_inc/D_L02_0023B4E8.inc"
};

/* First vector supplies the cone position. */
u32 wall_cone_position[34] = {
#include "data_inc/D_L02_0023B4F8.inc"
};

/* Local point transformed to find the debris center. */
VectorSlot debris_piece_center[1] = {0}; /* D_L02_00240498 */

/* Spawn key selected for each debris piece. */
s32 debris_piece_keys[4] = {
#include "data_inc/D_L02_002404A8.inc"
};

/* Parameters passed with the moving debris item. */
u32 debris_piece_update_settings[6] = {
#include "data_inc/D_L02_002404B8.inc"
};

/* Parameters passed with each debris launch direction. */
u32 debris_piece_launch_settings[6] = {
#include "data_inc/D_L02_002404D0.inc"
};

/* Joint selected to position each debris object. */
s32 debris_piece_joints[34] = {
#include "data_inc/D_L02_002404E8.inc"
};
