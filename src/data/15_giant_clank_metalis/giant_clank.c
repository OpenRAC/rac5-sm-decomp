char D_L15_00143E00[8] = {
#include "data_inc/D_L15_00143E00.inc"
};

u32 D_L15_00143EA8[2] = {0}; /* D_L15_00143EA8 */

u32 D_L15_0015070C[61] = {0}; /* D_L15_0015070C */

/* Toggles when the countdown expires. */
u8 giant_clank_toggle[1] = {0}; /* D_L15_001516A4 */

u8 D_L15_001516A7[1] = {0}; /* D_L15_001516A7 */

/* Receives the second float passed to the toggle setup. */
f32 giant_clank_menu_blink_second_input[1] = {
#include "data_inc/D_L15_001516A8.inc"
};

/* Receives the first float passed to the toggle setup. */
f32 giant_clank_menu_blink_first_input[1] = {
#include "data_inc/D_L15_001516AC.inc"
};

u32 D_L15_0015BBE4[81] = {
#include "data_inc/D_L15_0015BBE4.inc"
};

/* The shell style supplies the light and its emitter settings. */
GiantShell giant_clank_shell_styles[1] = {
#include "data_inc/D_L15_0015BD28.inc"
};

/* Model setup pointers indexed by bomber part. */
DataAddress giant_clank_bomber_models[5] = {
#include "data_inc/D_L15_0015C380.inc"
};

/* Trail setup pointers indexed by ship ribbon. */
DataAddress giant_clank_ship_ribbons[3] = {
#include "data_inc/D_L15_0015C6E0.inc"
};

u32 D_L15_0015C6EC[3] = {
#include "data_inc/D_L15_0015C6EC.inc"
};

/* Flyer setup initializes subobjects and stores a reciprocal here. */
u32 giant_clank_flyer_setup[68] = {
#include "data_inc/D_L15_0015C6F8.inc"
};

/* Each curved burst has a key and a local point. The trailing bytes are unidentified. */
GiantBurstTable giant_clank_curved_bursts[1] = {
#include "data_inc/D_L15_0015D3F8.inc"
};

/* Table with an index and handle in each entry. */
GiantClankKeyData giant_clank_registered_entries[1] = {
#include "data_inc/D_L15_0015D578.inc"
};

/* Startup resolves the sound signatures and initializes the volume of each sound. */
GiantClankSound giant_clank_sounds[48] = {
#include "data_inc/D_L15_0015D5C8.inc"
};

/* The sound player chooses from the leading identifiers. The trailing bytes are unidentified. */
GiantSampleList giant_clank_sample_ids[1] = {
#include "data_inc/D_L15_0015DE08.inc"
};

/* Bounds the random seed loop. */
u32 giant_clank_seed_iterations[1] = {0}; /* D_L15_0015DF7C */

/* Far distance used to cull spheres. */
f32 giant_clank_far_distance[1] = {
#include "data_inc/D_L15_0015DF9C.inc"
};

/* Distance used for fog setup and glow scaling. */
f32 giant_clank_fog_distance[1] = {
#include "data_inc/D_L15_0015DFA0.inc"
};

/* Enables arena prop drawing. */
u8 giant_clank_draw_props[28] = {
#include "data_inc/D_L15_0015DFA4.inc"
};

/* Each pair of exhaust outlets shares yaw and pitch. */
ExhaustAngles giant_clank_exhaust_angles[7] = {
#include "data_inc/D_L15_0015DFC0.inc"
};

/* Configuration assigned to the engine exhaust emitter. */
u32 giant_clank_exhaust_config[14] = {
#include "data_inc/D_L15_0015DFF8.inc"
};

u32 D_L15_0015E324[1] = {0}; /* D_L15_0015E324 */

u8 D_L15_0016EFAD[2] = {
#include "data_inc/D_L15_0016EFAD.inc"
};

u8 D_L15_0016EFAF[1] = {0}; /* D_L15_0016EFAF */

/* Hashed with the slot number to generate an identifier. */
char giant_clank_slot_name[3] = {
#include "data_inc/D_L15_0016F168.inc"
};

