/* Extra argument passed with the primary handle after the slot loop. */
u32 level_mesh_bone_mask[1] = {
#include "data_inc/D_L01_001EF2B4.inc"
};

/* Display update saves this value and passes it back after processing the mode. */
u32 saved_joint_buffer_usage[1] = {0}; /* D_L01_001EF3F4 */

/* Enables an extra view pass using the current camera. */
u8 draw_static_objects[1] = {
#include "data_inc/D_L01_001EF409.inc"
};

/* Gates calls between draw layers in the view renderer. */
u8 draw_queued_meshes[1] = {
#include "data_inc/D_L01_001EF40A.inc"
};

/* Enables the extra call after processing the flagged slots. */
u8 draw_level_mesh[1] = {
#include "data_inc/D_L01_001EF40B.inc"
};

/* Frame update sets this flag before the guarded render stages. */
u8 draw_player_shadow_passes[1] = {
#include "data_inc/D_L01_001EF40C.inc"
};

/* View rendering saves the query result for later passes. */
s32 view_mesh_bone_mask[1] = {
#include "data_inc/D_L01_001EF424.inc"
};

u32 D_L01_001EF428[1] = {0}; /* D_L01_001EF428 */

/* Counts down before the exit fade starts. */
s32 level_exit_fade_delay[1] = {0}; /* D_L01_001EF42C */

/* Selects the attachment matrix for several modes. */
s32 primary_attachment_matrix_key[1] = {
#include "data_inc/D_L01_001F4704.inc"
};

/* Looks up the offset matrix for the secondary attachment. */
s32 secondary_attachment_matrix_key[1] = {
#include "data_inc/D_L01_001F4708.inc"
};

/* Selects the fallback matrix for other attachment modes. */
s32 default_attachment_matrix_key[1] = {
#include "data_inc/D_L01_001F470C.inc"
};

/* Selects the alternate matrix for two attachment modes. */
s32 alternate_attachment_matrix_key[1] = {
#include "data_inc/D_L01_001F4710.inc"
};

/* Used to look up the source matrix for hand attachments. */
u32 hand_attachment_matrix_key[1] = {
#include "data_inc/D_L01_001F4714.inc"
};

/* Blend argument for the state animation. */
f32 player_state_animation_blend[1] = {
#include "data_inc/D_L01_001F4740.inc"
};

/* Controls an extra call during oriented sprite submission. */
u8 oriented_sprite_draw_enabled[8] = {
#include "data_inc/D_L01_001F60E4.inc"
};

/* Setup inserts the resource index into the sprite drawing key. */
u32 sparkle_sprite_key[1] = {
#include "data_inc/D_L01_001F60F0.inc"
};

/* Index of the next effect draw record */
s32 effect_draw_index[1] = {0}; /* D_L01_001F6104 */

/* A higher value resets the effect draw index */
u32 effect_draw_watermark[3] = {
#include "data_inc/D_L01_001F6108.inc"
};

/* Number of entries in the screen fade list */
u32 screen_fade_count[1] = {0}; /* D_L01_001F6118 */

/* First word points to the clip planes used for visibility tests. */
u32 current_clip_planes[] = {
#include "data_inc/D_L01_001F6140.inc"
};

/* Index of the next free draw entry */
u32 object_draw_entry_count[1] = {0}; /* D_L01_001F6168 */

/* Third argument to the object mesh draw call */
u32 object_mesh_detail[1] = {0}; /* D_L01_001F6170 */

u32 D_L01_001F6174[1] = {0}; /* D_L01_001F6174 */

/* Matrix loaded for object drawing */
MatrixBlock object_draw_matrix[1] = {
#include "data_inc/D_L01_001F6178.inc"
};

/* First vector sent to the sprite display list */
Vec4 sprite_first_vector[1] = {
#include "data_inc/D_L01_001F61C0.inc"
};

/* Second vector sent to the sprite display list */
Vec4 sprite_second_vector[1] = {0}; /* D_L01_001F61D0 */

/* Color passed with the sprite vertices */
u32 sprite_vertex_color[1] = {
#include "data_inc/D_L01_001F61E0.inc"
};

/* Set on the first marker pass */
u8 nearby_marker_draw_flag[1] = {0}; /* D_L01_001F61E8 */

/* First float caps the range of each shrub */
ShrubRange shrub_draw_limit[1] = {
#include "data_inc/D_L01_001F621C.inc"
};

/* First word counts queued static objects */
u32 static_draw_count[4] = {
#include "data_inc/D_L01_001F622C.inc"
};

/* Color written while setting up static mesh blending */
u32 static_mesh_draw_color[1] = {
#include "data_inc/D_L01_001F623C.inc"
};

/* Written after resetting the render state */
s32 queued_mesh_draw_state[1] = {
#include "data_inc/D_L01_001F6244.inc"
};

/* Changes the highest visibility class to the next lower class */
u8 static_mesh_reduce_visibility[1] = {0}; /* D_L01_001F6248 */

/* Clears the mesh highlight when set */
u8 static_mesh_disable_highlight[1] = {0}; /* D_L01_001F6249 */

u16 D_L01_001F624A[3] = {0}; /* D_L01_001F624A */

/* First word incremented by the static mesh renderer */
s32 static_mesh_draw_count[3] = {
#include "data_inc/D_L01_001F6250.inc"
};

/* Leading byte toggled during the shadow pass */
u8 view_render_option[8] = {
#include "data_inc/D_L01_001F626C.inc"
};

/* Base pointer for bone matrices indexed by joint */
u32 bone_world_matrix[1] = {
#include "data_inc/D_L01_001F6274.inc"
};

