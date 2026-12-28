/* The held object takes both initial values together. */
f32 held_object_initial_values[2] = {
#include "data_inc/D_L01_001F4990.inc"
};

/* First use creates the pool used for spawning objects. */
s32 spawn_pool_id[2] = {
#include "data_inc/D_L01_001F4A5C.inc"
};

u32 tracked_object_count[1] = {0}; /* D_L01_001F60C4 */

/* Number of objects queued for tint updates */
u32 object_tint_count[1] = {0}; /* D_L01_001F6114 */

/* Saved pointer used to detect a change of object list */
u32 object_tint_owner[1] = {0}; /* D_L01_001F611C */

/* Callback read before visiting an object */
u32 object_visit_callback[1] = {0}; /* D_L01_001F6158 */

/* Counter adjusted as pool objects are initialized and removed */
u32 object_pool_count[1] = {0}; /* D_L01_001F615C */

/* Set from a nonzero float and tested during pool updates */
u8 object_pool_update_flag[1] = {
#include "data_inc/D_L01_001F616D.inc"
};

/* Number of registered entries scanned during model preparation */
u32 model_registry_count[1] = {0}; /* D_L01_001F6240 */

/* Height used to center the animated help box */
u32 help_box_height[2] = {0}; /* D_L01_001FC318 */

/* First object considered when attaching the seeker. */
u32 seeker_objects_begin[1] = {0}; /* D_L01_002070EC */

/* Exclusive end of the seeker object scan. */
u32 seeker_objects_end[] = {
#include "data_inc/D_L01_002070F0.inc"
};

/* Supplies the controller and pool for agent updates. */
u32 agent_controller_object[2] = {
#include "data_inc/D_L01_00207104.inc"
};

/* Passed with the color when drawing each point. */
u32 tinted_point_descriptor[] = {
#include "data_inc/D_L01_0020744C.inc"
};

u32 D_L01_0020745C[2] = {
#include "data_inc/D_L01_0020745C.inc"
};

u32 D_L01_00207464[2] = {
#include "data_inc/D_L01_00207464.inc"
};

/* Stores an object address for a later comparison. */
AddressBlock8 current_object_filter[1] = {
#include "data_inc/D_L01_0020746C.inc"
};

/* Style index selects a key and offset and a height for the bounds. */
u32 hut_door_styles[] = {
#include "data_inc/D_L01_00207A58.inc"
};

/* Waterfall update alternates the leading word between two states. */
u32 waterfall_alternator[3] = {
#include "data_inc/D_L01_002085E8.inc"
};

/* Tag scan reads this flag before testing the other latch. */
u8 tag_lookup_latch_enabled[1] = {0}; /* D_L01_002087A4 */

/* Handle passed with the inner decoy position. */
u32 decoy_inner_handle[1] = {
#include "data_inc/D_L01_00208A90.inc"
};

/* Leading counter incremented when a decoy is created. */
u32 decoy_spawn_count[] = {
#include "data_inc/D_L01_00208A94.inc"
};

/* Loop reads the element count through the leading pool pointer. */
AddressBlock8 keyed_pool[1] = {
#include "data_inc/D_L01_00208D0C.inc"
};

/* First object visited during burner emission. */
u32 burner_objects_begin[1] = {0}; /* D_L01_00208E1C */

/* Exclusive end of the burner object range. */
u32 burner_objects_end[3] = {
#include "data_inc/D_L01_00208E20.inc"
};

/* Actor setup reads the initial storage through several different types. */
u32 owned_object_ready[] = {
#include "data_inc/D_L01_00208E2C.inc"
};

u32 D_L01_00208E34[1] = {0}; /* D_L01_00208E34 */

/* Four slot counters are cleared and updated by index. */
s32 object_slot_counter[] = {
#include "data_inc/D_L01_00208E38.inc"
};

/* Door kind selects a record by key. */
u32 door_kind_table[] = {
#include "data_inc/D_L01_00208EC8.inc"
};

/* Third argument when registering the first horizontal bound. */
s32 box_first_x_plane[1] = {
#include "data_inc/D_L01_00209654.inc"
};

/* Third argument when registering the other horizontal bound. */
s32 box_second_x_plane[1] = {
#include "data_inc/D_L01_00209658.inc"
};

/* Third argument for the first vertical bound. */
s32 box_first_y_plane[1] = {
#include "data_inc/D_L01_0020965C.inc"
};

/* Third argument for the other vertical bound. */
s32 box_second_y_plane[1] = {
#include "data_inc/D_L01_00209660.inc"
};

/* Vehicle update compares the helper result against this threshold. */
f32 activation_threshold[1] = {
#include "data_inc/D_L01_0020DAAC.inc"
};

/* Object creation key for each of two slots. */
u32 spawn_slot_keys[2] = {
#include "data_inc/D_L01_0020DB08.inc"
};

/* Bone lookup keys in part order. */
s32 part_bone_keys[6] = {
#include "data_inc/D_L01_0020E3C8.inc"
};

/* Stored as the value of a link during record setup. */
LinkedObjectDescriptor four_handle_link_descriptor[1] = {
#include "data_inc/D_L01_002167D8.inc"
};

/* Stored as the value of a link during record setup. */
u32 three_handle_link_descriptor[] = {
#include "data_inc/D_L01_00216890.inc"
};