u8 D_L15_0016F16B[5] = {0}; /* D_L15_0016F16B */

/* Allocation source name used when building unit tables. */
char giant_clank_unit_alloc_file[18] = {
#include "data_inc/D_L15_0016F170.inc"
};

u16 D_L15_0016F182[3] = {0}; /* D_L15_0016F182 */

/* Passed with the lifetime of the timed help. */
char giant_clank_help_name[28] = {
#include "data_inc/D_L15_0016F188.inc"
};

u32 D_L15_0016F1A4[3] = {0}; /* D_L15_0016F1A4 */

/* Jump table of a switch in AttachChannelHandlers. */
u32 switch_attach_channel_handlers[5] = {
#include "data_inc/D_L15_0016F1B0.inc"
};

u32 D_L15_0016F1C4[1] = {0}; /* D_L15_0016F1C4 */

u8 D_L15_0016F219[7] = {0}; /* D_L15_0016F219 */

/* Offset added to the cursor camera position. */
VectorSlot giant_clank_cursor_offset[1] = {
#include "data_inc/D_L15_0016F220.inc"
};

/* Selected index supplies the current record. */
u32 giant_clank_selection_records[22] = {
#include "data_inc/D_L15_0016F230.inc"
};

/* Vectors selected by index when computing unit costs. */
Vec4 giant_clank_unit_vectors[8] = {
#include "data_inc/D_L15_0016F288.inc"
};

/* Component multipliers selected by level. */
Vec4 giant_clank_level_factors[3] = {
#include "data_inc/D_L15_0016F308.inc"
};

/* First field multiplies the count added to the first accumulator. */
f32 giant_clank_first_counter_gain[2] = {
#include "data_inc/D_L15_0016F338.inc"
};

/* Multiplies the count added to the second accumulator. */
f32 giant_clank_second_counter_gain[1] = {
#include "data_inc/D_L15_0016F340.inc"
};

u32 D_L15_0016F344[1] = {0}; /* D_L15_0016F344 */

u32 D_L15_0016F364[1] = {0}; /* D_L15_0016F364 */

/* Type selects a group key and slot callbacks. */
GiantClankSlotData giant_clank_slot_handlers[1] = {
#include "data_inc/D_L15_0016F368.inc"
};

/* Maps an input index to a unit vector. */
s32 giant_clank_unit_vector_indices[54] = {
#include "data_inc/D_L15_0016F3A8.inc"
};

/* Object type selects a handler record. */
u32 giant_clank_object_handlers[60] = {
#include "data_inc/D_L15_0016F480.inc"
};

/* Allocation source name for path shapes and pieces. */
char giant_clank_path_alloc_file[32] = {
#include "data_inc/D_L15_0016F570.inc"
};

/* Address stored in the link as its list head is initialized. */
GiantLinkInfo giant_clank_radius_link[1] = {
#include "data_inc/D_L15_0016F5B8.inc"
};

/* Sweep callbacks selected when the mesh is absent. */
ShipSweepCallbacks giant_clank_no_mesh_callbacks[1] = {
#include "data_inc/D_L15_0016F5E0.inc"
};

/* Sweep callbacks selected when the mesh is present. */
ShipMeshCallbacks giant_clank_mesh_callbacks[1] = {
#include "data_inc/D_L15_0016F608.inc"
};

/* Address stored in the link as its list head is initialized. */
GiantLinkInfo giant_clank_indexed_link[1] = {
#include "data_inc/D_L15_0016F720.inc"
};

/* Type assigned when emitting a streak particle. */
u32 giant_clank_streak_type[42] = {
#include "data_inc/D_L15_0016F748.inc"
};

/* Maps gun kind to streak style. */
s32 giant_clank_streak_indices[12] = {
#include "data_inc/D_L15_0016F968.inc"
};

/* Maps gun kind to a sound. */
GiantClankGunIndices giant_clank_sound_indices[1] = {
#include "data_inc/D_L15_0016F9C8.inc"
};

/* Local point transformed by the object matrix. */
VectorSlot giant_clank_bomber_aim_offset[1] = {
#include "data_inc/D_L15_0016FA78.inc"
};