/* Upper bound of the animation buffer search */
u32 animation_buffer_count[1] = {0}; /* D_L01_001F6278 */

/* Largest cursor seen when swapping joint buffers */
u32 joint_buffer_space_used_max[1] = {0}; /* D_L01_001F627C */

/* Offset advanced by aligned joint buffer allocations */
u32 joint_buffer_space_used[1] = {0}; /* D_L01_001F6280 */

/* Toggles when the joint matrix buffers swap */
s32 joint_matrix_active_buffer[1] = {0}; /* D_L01_001F6284 */

/* Limit checked before reserving joint buffer space */
u32 joint_matrix_buffer_size[1] = {
#include "data_inc/D_L01_001F6288.inc"
};

/* Alpha used by shrubs and static meshes */
f32 static_geometry_alpha[1] = {
#include "data_inc/D_L01_001F629C.inc"
};

/* Enables an extra branch during light merging */
u8 merge_light_directions[1] = {0}; /* D_L01_001F62A0 */

u8 D_L01_001F62A1[7] = {0}; /* D_L01_001F62A1 */

/* Fallback direction copied for the shadow camera */
Vec3 shadow_fallback_direction[1] = {
#include "data_inc/D_L01_001F62A8.inc"
};

u32 D_L01_001F62B4[1] = {0}; /* D_L01_001F62B4 */

/* Look at point computed from the eye and lift */
VectorSlot shadow_camera_target[1] = {0}; /* D_L01_001F62B8 */

/* Camera position used for static mesh distance tests */
Vec3 shadow_reference_point[1] = {0}; /* D_L01_001F62C8 */

/* Packed color unpacked into ambient light channels */
u32 light_ambient[1] = {
#include "data_inc/D_L01_001F62D4.inc"
};

/* Set after updating the shadow camera matrices */
u8 shadow_camera_ready[1] = {
#include "data_inc/D_L01_001F62D8.inc"
};

u8 D_L01_001F62D9[3] = {0}; /* D_L01_001F62D9 */

/* Handle acquired at light setup and used to draw markers */
s32 shadow_blob_handle[1] = {
#include "data_inc/D_L01_001F62DC.inc"
};

/* Number of point lights available for selection */
u32 dynamic_point_light_count[1] = {0}; /* D_L01_001F62E0 */

/* Probably the directional light count cleared with the point light count */
s32 dynamic_directional_light_count[1] = {0}; /* D_L01_001F62E4 */

/* Probably the spot light count cleared with the point light count */
s32 dynamic_spot_light_count[1] = {0}; /* D_L01_001F62E8 */

/* Leading pointer used to transform light directions */
AddressBlock28 light_transform[1] = {
#include "data_inc/D_L01_001F62EC.inc"
};

/* First source vector for the direction matrix */
Vec4 light_direction_first[1] = {
#include "data_inc/D_L01_001F6308.inc"
};

/* Second source vector for the direction matrix */
Vec4 light_direction_second[1] = {
#include "data_inc/D_L01_001F6318.inc"
};

/* First color vector copied into the lighting matrix */
Vec4 light_color_first[1] = {
#include "data_inc/D_L01_001F6328.inc"
};

/* Second color vector copied into the lighting matrix */
LightColorBlock light_color_second[1] = {
#include "data_inc/D_L01_001F6338.inc"
};

/* Initial command address saved at the start of the lighting pass */
s32 light_packet_buffer[1] = {0}; /* D_L01_001F634C */

/* Pointer advanced to the next lighting command */
u32 light_packet_ptr[1] = {0}; /* D_L01_001F6350 */

/* Remaining space reduced by the aligned command size */
s32 light_packet_buffer_space_left[1] = {0}; /* D_L01_001F6354 */

/* Saved cursor used to measure command size */
u32 light_packet_start[1] = {0}; /* D_L01_001F6358 */

/* Receives the first element of the world matrix */
f32 light_mesh_scale_value[1] = {
#include "data_inc/D_L01_001F635C.inc"
};

/* Dot product threshold used in light selection */
f32 light_dot_threshold[1] = {
#include "data_inc/D_L01_001F6360.inc"
};

/* First float weights the shadow camera blend */
ShadowBlend shadow_blend_weight[1] = {
#include "data_inc/D_L01_001F6364.inc"
};

/* First word toggles the bank used for packed addresses */
s32 packed_buffer_selector[2] = {
#include "data_inc/D_L01_001F637C.inc"
};

/* First byte cleared with the slot tables */
u8 mesh_queue_reset_flag[16] = {
#include "data_inc/D_L01_001F6384.inc"
};

/* Number of materials registered for scrolling updates */
u32 material_update_count[1] = {0}; /* D_L01_001F63CC */

/* Saved and replaced by the object tint during drawing */
u32 current_dynamic_color[1] = {
#include "data_inc/D_L01_001F63D0.inc"
};

/* Saved and replaced by the object shade during drawing */
u32 current_ambient_color[1] = {
#include "data_inc/D_L01_001F63D4.inc"
};

/* Render state flag set for planar mirrors */
u8 invert_render_state[1] = {0}; /* D_L01_001F63D8 */

/* Gates a material flag test */
u8 material_ignore_bloom[1] = {0}; /* D_L01_001F63D9 */

u16 D_L01_001F63DA[1] = {0}; /* D_L01_001F63DA */

/* State reapplied by the view and menu renderers */
s32 saved_render_state[1] = {0}; /* D_L01_001F63DC */

/* First word changed around held item drawing */
s32 held_item_draw_pass[] = {
#include "data_inc/D_L01_001F63E0.inc"
};

/* Size passed to the orthographic shadow camera */
f32 shadow_projection_size[1] = {
#include "data_inc/D_L01_001F63F4.inc"
};

