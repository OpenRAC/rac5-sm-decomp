/* Passed by address to the upgrade preview sound routine. */
DataAddress upgrade_preview_sound[1] = {0}; /* D_L01_001F4564 */

/* Rotation in radians passed to the player preview */
f32 grid_preview_angle[1] = {0}; /* D_L01_001FCAE0 */

/* First value tested before drawing the player preview */
s32 player_preview_primary_state[1] = {0}; /* D_L01_001FCAE4 */

/* Second value tested before drawing the player preview */
s32 player_preview_secondary_state[1] = {0}; /* D_L01_001FCAE8 */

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

u32 D_L01_001FCAFC[1] = {0}; /* D_L01_001FCAFC */

/* Position and scale override for the player model */
PreviewPlacement player_preview_placement[1] = {
#include "data_inc/D_L01_001FCB00.inc"
};

/* Orthographic bounds of the player preview */
PreviewOrtho player_preview_ortho[1] = {
#include "data_inc/D_L01_001FCB10.inc"
};

/* Enables extra draw state setup for the player preview */
u8 player_preview_overlay_enabled[1] = {
#include "data_inc/D_L01_001FCB28.inc"
};

u8 D_L01_001FCB29[3] = {0}; /* D_L01_001FCB29 */

/* Float advanced each time the player preview is drawn */
f32 player_preview_accumulator[1] = {0}; /* D_L01_001FCB2C */

/* Selects the projection branch that can load orthographic bounds */
u8 player_preview_projection_override[1] = {0}; /* D_L01_001FCB48 */

/* Enables loading the orthographic projection */
u8 player_preview_use_ortho[1] = {0}; /* D_L01_001FCB49 */

/* Leading byte requests perspective when the override is clear */
u8 player_preview_use_perspective[10] = {
#include "data_inc/D_L01_001FCB4A.inc"
};

/* Rotation in radians applied to the selected entry preview */
f32 menu_entry_preview_angle[1] = {0}; /* D_L01_001FDB58 */

/* Model layouts indexed by page and item */
PreviewPage menu_preview_pages[2] = {
#include "data_inc/D_L01_001FEDB8.inc"
};

/* First value tested before drawing the menu preview */
s32 quick_select_preview_first_key[1] = {0}; /* D_L01_001FEEE8 */

/* Second value tested before drawing the menu preview */
s32 quick_select_preview_second_key[1] = {0}; /* D_L01_001FEEEC */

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
u8 menu_preview_alpha_pass[1] = {
#include "data_inc/D_L01_001FEF18.inc"
};

u8 D_L01_001FEF19[3] = {0}; /* D_L01_001FEF19 */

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

/* Supplies the translation components of the model matrix. */
Vec3 armor_preview_translation[1] = {
#include "data_inc/D_L01_00202C88.inc"
};

/* Input rotates the preview and wraps the angle in radians. */
f32 shop_preview_angle[1] = {0}; /* D_L01_00202C98 */

/* Enables an additional rectangle draw before the armor preview. */
u8 armor_preview_alpha_pass[1] = {
#include "data_inc/D_L01_00202C9C.inc"
};

u8 D_L01_00202C9D[3] = {0}; /* D_L01_00202C9D */

/* Advanced on each armor preview draw. */
f32 armor_preview_phase[1] = {0}; /* D_L01_00202CA0 */

u32 D_L01_00202CA4[1] = {0}; /* D_L01_00202CA4 */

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

/* First record key checked before drawing the model. */
s32 preview_primary_key[1] = {0}; /* D_L01_002045B4 */

/* Second record key checked before drawing the model. */
s32 preview_secondary_key[1] = {0}; /* D_L01_002045B8 */

/* Selects a different drawing path for the alternate key lookup. */
u8 preview_uses_fixed_keys[1] = {0}; /* D_L01_002045BC */

