/* Address of the camera committed to the display. */
u32 current_camera[1] = {
#include "data_inc/D_L01_001EF248.inc"
};

/* Camera reset marks this many slots active. */
u32 camera_active_slot_count[2] = {
#include "data_inc/D_L01_001EF24C.inc"
};

/* Points to the camera state selected by slot. */
DataAddress camera_current_state[1] = {
#include "data_inc/D_L01_001EF254.inc"
};

/* Limits the number of angles tried by the camera search. */
s32 camera_search_limit[1] = {
#include "data_inc/D_L01_001EF258.inc"
};

/* The leading float sets the angular step in radians for alternating camera probes. */
CameraSearchSettings camera_search_angle_step[1] = {
#include "data_inc/D_L01_001EF25C.inc"
};

/* Set at frame start and cleared before the memory card test. */
u8 view_culling_enabled[1] = {0}; /* D_L01_001EF40D */

/* The renderer stores the view index for other drawing routines. */
s32 current_view_index[1] = {0}; /* D_L01_001EF418 */

/* Stores a pointer used to set a byte in the selected object. */
DataAddress level_request_target[1] = {0}; /* D_L01_001F3FC8 */

/* First word compared with the current object pointer before pruning */
s32 tracking_frame_stamp[8] = {
#include "data_inc/D_L01_001F6120.inc"
};

/* Tint selected for the two view draw pass */
u32 split_view_tint[1] = {0}; /* D_L01_001F68B4 */

/* Horizontal destination of the selected picture. */
s32 level_select_target_x[1] = {
#include "data_inc/D_L01_001FEF5C.inc"
};

/* Vertical destination of the selected picture. */
s32 level_select_target_y[1] = {
#include "data_inc/D_L01_001FEF60.inc"
};

/* Destination side length of the selected picture. */
s32 level_select_target_size[1] = {
#include "data_inc/D_L01_001FEF64.inc"
};

/* Object update reads the owner through the leading pointer. */
AddressBlock8 focus_object[1] = {
#include "data_inc/D_L01_002079E4.inc"
};

/* Start of the range scanned for claimed objects. */
u32 target_slots_begin[1] = {0}; /* D_L01_00208774 */

/* Exclusive end of the range scanned for claimed objects. */
u32 target_slots_end[1] = {0}; /* D_L01_00208778 */

/* Vertical zoom interpolation target also used as a movement reference. */
f32 aim_vertical_zoom_target[1] = {
#include "data_inc/D_L01_0020DE48.inc"
};

/* Horizontal zoom interpolation target also used for height adjustments. */
f32 aim_horizontal_zoom_target[] = {
#include "data_inc/D_L01_0020DE4C.inc"
};

/* Assigned to the ground movement speed target. */
f32 ground_speed_target[1] = {
#include "data_inc/D_L01_0020DE54.inc"
};

/* Transformed by the launch target to obtain a position. */
VectorSlot launch_target_offset[1] = {
#include "data_inc/D_L01_0020ED50.inc"
};

/* The forward target search reads the leading size vector. */
PositionBlock target_search_size[1] = {
#include "data_inc/D_L01_0020EDE8.inc"
};

/* Transformed by the camera frame to obtain the view position. */
Vec4 first_person_camera_point[1] = {
#include "data_inc/D_L01_0020EE70.inc"
};

/* First offset transformed by the player view. */
Vec3 held_item_view_offset[1] = {0}; /* D_L01_0020EE80 */

/* Converted to a key during target record selection. */
char target_record_key_name[12] = {
#include "data_inc/D_L01_00214468.inc"
};

/* Smooths both components of the bite heading. */
PaddedSpring bite_attack_aim_spring[1] = {
#include "data_inc/D_L01_0021B418.inc"
};

/* Steering input for the target position. */
AgentSteering agent_target_steering[1] = {
#include "data_inc/D_L01_0021B488.inc"
};

/* Local point transformed by the object using its variant index. */
Vec3 break_piece_tracking_offsets[4] = {
#include "data_inc/D_L01_0021EDA0.inc"
};

/* Initial vector used when turning toward a target. */
Vec3 aim_local_direction[1] = {
#include "data_inc/D_L01_00226DE0.inc"
};

/* Turn limit indexed by aim rate. */
LimitsWithResources aim_turn_rate_limits[1] = {
#include "data_inc/D_L01_00226E30.inc"
};

/* Turn parameters passed with the look direction. */
f32 robot_torso_look_settings[4] = {
#include "data_inc/D_L01_00228E68.inc"
};

/* Turn parameters used with the target position. */
u32 sprout_target_settings[35] = {
#include "data_inc/D_L02_0023FD0C.inc"
};

char kalidon_camera_setup_resource_strings[131] = {
#include "data_inc/D_L03_00241CA5.inc"
};

/* Added to the vertical coordinate of the target. */
f32 survival_bot_target_height_offset[1] = {
#include "data_inc/D_L04_002419D0.inc"
};

/* First float receives a third of the time step. */
DayniProbeBlock dayni_target_probe_scale[1] = {
#include "data_inc/D_L08_00251E80.inc"
};

/* Transformed to obtain the starting point. */
VectorWithResources mounted_aim_origin[1] = {
#include "data_inc/D_L17_001C8730.inc"
};