/* Local position of each bomber model. */
Vec3 giant_clank_bomber_offsets[5] = {
#include "data_inc/D_L15_0016FAC0.inc"
};

u32 D_L15_0016FAFC[1] = {0}; /* D_L15_0016FAFC */

/* The active list stores the pointer and the count used to walk it. */
GiantStateList giant_clank_bomber_states[1] = {
#include "data_inc/D_L15_0016FB00.inc"
};

/* Initial state selected by sampled particle configuration. */
s32 giant_clank_sampled_states[2] = {0}; /* D_L15_0016FB08 */

/* Callback table assigned to sampled particles. */
u8 giant_clank_sampled_callbacks[40] = {
#include "data_inc/D_L15_0016FB10.inc"
};

/* Address stored when initializing the bomber list head. */
u32 giant_clank_bomber_link_data[10] = {
#include "data_inc/D_L15_0016FB38.inc"
};

GiantStateWithResources giant_clank_bomber_state[1] = {
#include "data_inc/D_L15_0016FB60.inc"
};

/* Fixed stride input to the transform routine. */
GiantAnimationSlot giant_clank_ship_animation_slots[2] = {
#include "data_inc/D_L15_0016FC48.inc"
};

/* Scaled to translate the ship model. */
Vec3 giant_clank_ship_translation[1] = {
#include "data_inc/D_L15_0016FC58.inc"
};

u32 D_L15_0016FC64[1] = {0}; /* D_L15_0016FC64 */

/* Used at the scene point when notification is enabled. */
u32 giant_clank_notification_style[2] = {
#include "data_inc/D_L15_0016FC68.inc"
};

u32 D_L15_0016FC94[1] = {0}; /* D_L15_0016FC94 */

u32 D_L15_0016FCBC[1] = {0}; /* D_L15_0016FCBC */

/* Transform index and target box used when scheduling shots. */
GiantScaleSlot giant_clank_scale_slots[2] = {
#include "data_inc/D_L15_0016FCE8.inc"
};

/* Local position transformed for the ship light. */
VectorSlot giant_clank_ship_light_point[1] = {0}; /* D_L15_0016FD20 */

/* Multiplies the ship scale for lighting. */
f32 giant_clank_ship_light_scale[1] = {
#include "data_inc/D_L15_0016FD30.inc"
};

u32 D_L15_0016FD34[1] = {0}; /* D_L15_0016FD34 */

/* The active list stores the pointer and the count used to walk it. */
GiantStateList giant_clank_ship_classes[1] = {
#include "data_inc/D_L15_0016FD68.inc"
};

/* Callback table assigned to thrown parts. */
u8 giant_clank_thrown_callbacks[40] = {
#include "data_inc/D_L15_0016FD70.inc"
};

/* Address stored when initializing the ship list head. */
u32 giant_clank_ship_link_data[10] = {
#include "data_inc/D_L15_0016FD98.inc"
};

GiantShipStateStorage giant_clank_ship_class[1] = {
#include "data_inc/D_L15_0016FDC8.inc"
};

u32 D_L15_0016FEB4[1] = {0}; /* D_L15_0016FEB4 */

/* Local anchor transformed by the object matrix. */
VectorSlot giant_clank_flyer_aim_offset[1] = {
#include "data_inc/D_L15_0016FEB8.inc"
};

/* Used to move the tail relative to the front axis. */
VectorSlot giant_clank_flyer_tail_offset[1] = {
#include "data_inc/D_L15_0016FF10.inc"
};

/* Flyer state callbacks and their count. */
GiantStateList giant_clank_flyer_states[1] = {
#include "data_inc/D_L15_0016FF50.inc"
};

/* Address stored when initializing the flyer list head. */
u32 giant_clank_flyer_link_data[10] = {
#include "data_inc/D_L15_0016FF88.inc"
};

GiantStateWithResources giant_clank_flyer_state[1] = {
#include "data_inc/D_L15_0016FFB0.inc"
};

/* Fixed stride input to the transform routine. */
GiantAnimationSlot giant_clank_turret_animation_slots[2] = {
#include "data_inc/D_L15_00170098.inc"
};