/* Lift passed to the shadow camera */
f32 shadow_camera_lift[1] = {
#include "data_inc/D_L01_001F63F8.inc"
};

u32 D_L01_001F63FC[1] = {0}; /* D_L01_001F63FC */

/* Matrix loaded during shadow drawing */
Matrix shadow_pass_matrix[1] = {
#include "data_inc/D_L01_001F6400.inc"
};

/* First word gives the size for both initial texture registrations. */
s32 grey_texture_size[4] = {
#include "data_inc/D_L01_001F64A0.inc"
};

u8 grey_texture_data[596] = {
#include "data_inc/D_L01_001F64B0.inc"
};

u32 D_L01_001F6704[3] = {0}; /* D_L01_001F6704 */

/* Scale and offset occupy consecutive float pairs. Some placements include the dirty flag. */
u32 texture_transform[] = {
#include "data_inc/D_L01_001F6710.inc"
};

/* Set after changing the texture transform. */
u8 texture_transform_dirty[1] = {
#include "data_inc/D_L01_001F6720.inc"
};

u8 D_L01_001F6721[3] = {0}; /* D_L01_001F6721 */

u32 D_L01_001F6724[1] = {0}; /* D_L01_001F6724 */

/* Packed color saved by the graphics color setter. */
u32 gu_current_color[1] = {0}; /* D_L01_001F6728 */

/* Frame timestamp subtracted from the graphics completion time. */
u32 gpu_time_start[2] = {0}; /* D_L01_001F6738 */

/* Circular index for frame timing samples. */
u32 stat_frame_index[1] = {0}; /* D_L01_001F6740 */

/* Previous timing sample index saved at frame end. */
s32 stat_last_frame[1] = {0}; /* D_L01_001F6744 */

/* Latest display list usage reported on graphics completion. */
u32 stat_last_dlist_usage[1] = {0}; /* D_L01_001F6748 */

/* Largest display list usage reported on graphics completion. */
u32 stat_max_dlist_usage[1] = {0}; /* D_L01_001F674C */

/* Matrix loaded for the final frame draw. */
Matrix end_frame_matrix[1] = {
#include "data_inc/D_L01_001F6770.inc"
};

u8 D_L01_001F67B0[1] = {0}; /* D_L01_001F67B0 */

/* Blend bit used in the tag for textured rectangles. */
u8 system_blend_enabled[1] = {
#include "data_inc/D_L01_001F67B1.inc"
};

u16 D_L01_001F67B2[7] = {0}; /* D_L01_001F67B2 */

/* Quadword submitted before uploading microcode. */
u32 microcode_setup_packet[4] = {
#include "data_inc/D_L01_001F67C0.inc"
};

/* Quadword submitted for sprites and indexed strips */
u32 draw_list_tag[4] = {
#include "data_inc/D_L01_001F67D0.inc"
};

/* The microcode selector indexes upload addresses. */
DataAddress microcode_table[23] = {0}; /* D_L01_001F67E0 */

u32 D_L01_001F683C[1] = {0}; /* D_L01_001F683C */

/* Counter passed to the frame swap and incremented afterwards. */
s32 frame_swap_count[1] = {0}; /* D_L01_001F6840 */

/* Packet addresses indexed by matrix slot. */
s32 matrix_addresses[] = {
#include "data_inc/D_L01_001F6848.inc"
};

/* Fixed command packet copied before the quad coordinates */
QuadModePacket textured_quad_packet[1] = {
#include "data_inc/D_L01_001F6880.inc"
};

/* First texture handle created at texture manager setup. */
s32 texmgr_default_texture[1] = {0}; /* D_L01_001F6894 */

/* Second texture handle created from the same source. */
s32 texmgr_grey_texture[1] = {0}; /* D_L01_001F6898 */

/* Enables the high index bit when selecting a texture. */
u8 double_textures_enabled[1] = {0}; /* D_L01_001F689C */

u8 D_L01_001F689D[3] = {0}; /* D_L01_001F689D */

/* Next texture index and upper bound for texture searches. */
s32 texmgr_next_texture[1] = {0}; /* D_L01_001F68A0 */

u32 D_L01_001F68A4[1] = {0}; /* D_L01_001F68A4 */

/* First byte selects antialiasing when the first vertex is opaque. */
u8 try_antialias[] = {
#include "data_inc/D_L01_001F68A8.inc"
};

/* Flag updated from the recent frame rates using separate set and clear tests */
u8 frame_rate_hysteresis[1] = {
#include "data_inc/D_L01_001F68BC.inc"
};

u8 D_L01_001F68BD[3] = {0}; /* D_L01_001F68BD */

/* Selects a slot in the circular frame sample table */
u32 frame_sample_index[1] = {0}; /* D_L01_001F68C0 */

/* First word compared with the latest frame reading before being replaced */
s32 frame_previous_reading[4] = {
#include "data_inc/D_L01_001F68C4.inc"
};

/* First word points to the fade controlling sound volume. */
u32 shared_fade_owner[] = {
#include "data_inc/D_L01_001F68D4.inc"
};

/* Replaces the requested item before drawing. */
u32 sprite_item_override[1] = {
#include "data_inc/D_L01_001F71C4.inc"
};

/* Replaces the sprite list index when set. */
u32 sprite_list_override[1] = {
#include "data_inc/D_L01_001F71C8.inc"
};

/* Texture whose width is saved during picker setup. */
s32 picker_texture_handle[1] = {0}; /* D_L01_001FBA88 */

u32 D_L01_001FBA8C[61] = {0}; /* D_L01_001FBA8C */