/* Enables extra drawing state setup before the model. */
u8 preview_model_alpha_pass[1] = {
#include "data_inc/D_L01_002045BD.inc"
};

u16 D_L01_002045BE[1] = {0}; /* D_L01_002045BE */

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
FloatSettingBlock preview_model_depth[1] = {
#include "data_inc/D_L01_002045D0.inc"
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
u8 part_preview_alpha_pass[1] = {
#include "data_inc/D_L01_00204A4C.inc"
};

u8 D_L01_00204A4D[3] = {0}; /* D_L01_00204A4D */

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

/* Maps the lookup result to a player preview part. */
u32 preview_part_ids[8] = {
#include "data_inc/D_L01_0020B478.inc"
};

/* Sound selection and variant choose the preview transform. */
SoundPreviewSet sound_preview_sets[14] = {
#include "data_inc/D_L01_0020D350.inc"
};

/* First field shifts the frame threshold for emission. */
MenuPreviewEmitter menu_preview_emitter[1] = {
#include "data_inc/D_L01_0020D668.inc"
};

/* Leading vector passed to the preview effect. */
UpgradePositionStorage upgrade_preview_position[1] = {
#include "data_inc/D_L01_0020D688.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_12_data[16] = {
#include "data_inc/D_L01_00213338.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_10_data[16] = {
#include "data_inc/D_L01_00213378.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_8_data[16] = {
#include "data_inc/D_L01_002133B8.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_5_data[16] = {
#include "data_inc/D_L01_002133F8.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_4_data[16] = {
#include "data_inc/D_L01_00213438.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_3_data[16] = {
#include "data_inc/D_L01_00213478.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_14_data[16] = {
#include "data_inc/D_L01_002134B8.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_1_data[16] = {
#include "data_inc/D_L01_002134F8.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_23_data[16] = {
#include "data_inc/D_L01_00213538.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_21_data[16] = {
#include "data_inc/D_L01_00213578.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_22_data[16] = {
#include "data_inc/D_L01_002135B8.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_20_data[16] = {
#include "data_inc/D_L01_002135F8.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_18_data[16] = {
#include "data_inc/D_L01_00213638.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_17_data[16] = {
#include "data_inc/D_L01_00213678.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_16_data[16] = {
#include "data_inc/D_L01_002136B8.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_15_data[16] = {
#include "data_inc/D_L01_002136F8.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_7_data[16] = {
#include "data_inc/D_L01_00213738.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_11_data[16] = {
#include "data_inc/D_L01_00213778.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_32_data[16] = {
#include "data_inc/D_L01_002137B8.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_9_data[16] = {
#include "data_inc/D_L01_002137F8.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_13_data[16] = {
#include "data_inc/D_L01_00213838.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_2_data[16] = {
#include "data_inc/D_L01_00213878.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_0_data[16] = {
#include "data_inc/D_L01_002138B8.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_27_data[16] = {
#include "data_inc/D_L01_002138F8.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_28_data[16] = {
#include "data_inc/D_L01_00213938.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_26_data[16] = {
#include "data_inc/D_L01_00213978.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_31_data[16] = {
#include "data_inc/D_L01_002139B8.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_30_data[16] = {
#include "data_inc/D_L01_002139F8.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_29_data[16] = {
#include "data_inc/D_L01_00213A38.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_6_data[16] = {
#include "data_inc/D_L01_00213A78.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_19_data[16] = {
#include "data_inc/D_L01_00213AB8.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_25_data[16] = {
#include "data_inc/D_L01_00213AF8.inc"
};

/* Text entry setup installs this data pointer after initializing the entry. */
u32 text_entry_24_data[] = {
#include "data_inc/D_L01_00213B38.inc"
};

char default_level_text_entry[8] = {
#include "data_inc/D_L01_0021A128.inc"
};

/* Reset writes this address into the last word of successive text entries. */
u32 text_entry_reset_table[] = {
#include "data_inc/D_L01_0021A728.inc"
};