/* Copied as a local offset during launch setup. */
Vec3 launched_object_offset[1] = {
#include "data_inc/D_L01_00218280.inc"
};

/* Variant selects height adjustment sounds and region flags. */
CrankedVariant cranked_object_variants[9] = {
#include "data_inc/D_L01_0021F040.inc"
};

/* Squared to obtain the distance threshold for visible entries. */
f32 visible_pool_radius[1] = {
#include "data_inc/D_L01_0021F9E0.inc"
};

/* One key is used for each spawned object. */
s32 shrapnel_piece_spawn_keys[4] = {
#include "data_inc/D_L01_002220E8.inc"
};

/* Tint sent to the display list before the waterfall mesh. */
Vec4 waterfall_tint[1] = {
#include "data_inc/D_L01_00223660.inc"
};

/* Maps elevator kinds to record indices. */
ElevatorData elevator_kind_indices[1] = {
#include "data_inc/D_L01_002241D8.inc"
};

/* Returns the float paired with the matching object key. */
ObjectKeyValue object_key_values[45] = {
#include "data_inc/D_L01_002246F8.inc"
};

/* Jump table of a switch in Teleporter_Update. */
u32 switch_teleporter_update[8] = {
#include "data_inc/D_L01_00227F90.inc"
};

/* Destination records searched by the actor key. */
u32 teleporter_destinations[] = {
#include "data_inc/D_L01_00228098.inc"
};

/* Vector copied as white when drawing the model field. */
Vec4 model_field_white[1] = {
#include "data_inc/D_L01_00229DC0.inc"
};

/* Jump table of a switch in UpdateMeleeObject. */
u32 switch_update_melee_object[39] = {
#include "data_inc/D_L01_00229FD0.inc"
};

/* Points read at fixed intervals for the effect calls. */
VectorSlot object_setup_local_points[6] = {
#include "data_inc/D_L01_0022A100.inc"
};

/* Local extents projected onto the crate axes. */
u32 crate_local_extents[] = {
#include "data_inc/D_L01_0022A3F8.inc"
};

/* Tint copied before drawing the crate set. */
Vec4 crate_set_tint[1] = {
#include "data_inc/D_L01_0022A430.inc"
};

/* Object kinds checked when looking for support below. */
s32 support_kind_ids[6] = {
#include "data_inc/D_L01_0022A450.inc"
};

/* Begins with a vector passed to the falling crate support test. */
u32 crate_support_probe_data[] = {
#include "data_inc/D_L01_0022A478.inc"
};

/* Passed by address with the linked object. */
u32 linked_object_node_defaults[130] = {
#include "data_inc/D_L01_0022AA48.inc"
};

/* Initial timer assigned when the sprout is hit. */
u16 explode_sprout_hit_time[6] = {
#include "data_inc/D_L02_0021C948.inc"
};

/* Object pointer compared and cleared during state changes. */
u32 current_sprout_object[1] = {0}; /* D_L02_0021DE0C */

/* Allocation label for the record array. */
char shrapnel_allocation_name[33] = {
#include "data_inc/D_L02_00222CF0.inc"
};

/* Local point transformed to locate the center of the pieces. */
VectorSlot object_piece_center[1] = {0}; /* D_L02_00235758 */

/* Creation key selected by piece index. */
u32 object_piece_keys[4] = {
#include "data_inc/D_L02_00235768.inc"
};

/* Joint selected to position each piece. */
s32 object_piece_joints[34] = {
#include "data_inc/D_L02_002357A8.inc"
};

/* First float squared for the nearby slot test. */
CrateSlotProximity crate_slot_proximity[1] = {
#include "data_inc/D_L02_00236830.inc"
};

/* Indexed records include a flag tested before playing a sound. */
CrateTimedActions crate_timed_actions[1] = {
#include "data_inc/D_L02_00236838.inc"
};

/* Local point transformed to obtain the hand position. */
u32 explode_sprout_hand_point[34] = {
#include "data_inc/D_L02_00238270.inc"
};

u32 D_L03_0021FAFC[2] = {
#include "data_inc/D_L03_0021FAFC.inc"
};

/* Initial best height also marks a failed support search. */
u32 crate_support_height_sentinel[1] = {
#include "data_inc/D_L03_00244E78.inc"
};

/* Door activation matches the mesh to one of seven material entries. */
u32 challax_door_materials[] = {
#include "data_inc/D_L06_001F76D0.inc"
};

/* Jump table of a switch. */
u32 switch_lvl06_door_update[8] = {
#include "data_inc/D_L06_002111B0.inc"
};

/* Jump table of a switch in UpdateCrateTeleporter. */
u32 switch_update_crate_teleporter[5] = {
#include "data_inc/D_L07_002340F0.inc"
};

/* First creation argument selected by crate kind. */
s32 teleporter_crate_classes[4] = {
#include "data_inc/D_L07_002341A0.inc"
};

/* Second creation argument selected by crate kind. */
s32 teleporter_crate_keys[34] = {
#include "data_inc/D_L07_002341B0.inc"
};

/* Pointer table assigned to the linked character. */
DataAddress mounted_link_table[6] = {
#include "data_inc/D_L17_001C82C0.inc"
};