/* Value passed to the graphics setter when drawing a sprite item. */
u32 sprite_draw_color[1] = {
#include "data_inc/D_L01_001FBDE0.inc"
};

/* Start address used to find numbered sprite items. */
u32 sprite_bank_address[1] = {0}; /* D_L01_001FBE0C */

/* Split into whole and fractional parts for display */
f32 travel_display_value[1] = {0}; /* D_L01_001FC160 */

/* Base text color for each help slot */
u32 help_slot_color[2] = {
#include "data_inc/D_L01_001FC2C8.inc"
};

/* Sprite drawn on the left of each help box */
s32 help_left_sprite[2] = {0}; /* D_L01_001FC2E8 */

/* Sprite drawn on the right of each help box */
s32 help_right_sprite[2] = {0}; /* D_L01_001FC2F0 */

/* Per player override for the weapon display state */
s32 weapon_display_mode[2] = {0}; /* D_L01_001FC7C0 */

/* Clears the display override on expiry */
s32 weapon_display_timer[2] = {0}; /* D_L01_001FC7D0 */

/* Gadget slot saved for change detection */
s32 weapon_display_last_slot[2] = {0}; /* D_L01_001FC9A0 */

/* Gadget bank saved for change detection */
s32 weapon_display_last_bank[2] = {0}; /* D_L01_001FC9A8 */

/* Counts down before switching slots and up after the switch. */
s32 level_select_blend_step[1] = {
#include "data_inc/D_L01_001FEF6C.inc"
};

/* Divides the current step to interpolate position and size. */
s32 level_select_blend_length[1] = {
#include "data_inc/D_L01_001FEF70.inc"
};

/* Holds the address of the loaded picture before conversion. */
u32 planet_screen_image_address[1] = {0}; /* D_L01_001FEF74 */

/* Supplies the selected archive entry size to the image loader. */
u32 planet_screen_image_size[1] = {0}; /* D_L01_001FEF78 */

/* Receives the image drawn behind the level selection. */
u32 planet_screen_image[1] = {0}; /* D_L01_001FEF7C */

/* Index used for the current archive request. */
s32 planet_screen_loading_slot[1] = {
#include "data_inc/D_L01_001FEF80.inc"
};

/* Selection requested by the level menu. */
s32 planet_screen_requested_slot[1] = {
#include "data_inc/D_L01_001FEF84.inc"
};

/* Points to the archive used for individual picture requests. */
u32 planet_screen_picture_pak[1] = {0}; /* D_L01_001FEF88 */

/* Limits the archive header and selected picture together. */
u32 planet_screen_picture_capacity[1] = {0}; /* D_L01_001FEF8C */

/* Base address added to the initial archive offsets. */
u32 planet_screen_base_pak[1] = {0}; /* D_L01_001FEF90 */

/* Receives the part of the archive read separately. */
u32 planet_screen_split_buffer[1] = {0}; /* D_L01_001FEF94 */

/* Maps the selected slot to an archive entry. */
u8 planet_screen_entry_by_slot[16] = {
#include "data_inc/D_L01_001FEF98.inc"
};

/* Selects the next step of the asynchronous loader. */
s32 planet_screen_load_state[1] = {0}; /* D_L01_001FEFF8 */

/* Used to read the archive and poll its status. */
u32 planet_screen_file_handle[1] = {
#include "data_inc/D_L01_001FEFFC.inc"
};

/* Color passed to the image draw calls. */
s32 level_select_image_color[1] = {
#include "data_inc/D_L01_001FF004.inc"
};

/* Stores the allocation passed to panel setup. */
DataAddress description_draw_buffer[1] = {0}; /* D_L01_0020039C */

/* Holds the allocation address supplied to panel setup. */
AddressBlock12 item_set_draw_buffer[1] = {
#include "data_inc/D_L01_00201C3C.inc"
};

/* Updated by both fade directions. */
f32 item_set_fade[1] = {
#include "data_inc/D_L01_00202C4C.inc"
};

/* Passed to both fade helpers. */
f32 item_set_fade_step[1] = {
#include "data_inc/D_L01_00202C94.inc"
};

/* Holds the allocation passed to panel setup. */
DataAddress collection_draw_buffer[1] = {0}; /* D_L01_00202E10 */

/* Supplies bounds and geometry for world collision tests. */
u32 world_collision_mesh[1] = {0}; /* D_L01_00206D9C */

/* Bounds the search through surface entries. */
u32 surface_table_count[1] = {0}; /* D_L01_00206DA0 */

/* Prevents repeating texture slot allocation. */
u8 texture_slots_setup_started[1] = {0}; /* D_L01_00207089 */

/* First byte set after allocating all texture slots. */
u8 texture_slots_ready[10] = {
#include "data_inc/D_L01_0020708A.inc"
};

/* Submitted with the halo quad. */
u32 blaster_card_halo_descriptor[1] = {
#include "data_inc/D_L01_00207218.inc"
};

/* Packed texture for the larger shot glow. */
u32 crossbow_large_glow_texture[1] = {
#include "data_inc/D_L01_00207554.inc"
};

/* Packed texture for the smaller shot glow. */
u32 crossbow_small_glow_texture[1] = {
#include "data_inc/D_L01_00207558.inc"
};

/* Texture for the blended glow. */
s32 flame_blended_glow_texture[1] = {
#include "data_inc/D_L01_00207914.inc"
};

/* Texture for the outer glow. */
s32 flame_outer_glow_texture[1] = {
#include "data_inc/D_L01_00207918.inc"
};

/* Texture for the inner glow. */
s32 flame_inner_glow_texture[1] = {
#include "data_inc/D_L01_0020791C.inc"
};