/* Scaled translation used by the turret model. */
Vec3 giant_clank_turret_translation[1] = {
#include "data_inc/D_L15_001700A8.inc"
};

u32 D_L15_001700B4[1] = {0}; /* D_L15_001700B4 */

/* Points transformed before adding turret lights. */
Vec3 giant_clank_turret_light_points[6] = {
#include "data_inc/D_L15_00170108.inc"
};

/* Radius multipliers indexed by turret light. */
f32 giant_clank_turret_light_scales[6] = {
#include "data_inc/D_L15_00170150.inc"
};

/* The active list stores the pointer and the count used to walk it. */
GiantStateList giant_clank_turret_states[1] = {
#include "data_inc/D_L15_00170198.inc"
};

/* Callback table for target facing particles. */
u8 giant_clank_facing_callbacks[40] = {
#include "data_inc/D_L15_001701A0.inc"
};

/* Address stored when initializing the turret list head. */
u32 giant_clank_turret_link_data[10] = {
#include "data_inc/D_L15_001701C8.inc"
};

GiantStateWithResources giant_clank_turret_state[1] = {
#include "data_inc/D_L15_001701F8.inc"
};

/* Local point transformed when computing the aim direction. */
VectorSlot giant_clank_homing_aim_offset[1] = {
#include "data_inc/D_L15_001702E0.inc"
};

/* The active list stores the pointer and the count used to walk it. */
GiantStateList giant_clank_homing_states[1] = {
#include "data_inc/D_L15_00170328.inc"
};

GiantLinkInfo giant_clank_homing_link[1] = {
#include "data_inc/D_L15_00170360.inc"
};

GiantHomingStateWithResources giant_clank_homing_state[1] = {
#include "data_inc/D_L15_00170388.inc"
};

/* Address stored in the link as its list head is initialized. */
GiantLinkInfo giant_clank_handle_link[1] = {
#include "data_inc/D_L15_001706B8.inc"
};

GiantLinkInfo giant_clank_direction_link[1] = {
#include "data_inc/D_L15_001709C8.inc"
};

char D_L15_001709F0[120] = {
#include "data_inc/D_L15_001709F0.inc"
};

char D_L15_00170A94[132] = {
#include "data_inc/D_L15_00170A94.inc"
};

/* Address stored in the link as its list head is initialized. */
GiantLinkInfo giant_clank_vector_link_a[1] = {
#include "data_inc/D_L15_00170B18.inc"
};

GiantLinkInfo giant_clank_vector_link_b[1] = {
#include "data_inc/D_L15_00170B68.inc"
};

char D_L15_00170B90[120] = {
#include "data_inc/D_L15_00170B90.inc"
};

char D_L15_00170D68[120] = {
#include "data_inc/D_L15_00170D68.inc"
};

/* Allocation source name for the aligned buffer. */
char giant_clank_shield_alloc_file[25] = {
#include "data_inc/D_L15_00170DE0.inc"
};

char D_L15_00170DF9[127] = {
#include "data_inc/D_L15_00170DF9.inc"
};

/* First word bounds the random sample index and supplies the bank field. */
u32 giant_clank_sample_count[92] = {
#include "data_inc/D_L15_00170E78.inc"
};

/* Allocation source name for the record array. */
char giant_clank_util_alloc_file[23] = {
#include "data_inc/D_L15_00171500.inc"
};

/* Allocation source name for visibility sections. */
char giant_clank_visibility_alloc_file[24] = {
#include "data_inc/D_L15_00171590.inc"
};

char D_L15_001715A8[18] = {
#include "data_inc/D_L15_001715A8.inc"
};

u16 D_L15_001715BA[3] = {0}; /* D_L15_001715BA */

/* Mover assigned when building tie instances. */
u32 giant_clank_tie_mover[40] = {
#include "data_inc/D_L15_001715C0.inc"
};

/* Allocation source name for the object. */
char giant_clank_ship_alloc_file[28] = {
#include "data_inc/D_L15_001719A0.inc"
};

u32 D_L15_001719BC[1] = {0}; /* D_L15_001719BC */