/* Ring and segment counts for each procedural mesh. */
MeshRingSettings mesh_ring_settings[2] = {
#include "data_inc/D_L01_00207BD8.inc"
};

/* Position copied before emitting the first sprite. */
Vec3 first_sprite_position[1] = {0}; /* D_L01_00207F80 */

u32 D_L01_00207F8C[1] = {0}; /* D_L01_00207F8C */

/* Texture setup and emission share this first sprite description. */
SpriteEmissionSettings first_sprite_effect[1] = {
#include "data_inc/D_L01_00207F90.inc"
};

/* Position copied before emitting the second sprite. */
Vec3 second_sprite_position[1] = {0}; /* D_L01_00207FE0 */

u32 D_L01_00207FEC[1] = {0}; /* D_L01_00207FEC */

/* Texture setup and emission share this second sprite description. */
SpriteEmissionSettings second_sprite_effect[1] = {
#include "data_inc/D_L01_00207FF0.inc"
};

/* Resource resolved for waterfall drawing. */
u32 waterfall_draw_handle[1] = {
#include "data_inc/D_L01_002085D4.inc"
};

/* Initial shield color and second interpolation endpoint. */
u32 shield_charger_initial_color[1] = {
#include "data_inc/D_L01_00208C68.inc"
};

/* First color in the charge interpolation. */
u32 shield_charger_base_color[1] = {
#include "data_inc/D_L01_00208C6C.inc"
};

/* Second endpoint for the trail end color. */
u32 charge_trail_second_color[1] = {
#include "data_inc/D_L01_00208C70.inc"
};

/* First endpoint for the trail end color. */
u32 charge_trail_first_color[1] = {
#include "data_inc/D_L01_00208C74.inc"
};

/* Packed word patched during effect setup. */
u32 shock_rocket_sprite_descriptor[1] = {
#include "data_inc/D_L01_00208C7C.inc"
};

/* First argument of the first wave drawing setup call. */
f32 wave_surface_scale_u[1] = {
#include "data_inc/D_L01_00208C84.inc"
};

/* Second argument of the first wave drawing setup call. */
f32 wave_surface_scale_v[1] = {
#include "data_inc/D_L01_00208C88.inc"
};

/* First argument of the second wave drawing setup call. */
f32 wave_surface_offset_u[1] = {0}; /* D_L01_00208C8C */

/* Leading float passed second to the other wave setup call. */
TextureOffsetStorage wave_surface_offset_v[1] = {
#include "data_inc/D_L01_00208C90.inc"
};

/* Selects one of five samples before advancing. */
u32 wave_surface_sample_index[4] = {
#include "data_inc/D_L01_00208C98.inc"
};

/* First packed texture patched for rocket drawing. */
u32 shock_rocket_first_texture[1] = {
#include "data_inc/D_L01_00208D00.inc"
};

/* Second packed texture patched for rocket drawing. */
u32 shock_rocket_second_texture[] = {
#include "data_inc/D_L01_00208D04.inc"
};

/* Sprite setup patches the leading texture word. */
u32 sprite_texture[4] = {
#include "data_inc/D_L01_00208D98.inc"
};

/* Accumulated time used in the horizontal placement formula. */
f32 scenery_position_time[2] = {
#include "data_inc/D_L01_00208F88.inc"
};

/* Time divisor for linear horizontal texture motion. */
f32 scenery_u_scroll_divisor[1] = {
#include "data_inc/D_L01_00208F90.inc"
};

/* Time divisor for the horizontal cosine term. */
f32 scenery_u_cosine_divisor[1] = {
#include "data_inc/D_L01_00208F94.inc"
};

/* Time divisor for linear vertical texture motion. */
f32 scenery_v_scroll_divisor[1] = {
#include "data_inc/D_L01_00208F98.inc"
};

/* Leading float divides time in the vertical sine term. */
u32 scenery_v_sine_divisor[4] = {
#include "data_inc/D_L01_00208F9C.inc"
};

/* Particle setup passes this buffer with a packed texture. */
ParticleFadeSettings object_particle_fade[1] = {
#include "data_inc/D_L01_00208FC8.inc"
};

/* Packed texture used when obtaining trail vertices. */
u32 trail_vertex_texture[1] = {
#include "data_inc/D_L01_0020941C.inc"
};

/* Packed texture passed to the trail glow. */
u32 trail_glow_texture[1] = {
#include "data_inc/D_L01_00209420.inc"
};

/* Setup patches the packed word before use. */
u32 trail_particle_first_texture[1] = {
#include "data_inc/D_L01_00209424.inc"
};

/* Setup patches the leading packed word before use. */
u32 trail_particle_second_texture[] = {
#include "data_inc/D_L01_00209428.inc"
};

/* Jump table of a switch in UpdateDisplayAndMode. */
u32 switch_update_display_and_mode[10] = {
#include "data_inc/D_L01_0020C270.inc"
};

/* Context passed to both setup calls. */
RecordMatrixWithResources record_matrix[1] = {
#include "data_inc/D_L01_0020CF90.inc"
};

/* Health sprite drawing takes the leading float after the health fraction. */
TorsoDrawWithResources electro_torso_draw[1] = {
#include "data_inc/D_L01_0020DA2C.inc"
};

/* The draw queue copies the leading vector as white. */
u32 white_vector[] = {
#include "data_inc/D_L01_0020DCC0.inc"
};

/* Compared with water height minus the probe height. */
f32 hover_water_height_threshold[1] = {
#include "data_inc/D_L01_0020DE58.inc"
};

/* Compared by key with the ground material name. */
char ground_material_lookup_name[5] = {
#include "data_inc/D_L01_0020E3B0.inc"
};

/* Indexed floats at the start are scaled by weight. */
PoseBlendStorage pose_blend[1] = {
#include "data_inc/D_L01_0020E968.inc"
};

/* A color index selects the blend target at the start. */
u32 player_part_color[38] = {
#include "data_inc/D_L01_0020EC78.inc"
};

/* The leading value is used in object updates and alpha decay. */
PathFadeStorage path_animal_fade_step[1] = {
#include "data_inc/D_L01_0020F398.inc"
};

/* Mode one supplies this pointer when appending an entry. */
ScreenFadeRateSlot screen_fade_rates_1[1] = {
#include "data_inc/D_L01_0020F860.inc"
};

/* Mode two supplies this pointer when appending an entry. */
ScreenFadeRateSlot screen_fade_rates_2[1] = {
#include "data_inc/D_L01_0020F870.inc"
};

/* Mode zero supplies this pointer when appending an entry. */
ScreenFadeRateStorage screen_fade_rates_0[1] = {
#include "data_inc/D_L01_0020F880.inc"
};

/* First local vector copied for body drawing. */
VectorSlot body_draw_first_vector[1] = {
#include "data_inc/D_L01_0020FAD0.inc"
};

/* Second local vector copied for body drawing. */
VectorSlot body_draw_second_vector[1] = {
#include "data_inc/D_L01_0020FAE0.inc"
};

/* Third local vector copied for body drawing. */
VectorSlot body_draw_third_vector[1] = {
#include "data_inc/D_L01_0020FAF0.inc"
};

/* Tint copied when drawing the body with color. */
Vec4 body_draw_tint[1] = {
#include "data_inc/D_L01_0020FB00.inc"
};

/* Starts with the guide vector for a ground sprite. */
GroundGuideStorage ground_sprite_guide[1] = {
#include "data_inc/D_L01_0020FB10.inc"
};

/* Immediate mesh rendering copies the leading vector. */
TieVectorStorage tie_mesh_second_constant[1] = {
#include "data_inc/D_L01_0020FD40.inc"
};

/* First vector copied into the light setup. */
VectorSlot light_block_first_vector[1] = {
#include "data_inc/D_L01_0020FFC0.inc"
};

/* Second vector copied into the light setup. */
VectorSlot light_block_second_vector[1] = {
#include "data_inc/D_L01_0020FFD0.inc"
};

/* Factor copied when uploading a light block. */
Vec4 light_block_factor[1] = {
#include "data_inc/D_L01_0020FFE0.inc"
};

/* Shadow camera setup reads the initial up vector. */
CameraUpStorage shadow_camera_default_up[1] = {
#include "data_inc/D_L01_0020FFF0.inc"
};

/* Starts with the tag copied for sorted sprite batches. */
SpriteConstantStorage sprite_batch_packet_constant[1] = {
#include "data_inc/D_L01_00210090.inc"
};

/* The initial keys are paired with indices and sorted. */
PaletteKeyStorage palette_sort_keys[1] = {
#include "data_inc/D_L01_00210218.inc"
};

/* Vertex size indexed by format. */
u32 g_draw_vertSize[10] = {
#include "data_inc/D_L01_00210978.inc"
};

/* The draw code selects vertex alignment by format. */
u32 g_draw_vertAlign[10] = {
#include "data_inc/D_L01_002109A0.inc"
};

/* Allocation site for material packet buffers. */
char material_packet_alloc_file[16] = {
#include "data_inc/D_L01_002109C8.inc"
};

/* First vector copied during packet construction. */
Vec4 material_packet_first_vector[1] = {
#include "data_inc/D_L01_002109D8.inc"
};

/* Copied as a graphics tag when building packets. */
u32 material_packet_tag[4] = {
#include "data_inc/D_L01_002109E8.inc"
};

/* Pairs of words read as wide settings through blend indices. */
BlendSetting draw_blend_settings[8] = {
#include "data_inc/D_L01_002109F8.inc"
};

/* Selects two blend settings for the draw layer. */
SignedPair draw_blend_pairs[9] = {
#include "data_inc/D_L01_00210A38.inc"
};

/* Primitive selected by batch shape. */
u32 draw_shape_primitives[4] = {
#include "data_inc/D_L01_00210A80.inc"
};

/* Material passed by address to the packet builder. */
PacketMaterial default_packet_material[1] = {
#include "data_inc/D_L01_00210A90.inc"
};

/* Source file passed when allocating texture tags. */
char texture_manager_alloc_source[34] = {
#include "data_inc/D_L01_00210F98.inc"
};

/* Allocation site for aligned storage. */
char vram_aligned_alloc_source[24] = {
#include "data_inc/D_L01_00211058.inc"
};

/* Jump table of a switch in GetBufferIndex. */
u32 switch_get_buffer_index_2[10] = {
#include "data_inc/D_L01_002111E0.inc"
};

/* Opened at the start of planet picture loading. */
char planet_screen_pack_path[23] = {
#include "data_inc/D_L01_00212C48.inc"
};

/* Jump table of a switch in UpdatePlanetScreenLoader. */
u32 switch_update_planet_screen_loader[13] = {
#include "data_inc/D_L01_00212C80.inc"
};

/* Jump table of a switch in UpdateTimedFade. */
u32 switch_update_timed_fade[6] = {
#include "data_inc/D_L01_00214B30.inc"
};

PaletteRow palette_first_row[1] = {
#include "data_inc/D_L01_00216198.inc"
};

/* The renderer packs palette indices with the values for each layer. */
PaletteRow palette_rows[35] = {
#include "data_inc/D_L01_002161BC.inc"
};