/* Virtual table assigned to the last ship component. */
ShipVirtualTable giant_clank_ship_fourth_vtable[1] = {
#include "data_inc/D_L15_001719C0.inc"
};

/* Virtual table assigned to the third object. */
ShipVirtualTable giant_clank_ship_third_vtable[1] = {
#include "data_inc/D_L15_00171A08.inc"
};

/* Virtual table assigned to the second object. */
ShipVirtualTable giant_clank_ship_second_vtable[1] = {
#include "data_inc/D_L15_00171A50.inc"
};

/* Virtual table assigned to the first object. */
ShipVirtualTable giant_clank_ship_first_vtable[1] = {
#include "data_inc/D_L15_00171A98.inc"
};

u16 D_L15_00171AEE[1] = {0}; /* D_L15_00171AEE */

/* Pose and rate indexed by plume step. */
PoseRateStep giant_clank_plume_steps[4] = {
#include "data_inc/D_L15_00171AF0.inc"
};

/* Negated to obtain the main object offset. */
Vec3 giant_clank_main_offset[1] = {
#include "data_inc/D_L15_00171B20.inc"
};

u32 D_L15_00171B2C[1] = {0}; /* D_L15_00171B2C */

/* The steering midpoint uses all components of this bound. */
Vec3 giant_clank_steering_bound_a[1] = {
#include "data_inc/D_L15_00171B30.inc"
};

u32 D_L15_00171B3C[1] = {0}; /* D_L15_00171B3C */

/* Other bound used for the steering midpoint. */
Vec3 giant_clank_steering_bound_b[1] = {
#include "data_inc/D_L15_00171B40.inc"
};

u32 D_L15_00171B4C[1] = {0}; /* D_L15_00171B4C */

/* Passed between threshold and limit vectors. */
Vec3 giant_clank_steering_settings[1] = {
#include "data_inc/D_L15_00171B50.inc"
};

u32 D_L15_00171B5C[1] = {0}; /* D_L15_00171B5C */

/* Scaled by the signed steering inputs. */
Vec3 giant_clank_steering_threshold[1] = {
#include "data_inc/D_L15_00171B60.inc"
};

u32 D_L15_00171B6C[1] = {0}; /* D_L15_00171B6C */

/* Horizontal limits scale with absolute steering input. */
Vec3 giant_clank_steering_limit[1] = {
#include "data_inc/D_L15_00171B70.inc"
};

u32 D_L15_00171B7C[1] = {0}; /* D_L15_00171B7C */

/* Initial nozzle position for the exhaust update. */
VectorSlot giant_clank_exhaust_nozzle[1] = {
#include "data_inc/D_L15_00171B80.inc"
};

/* Default record copied into the owner during reset. */
GiantShipDefaults giant_clank_owner_defaults[1] = {
#include "data_inc/D_L15_00171C68.inc"
};

/* Allocation source name for launch state storage. */
char giant_clank_bomber_grid_alloc_file[48] = {
#include "data_inc/D_L15_00171D78.inc"
};

/* Allocation source name for launch state storage. */
char giant_clank_corvette_grid_alloc_file[52] = {
#include "data_inc/D_L15_00172110.inc"
};

u32 D_L15_00172144[1] = {0}; /* D_L15_00172144 */

/* Allocation source name for launch state storage. */
char giant_clank_lancer_grid_alloc_file[48] = {
#include "data_inc/D_L15_00172600.inc"
};

/* Allocation source name for launch state storage. */
char giant_clank_maxi_grid_alloc_file[44] = {
#include "data_inc/D_L15_001729B0.inc"
};

u32 D_L15_001729DC[1] = {0}; /* D_L15_001729DC */

/* Allocation source name for launch state storage. */
char giant_clank_mini_grid_alloc_file[44] = {
#include "data_inc/D_L15_00172D80.inc"
};

u32 D_L15_00172DAC[1] = {0}; /* D_L15_00172DAC */

char D_L15_001732C5[275] = {
#include "data_inc/D_L15_001732C5.inc"
};

u32 D_PAL_L15_0015D20C[81] = {
#include "data_inc/D_PAL_L15_0015D20C.inc"
};