PaletteRow palette_last_row[1] = {
#include "data_inc/D_L01_002166A8.inc"
};

u32 D_L01_002166CC[1] = {0}; /* D_L01_002166CC */

/* Stored as the value of a link during record setup. */
LinkedObjectDescriptor palette_primary_link_descriptor[1] = {
#include "data_inc/D_L01_002166D0.inc"
};

/* Stored as the value of a link during record setup. */
LinkedObjectDescriptor palette_secondary_link_descriptor[1] = {
#include "data_inc/D_L01_002166F8.inc"
};

/* The renderer packs palette indices with the values for each layer. */
PaletteRow secondary_palette_rows[4] = {
#include "data_inc/D_L01_00216720.inc"
};

PaletteRow secondary_palette_last_row[1] = {
#include "data_inc/D_L01_002167B0.inc"
};

/* The renderer packs palette indices with the values for each layer. */
PaletteRow alternate_palette_rows[4] = {
#include "data_inc/D_L01_00216800.inc"
};

/* Allocation site for mesh records. */
char mesh_record_alloc_file[31] = {
#include "data_inc/D_L01_00217698.inc"
};

u8 D_L01_002176B7[1] = {0}; /* D_L01_002176B7 */

/* Checked before accepting the mesh version. */
char mesh_record_magic[5] = {
#include "data_inc/D_L01_002176B8.inc"
};

u8 D_L01_002176BD[3] = {0}; /* D_L01_002176BD */

/* Starts with the three indices copied for triangle edge traversal. */
TriangleEdgeStorage triangle_next_edges[1] = {
#include "data_inc/D_L01_002176D8.inc"
};

/* Camera reset and graphics setup use the leading identity matrix. */
u32 shared_identity_matrix[] = {
#include "data_inc/D_L01_00217DC0.inc"
};

f32 default_packet_matrix[12] = {
#include "data_inc/D_L01_00217E28.inc"
};

/* Allocation site for the aligned archive buffer. */
char wad_buffer_alloc_file[23] = {
#include "data_inc/D_L01_00217F58.inc"
};

/* Jump table of a switch in UpdateTextureStreaming. */
u32 switch_update_texture_streaming[7] = {
#include "data_inc/D_L01_0021A560.inc"
};

/* Selects the texture for each acid drop. */
s32 acid_drop_texture_indices[10] = {
#include "data_inc/D_L01_0021AF40.inc"
};

/* Selects the blend for each acid drop. */
s32 acid_drop_blend_indices[10] = {
#include "data_inc/D_L01_0021AF68.inc"
};

/* Resource names follow the settings. */
DebrisKeys scattered_debris_matrix_keys[1] = {
#include "data_inc/D_L01_0021B7D8.inc"
};

/* Resource names follow the settings. */
WeaponHalos weapon_halo_rows[1] = {
#include "data_inc/D_L01_0021CD10.inc"
};

/* Allocation site for a buffer sized by the bolt count. */
char bolt_buffer_alloc_file[35] = {
#include "data_inc/D_L01_0021D358.inc"
};

/* Bolt type selects a record containing value and radius. */
BoltSpriteTypes bolt_sprite_types[1] = {
#include "data_inc/D_L01_0021D3A0.inc"
};

/* Copied to the pane vertices. */
Vec4 health_crate_pane_color[1] = {
#include "data_inc/D_L01_0021F9E8.inc"
};

/* Resource names follow the settings. */
EffectVector glow_sprite_local_offset[1] = {
#include "data_inc/D_L01_0021FCF8.inc"
};

/* Resource names follow the settings. */
BurstMatrix end_burst_secondary_matrix[1] = {
#include "data_inc/D_L01_0021FE38.inc"
};

/* Object index selects a record for effect setup. */
FireFadeTable fire_fade_emitters[1] = {
#include "data_inc/D_L01_00221098.inc"
};

/* Used with and without its alpha for the arc effect. */
u32 arc_effect_color[1] = {
#include "data_inc/D_L01_002212EC.inc"
};

/* Resource names follow the settings. */
BurstMatrix gravity_crystal_burst_matrix[1] = {
#include "data_inc/D_L01_00221FA8.inc"
};

/* Indexed argument passed with each spawned part and its owner. */
s32 debris_piece_matrix_keys[4] = {
#include "data_inc/D_L01_00222128.inc"
};

/* Used as a matrix for local aiming with additional vector and cone references inside. */
Matrix turret_aim_matrix[1] = {
#include "data_inc/D_L01_00222998.inc"
};

/* Segment count and inner scale by mesh index. */
CircleShape circle_mesh_shapes[2] = {
#include "data_inc/D_L01_00222A10.inc"
};

/* Color sent alongside the waterfall tint. */
Vec4 waterfall_color[1] = {
#include "data_inc/D_L01_00223670.inc"
};

/* Supplies the x components of the waterfall light matrix. */
Vec3 waterfall_light_x[1] = {
#include "data_inc/D_L01_00223680.inc"
};

u32 D_L01_0022368C[1] = {0}; /* D_L01_0022368C */

/* Supplies the y components of the waterfall light matrix. */
Vec3 waterfall_light_y[1] = {
#include "data_inc/D_L01_00223690.inc"
};

u32 D_L01_0022369C[1] = {0}; /* D_L01_0022369C */

/* Supplies the z components of the waterfall light matrix. */
Vec3 waterfall_light_z[1] = {
#include "data_inc/D_L01_002236A0.inc"
};

/* Normal factor selected by the number of neighbours. */
f32 wave_normal_factors[8] = {
#include "data_inc/D_L01_00226A00.inc"
};

/* Tag uploaded to the display list for the wave surface. */
s32 wave_surface_tag[4] = {
#include "data_inc/D_L01_00226A20.inc"
};

/* Begins with the color copied for the model field. */
u32 model_field_color[34] = {
#include "data_inc/D_L01_00229DD0.inc"
};

/* Joint indices used to position fade sparks. */
s32 fade_spark_joints[59] = {
#include "data_inc/D_L01_0022A6F0.inc"
};

u32 D_L01_0022A7DC[1] = {0}; /* D_L01_0022A7DC */

/* Six local points transformed before emitting randomly colored sprites. */
RandomSpriteData random_sprite_points[1] = {
#include "data_inc/D_L01_0022A7E0.inc"
};

/* First byte addressed when beginning environment map spans. */
u8 env_map_span_state_data[14] = {
#include "data_inc/D_L02_00209596.inc"
};

/* Handle passed with the stacked glow quad. */
s32 stack_level_draw_handle[6] = {
#include "data_inc/D_L02_0021C924.inc"
};

/* Texture argument for the sprite at the hookshot position. */
u32 hookshot_sprite_texture[1] = {
#include "data_inc/D_L02_0021CBBC.inc"
};

GateSpriteRing grind_rail_gate_sprite_rings[2] = {
#include "data_inc/D_L03_002202C8.inc"
};

/* Allocation returned by the gate buffer accessor. */
u32 grind_rail_gate_buffer[] = {
#include "data_inc/D_L03_00220344.inc"
};

/* Sound pointer used by the moving parts and fan updates. */
AddressBlock16 kalidon_part_fade_effect[1] = {
#include "data_inc/D_L03_00221318.inc"
};

/* Group count selects the mesh scale. */
f32 shield_mesh_scales[8] = {
#include "data_inc/D_L04_0023FCA0.inc"
};

/* Four words copied together into the mesh tag. */
s32 shield_mesh_tag[4] = {
#include "data_inc/D_L04_0023FCC0.inc"
};

/* Jump table of a switch in SetStateColor. */
u32 switch_set_state_color[6] = {
#include "data_inc/D_L04_00241680.inc"
};

/* Glow drawing uses the packed word patched during setup. */
u32 challax_glow_texture[1] = {
#include "data_inc/D_L06_001F7BC4.inc"
};

/* Setup uses the first word to select the glow texture. */
u32 challax_glow_texture_index[] = {
#include "data_inc/D_L06_001F7BC8.inc"
};

/* Color passed to the path follower. */
u8 heavy_torso_path_color[4] = {
#include "data_inc/D_L06_0020FF30.inc"
};

/* Packed word used to resolve the beam identifier. */
u32 dreamtime_beam_texture[1] = {
#include "data_inc/D_L07_0021BD64.inc"
};

/* Setup patches the leading word before resolving the shared identifier. */
s32 dreamtime_shared_beam_texture[4] = {
#include "data_inc/D_L07_0021DCEC.inc"
};

/* Number of queued objects with world space markers. */
s32 dayni_marker_count[1] = {0}; /* D_L08_00251E60 */

/* Environment mapping copies the leading graphics tag. */
u32 env_map_gif_tag[] = {
#include "data_inc/D_L08_00257950.inc"
};

/* Used by trail setup and for the language menu fade color in another module. */
u32 paired_trail_draw_settings[] = {
#include "data_inc/D_L15_0015E030.inc"
};

/* Each key precedes palette indices and packed layer values. */
PaletteRow shared_initial_palette_rows[1] = {
#include "data_inc/D_L15_0016A918.inc"
};

u32 D_L15_0016AE28[1] = {
#include "data_inc/D_L15_0016AE28.inc"
};

InitialPaletteTail shared_initial_palette_tail[1] = {
#include "data_inc/D_L15_0016AE2C.inc"
};

/* Each key precedes palette indices and packed layer values. */
PaletteRow shared_secondary_palette_rows[4] = {
#include "data_inc/D_L15_0016AEA0.inc"
};

u32 D_L15_0016AF30[1] = {
#include "data_inc/D_L15_0016AF30.inc"
};

SecondaryPaletteTail shared_secondary_palette_tail[1] = {
#include "data_inc/D_L15_0016AF34.inc"
};

/* Each key precedes palette indices and packed layer values. */
PaletteRow shared_alternate_palette_rows[3] = {
#include "data_inc/D_L15_0016AF80.inc"
};

u32 D_L15_0016AFEC[1] = {
#include "data_inc/D_L15_0016AFEC.inc"
};

AlternatePaletteTail shared_alternate_palette_tail[1] = {
#include "data_inc/D_L15_0016AFF0.inc"
};

/* Jump table of a switch in UpdateDisplayAndMode. */
u32 switch_update_display_and_mode_2[10] = {
#include "data_inc/D_L16_001C1260.inc"
};

/* Jump table of a switch in DrawScreenFrame. */
u32 switch_draw_screen_frame[56] = {
#include "data_inc/D_L16_001C7140.inc"
};

/* Jump table of a switch in DrawResultsPage. */
u32 switch_draw_results_page[6] = {
#include "data_inc/D_L16_001CFC90.inc"
};

/* Assigned to the particle color pointer. */
u32 thruster_particle_color_data[10] = {
#include "data_inc/D_L17_001C8328.inc"
};

/* Enables rewriting the packed glow texture fields. */
u8 boost_glow_texture_update[1] = {0}; /* D_L22_0016645C */

/* Enables color changes over the trail lifetime. */
u8 race_trail_color_enabled[1] = {
#include "data_inc/D_L22_0016700C.inc"
};

MenuScreens pal_mp_screen_callbacks[1] = {
#include "data_inc/D_PAL_L16_001BBFB0.inc"
};
