/* Added to the horizontal coordinate of an attached part. */
f32 attachment_offset_x[1] = {
#include "data_inc/D_L01_001F471C.inc"
};

/* Added to the depth coordinate of an attached part. */
f32 attachment_offset_z[1] = {
#include "data_inc/D_L01_001F4720.inc"
};

/* Turn angle converted from degrees to radians. */
f32 held_turn_degrees[1] = {
#include "data_inc/D_L01_001F4794.inc"
};

/* Elapsed time divided by this duration gives turn progress. */
f32 held_turn_duration[1] = {
#include "data_inc/D_L01_001F479C.inc"
};

/* The leading float sets an elapsed time threshold during the turn. */
FloatSettingBlock held_object_turn_delay[1] = {
#include "data_inc/D_L01_001F47A0.inc"
};

/* Indexes the correction subtracted from ledge reach. */
u32 ledge_reach_index[4] = {
#include "data_inc/D_L01_001F47AC.inc"
};

/* Effect handle passed with the cone during a path ride. */
u32 path_ride_cone_handle[1] = {
#include "data_inc/D_L01_001F47BC.inc"
};

/* First float copied to the object after the marker check. */
f32 movement_marker_setting_a[1] = {
#include "data_inc/D_L01_001F47D4.inc"
};

/* Second float copied to the object after the marker check. */
f32 movement_marker_setting_b[1] = {
#include "data_inc/D_L01_001F47D8.inc"
};

/* The leading float supplies the third setting after the marker check. */
FloatSettingBlock movement_marker_setting_c[1] = {
#include "data_inc/D_L01_001F47DC.inc"
};

/* Ground movement takes the target speed and animation limits from this pair of ranges. */
MovementAnimationRange ground_motion_ranges[2] = {
#include "data_inc/D_L01_001F47E8.inc"
};

/* The leading float is reset and passed as the animation time. */
FloatSettingBlock movement_reset_parameter[1] = {
#include "data_inc/D_L01_001F4820.inc"
};

/* Table construction stores the number of rail records written. */
s32 grind_rail_count[1] = {0}; /* D_L01_001F482C */

/* Points to the output buffer for the rail records. */
DataAddress grind_rail_table[1] = {0}; /* D_L01_001F4830 */

/* Tested when selecting the flight slope. */
u8 flight_slope_enabled[1] = {
#include "data_inc/D_L01_001F48BC.inc"
};

u8 D_L01_001F48BD[3] = {0}; /* D_L01_001F48BD */

/* Flight mode change saves this word before incrementing the counter. */
u32 flight_mode_change_frame[1] = {0}; /* D_L01_001F48C0 */

/* Incremented on a flight mode transition. */
u32 flight_mode_count[1] = {0}; /* D_L01_001F48C4 */

/* Allows boost while the control countdown is positive. */
f32 flight_boost_override[1] = {
#include "data_inc/D_L01_001F48CC.inc"
};

/* A positive count restricts flight controls until it expires. */
s32 flight_control_countdown[1] = {0}; /* D_L01_001F48D0 */

/* Tricks select this row for turn and pitch response. */
f32 flight_trick_handling[14] = {
#include "data_inc/D_L01_001F48D8.inc"
};

/* Alternate flight controls include the turn divisor used when leaning. */
AlternateFlightHandling flight_mode_handling[1] = {
#include "data_inc/D_L01_001F4910.inc"
};

/* Flight uses this row for speed and pitch response outside tricks and the alternate mode. */
FlightHandling flight_default_handling[1] = {
#include "data_inc/D_L01_001F4948.inc"
};

/* A nonnegative leading word prevents the flight update from continuing. */
s32 flight_update_blocker[5] = {
#include "data_inc/D_L01_001F497C.inc"
};

/* The movement mode selects animation ranges including blend and full motion. */
MovementAnimationRange mode_motion_ranges[3] = {
#include "data_inc/D_L01_001F4998.inc"
};

/* Both grapple rope calls receive this vector by address. */
Vec4 grapple_rope_vector[1] = {
#include "data_inc/D_L01_001F4A20.inc"
};

/* Handle created for the first grapple rope slot. */
s32 grapple_primary_handle[1] = {
#include "data_inc/D_L01_001F4A30.inc"
};

/* Handle created for the second grapple rope slot. */
s32 grapple_secondary_handle[8] = {
#include "data_inc/D_L01_001F4A34.inc"
};

/* First word selects the animation bank */
s32 animation_bank_index[4] = {
#include "data_inc/D_L01_001F628C.inc"
};

/* Position passed to the overlay marker draw */
Vec3 travel_marker_position[1] = {0}; /* D_L01_001FC170 */

/* Index advanced when appending a marker */
s32 travel_marker_count[1] = {0}; /* D_L01_001FC184 */

/* Motion preset selected by the first switch case. */
MotionSpawnPreset motion_spawn_first[1] = {
#include "data_inc/D_L01_00207728.inc"
};

u32 D_L01_0020774C[1] = {0}; /* D_L01_0020774C */

/* Motion preset selected by the second switch case. */
MotionSpawnPreset motion_spawn_second[1] = {
#include "data_inc/D_L01_00207750.inc"
};

u32 D_L01_00207774[1] = {0}; /* D_L01_00207774 */

/* Motion preset selected by the third switch case. */
MotionSpawnPreset motion_spawn_third[1] = {
#include "data_inc/D_L01_00207778.inc"
};

u32 D_L01_0020779C[1] = {0}; /* D_L01_0020779C */

/* Motion preset selected by the fourth switch case. */
MotionSpawnPreset motion_spawn_fourth[1] = {
#include "data_inc/D_L01_002077A0.inc"
};

/* Collision code uses this address as a biased table base. */
u32 D_L01_00207958[8] = {
#include "data_inc/D_L01_00207958.inc"
};

/* First word receives a sound lookup result. */
AddressBlock8 collision_callback[1] = {
#include "data_inc/D_L01_002085BC.inc"
};

/* Joint count for the first ship parts. */
u32 ship_first_joint_count[1] = {
#include "data_inc/D_L01_00208AB8.inc"
};

u32 D_L01_00208ABC[1] = {0}; /* D_L01_00208ABC */

/* Storage passed to the first ship parts. */
u32 ship_first_joint[36] = {
#include "data_inc/D_L01_00208AC0.inc"
};

/* Joint count for the remaining ship parts. */
u32 ship_last_joint_count[1] = {
#include "data_inc/D_L01_00208B50.inc"
};

u32 D_L01_00208B54[1] = {0}; /* D_L01_00208B54 */

/* Storage passed to the remaining ship parts. */
u32 ship_last_joint[] = {
#include "data_inc/D_L01_00208B58.inc"
};

/* First three floats control spring stiffness and damping and the limit. */
BerrySpringStorage berry_size_spring[1] = {
#include "data_inc/D_L01_0020BCC8.inc"
};

/* Name passed with the larger storage area. */
char frontend_primary_resource_path[25] = {
#include "data_inc/D_L01_0020BDB8.inc"
};

u8 D_L01_0020BDD1[7] = {0}; /* D_L01_0020BDD1 */

/* Name passed with the smaller storage area. */
char frontend_secondary_resource_path[24] = {
#include "data_inc/D_L01_0020BDD8.inc"
};

char D_L01_0020BDF0[13] = {
#include "data_inc/D_L01_0020BDF0.inc"
};

/* Path normalization skips this prefix before changing case. */
char path_host_prefix[5] = {
#include "data_inc/D_L01_0020CDD8.inc"
};

u8 D_L01_0020CDDD[3] = {0}; /* D_L01_0020CDDD */

/* Path normalization also skips this disc prefix before changing case. */
char path_cdrom_prefix[6] = {
#include "data_inc/D_L01_0020CDE0.inc"
};

u16 D_L01_0020CDE6[1] = {0}; /* D_L01_0020CDE6 */

/* Paths with this disc prefix are copied directly. */
char path_disc_device[8] = {
#include "data_inc/D_L01_0020CDE8.inc"
};

/* This prefix selects the host path branch. */
char path_host_device[7] = {
#include "data_inc/D_L01_0020CDF0.inc"
};

u8 D_L01_0020CDF7[1] = {0}; /* D_L01_0020CDF7 */

/* The path builder strips this host directory before rebuilding the path. */
char path_host_project_prefix[32] = {
#include "data_inc/D_L01_0020CDF8.inc"
};

/* This drive prefix is removed before joining the path. */
char path_drive_project_prefix[26] = {
#include "data_inc/D_L01_0020CE40.inc"
};

/* Enemy updates pass the leading float as a movement step. */
u32 enemy_movement_step[122] = {
#include "data_inc/D_L01_0020D840.inc"
};

/* Spring used to move a hanging object toward its target angle. */
MotionSpring swing_angle_spring[1] = {
#include "data_inc/D_L01_0020DBC8.inc"
};

/* Passed after the other two floats during ledge movement. */
f32 ledge_grab_motion_parameter[1] = {
#include "data_inc/D_L01_0020DE50.inc"
};

/* Jump table of a switch in UpdateHeldObjectTurn. */
u32 switch_update_held_object_turn[5] = {
#include "data_inc/D_L01_0020E470.inc"
};

/* Jump table of a switch in UpdateLedgeGrabSubstates. */
u32 switch_update_ledge_grab_substates[6] = {
#include "data_inc/D_L01_0020E540.inc"
};

/* Ledge reach is reduced by a float selected by setting. */
LedgeReachStorage ledge_reach[1] = {
#include "data_inc/D_L01_0020E558.inc"
};

/* Jump table of a switch in UpdateGroundMovement. */
u32 switch_update_ground_movement[11] = {
#include "data_inc/D_L01_0020E7B0.inc"
};

/* Allocation site for the grind rail table. */
char grind_rail_alloc_file[26] = {
#include "data_inc/D_L01_0020E858.inc"
};

/* Jump table of a switch in UpdateGrindRail. */
u32 switch_update_grind_rail[9] = {
#include "data_inc/D_L01_0020E8D0.inc"
};

/* Transformed relative to the object before the movement sweep. */
Vec3 movement_sweep_offset[1] = {
#include "data_inc/D_L01_0020E918.inc"
};

u32 D_L01_0020E924[1] = {0}; /* D_L01_0020E924 */

/* Its components determine the reference length for rail setup. */
Vec3 grind_rail_reference_vector[1] = {
#include "data_inc/D_L01_0020E928.inc"
};

u32 D_L01_0020E934[1] = {0}; /* D_L01_0020E934 */

/* First three floats copied into consecutive state fields. */
f32 pose_defaults[5] = {
#include "data_inc/D_L01_0020E938.inc"
};

u32 D_L01_0020E94C[1] = {0}; /* D_L01_0020E94C */

/* Indexed by pose channel for the spring update. */
f32 pose_track_spring_values[5] = {
#include "data_inc/D_L01_0020E950.inc"
};

/* Jump table of a switch in StartFlightAnimation. */
u32 switch_start_flight_animation[50] = {
#include "data_inc/D_L01_0020EA80.inc"
};

u32 D_L01_0020EB48[2] = {0}; /* D_L01_0020EB48 */

/* Jump table of a switch in ChangeFlightMode. */
u32 switch_change_flight_mode[14] = {
#include "data_inc/D_L01_0020EB50.inc"
};

/* Starts with spring settings for vertical motion during launch. */
SpringBlock launch_spring[1] = {
#include "data_inc/D_L01_0020ED60.inc"
};

/* Passed before the object and contact vectors when drawing a marker. */
f32 contact_marker_parameter[1] = {
#include "data_inc/D_L01_0020F5A8.inc"
};

/* Drawn between the two parts of the overlay number. */
char travel_decimal_separator[2] = {
#include "data_inc/D_L01_002115C0.inc"
};

/* Color table passed to the travel marker drawing routine. */
u32 travel_marker_colors[4] = {
#include "data_inc/D_L01_00211600.inc"
};

/* Opened after the planet pictures to load the selected banner. */
char planet_banner_pack_path[23] = {
#include "data_inc/D_L01_00212C60.inc"
};

/* Passed with the first stream index and a handle. */
char mission_header_package_path[23] = {
#include "data_inc/D_L01_00213148.inc"
};

u8 D_L01_0021315F[1] = {0}; /* D_L01_0021315F */

/* Passed with the second stream index and a handle. */
char mission_page_package_path[25] = {
#include "data_inc/D_L01_00213160.inc"
};

/* Initial side vector for sphere against capsule collision. */
Vec3 sphere_capsule_side[1] = {
#include "data_inc/D_L01_002176C8.inc"
};

/* Initial rotation copied into matrices and object records. */
BasisRows shared_identity_basis[1] = {
#include "data_inc/D_L01_00217E00.inc"
};

/* Used as the origin and copied by component. */
f32 shared_origin_components[SIZE_D_L01_00217E58] = {0}; /* D_L01_00217E58 */

/* Fallback direction for normalization and camera setup. */
Vec4 shared_forward_axis[1] = {
#include "data_inc/D_L01_00217E98.inc"
};

/* The leading vector supplies a pose rotation axis. */
PoseAxisStorage pose_rotation_axis[1] = {
#include "data_inc/D_L01_00217EA8.inc"
};

/* Ground response reads tuning by level and mode after a header. */
u32 ground_response_tuning[] = {
#include "data_inc/D_L01_00219E00.inc"
};

/* Used when steering an agent toward home. */
AgentSteering agent_home_steering[1] = {
#include "data_inc/D_L01_0021B448.inc"
};

/* Steering input for the approach state. */
AgentSteering agent_approach_steering[1] = {
#include "data_inc/D_L01_0021B4C8.inc"
};

/* Selected by a movement index capped at the last entry. */
s32 companion_motion_descriptors[9] = {
#include "data_inc/D_L01_0021B508.inc"
};

/* Alternate descriptor for a flagged movement at index zero. */
s32 companion_alternate_motion[3] = {
#include "data_inc/D_L01_0021B52C.inc"
};

/* Selected for negative velocity when the movement flag is set. */
s32 companion_negative_motion[3] = {
#include "data_inc/D_L01_0021B538.inc"
};

/* Controls the companion approach speed. */
MotionSpring companion_speed_spring[1] = {
#include "data_inc/D_L01_0021B558.inc"
};

u32 D_L01_0021B564[1] = {0}; /* D_L01_0021B564 */

/* Smooths horizontal heading components toward the leader. */
MotionSpring scout_heading_spring[1] = {
#include "data_inc/D_L01_0021B568.inc"
};

u32 D_L01_0021B574[1] = {0}; /* D_L01_0021B574 */

/* Passed with the companion turn state and destination. */
PaddedSpring companion_turn_settings[1] = {
#include "data_inc/D_L01_0021B578.inc"
};

/* Components scale joint axes to obtain a starting point. */
VectorSlot actor_joint_offset[1] = {
#include "data_inc/D_L01_0021B5E8.inc"
};

/* Resource names follow the settings. */
s32 template_point_joint_keys[] = {
#include "data_inc/D_L01_0021E068.inc"
};

/* Resource names follow the settings. */
SpringNames bee_flight_turn_spring[1] = {
#include "data_inc/D_L01_00220E70.inc"
};

/* Group keys checked when claiming nearby objects. */
u32 gravity_crystal_group_keys[6] = {
#include "data_inc/D_L01_00221F58.inc"
};

/* Resource names follow the settings. */
SpringNames hut_door_motion_spring[1] = {
#include "data_inc/D_L01_002223D0.inc"
};

/* Spring settings shared by path movement and dash updates. */
MotionSpring luna_path_spring[1] = {
#include "data_inc/D_L01_00223E30.inc"
};

/* Start of the animation table indexed by state and variant. */
char ship_animation_entries[386] = {
#include "data_inc/D_L01_00225B60.inc"
};

u16 ship_animation_segment_data[179] = {
#include "data_inc/D_L01_00225CE2.inc"
};

/* Spring shared by the fin heading components. */
MotionSpring sharkagator_fin_heading_spring[1] = {
#include "data_inc/D_L01_00226890.inc"
};

/* The robot head follows its route with movement and turn settings. */
RobotHeadTuning robot_head_path_settings[1] = {
#include "data_inc/D_L01_00228990.inc"
};

/* Turn parameters used by the robot torso. */
f32 robot_torso_turn_settings[4] = {
#include "data_inc/D_L01_00228DF8.inc"
};

/* Movement spring shared by path followers. */
MotionSpring robot_torso_route_spring[1] = {
#include "data_inc/D_L01_00228E08.inc"
};

/* First float passed by address with the movement direction. */
u32 heading_steering_spring[] = {
#include "data_inc/D_L01_0022A500.inc"
};

/* Indexed settings include a float and an integer in each record. */
u32 movement_contact_settings[] = {
#include "data_inc/D_L01_0022AE80.inc"
};

/* Particle update parameters passed with the item. */
PieceMotion ryllus_tumbling_piece_motion[1] = {
#include "data_inc/D_L02_00235778.inc"
};

/* Spring parameters shared by patrol and waiting states. */
MotionSpring guard_patrol_radius_spring[1] = {
#include "data_inc/D_L02_0023D938.inc"
};

/* The alternate sprout motion uses both springs and caps the speed. */
TravelSettings sprout_alternate_travel[1] = {
#include "data_inc/D_L02_0023FCE0.inc"
};

/* Travel settings used for movement and animation. */
u32 sprout_travel_settings[3] = {
#include "data_inc/D_L02_0023FD00.inc"
};

/* The opening spring coefficients steer the rider forward vector. */
u32 rider_turn_spring_settings[] = {
#include "data_inc/D_L03_00221D00.inc"
};

/* Fade controls the final opacity and gravity reduces vertical velocity. */
PieceMotion timed_piece_motion[1] = {
#include "data_inc/D_L03_00239160.inc"
};

/* Allocation source string for aligned storage of vector triples. */
char grindrail_gate_allocation_file[38] = {
#include "data_inc/D_L03_0023B228.inc"
};

/* Local point passed to the rail lock transform. */
KalidonOffsetWithResources grindrail_lock_local_point[1] = {
#include "data_inc/D_L03_0023B450.inc"
};

/* Stored on the spawned piece for its motion update. */
PieceMotion kalidon_red_robot_piece_motion[1] = {
#include "data_inc/D_L03_0023E140.inc"
};

/* Extension and retraction limits control animation timing. */
SawAnimationSettings clank_saw_animation[1] = {
#include "data_inc/D_L04_002383B0.inc"
};

/* Jump table of a switch in StartStateAnimation. */
u32 switch_start_state_animation[6] = {
#include "data_inc/D_L04_00240790.inc"
};

/* Movement helpers use this record beginning with maximum speed. */
u32 smasher_motion_settings[12] = {
#include "data_inc/D_L04_00240830.inc"
};

/* Extension and retraction limits follow the leading control data. */
RamAnimation clank_ram_animation[1] = {
#include "data_inc/D_L04_00244810.inc"
};

/* Passed with the saw torso motion state and object. */
u32 clank_saw_movement_settings[12] = {
#include "data_inc/D_L04_00244A60.inc"
};

/* Normal path settings selected when fast movement is off. */
f32 heavy_torso_path_speed[3] = {
#include "data_inc/D_L06_001F6848.inc"
};

/* Forward alignment uses the initial acceleration damping and limit. */
HeadingSpring heavy_torso_forward_spring[1] = {
#include "data_inc/D_L06_001F6854.inc"
};

/* Path settings selected for fast movement. */
f32 heavy_torso_fast_path_speed[3] = {
#include "data_inc/D_L06_001F6878.inc"
};

/* Turning toward the configured direction uses the leading spring. */
DirectionBlock heavy_torso_direction_spring[1] = {
#include "data_inc/D_L06_001F6884.inc"
};

/* Nurse path updates use the leading movement settings. */
NurseMotion nurse_path_settings[1] = {
#include "data_inc/D_L06_0020C9F0.inc"
};

/* Nurse uses these settings for both movement and path updates. */
NurseMotion nurse_alternate_path_settings[1] = {
#include "data_inc/D_L06_0020CA20.inc"
};

/* Jump table of a switch in SetPathEnemyState. */
u32 switch_set_path_enemy_state_2[16] = {
#include "data_inc/D_L06_0020FDE0.inc"
};

/* Tumbling update uses the leading motion settings including glow lifetime. */
u32 torso_shrapnel_motion[] = {
#include "data_inc/D_L06_002100B0.inc"
};

/* Object keys for four pieces spawned at joints. */
u32 joint_phase_piece_keys[4] = {
#include "data_inc/D_L06_002141C0.inc"
};

/* Address stored in the last of three piece fields. */
f32 joint_phase_piece_tail[6] = {
#include "data_inc/D_L06_002141D0.inc"
};

/* Launch settings for pieces created at joints. */
DebrisLaunch joint_phase_piece_launch[1] = {
#include "data_inc/D_L06_002141E8.inc"
};

/* Joint indices paired with the piece keys. */
s32 joint_phase_piece_joints[4] = {
#include "data_inc/D_L06_00214200.inc"
};

/* Address stored in the first of three piece fields. */
s32 joint_phase_piece_data[16] = {
#include "data_inc/D_L06_00214210.inc"
};

/* Jump table of a switch in SetSteeringEnemyState. */
u32 switch_set_steering_enemy_state[10] = {
#include "data_inc/D_L07_00235840.inc"
};

/* Movement settings passed to the path step. */
f32 electro_soldier_path[12] = {
#include "data_inc/D_L07_00235950.inc"
};

/* Path step uses these values with the movement flag. */
f32 electro_soldier_path_speed[3] = {
#include "data_inc/D_L07_00235980.inc"
};

/* Spring settings for turning and facing a target. */
f32 electro_soldier_turn[9] = {
#include "data_inc/D_L07_0023598C.inc"
};

/* Charge steering reads spring settings from the start. */
u32 group_charge_spring[6] = {
#include "data_inc/D_L08_00251E68.inc"
};

/* Steering update passes these settings with velocity. */
u32 happy_ram_vehicle_turn[4] = {
#include "data_inc/D_L08_0026D990.inc"
};

/* Turn settings for steering the ram toward its goal. */
f32 monster_ram_goal_turn[4] = {
#include "data_inc/D_L08_00271668.inc"
};

/* Advance state passes these settings to the path step. */
u32 ram_advance_path[12] = {
#include "data_inc/D_L08_00271678.inc"
};

/* Charge state passes these settings to the movement helper. */
u32 group_charge_path[12] = {
#include "data_inc/D_L08_002716D8.inc"
};

/* Jump table of a switch in UpdateGroundMovementState. */
u32 switch_update_ground_movement_state[11] = {
#include "data_inc/D_L16_001C3670.inc"
};

/* Jump table of a switch in UpdateScriptedMotion. */
u32 switch_update_scripted_motion[7] = {
#include "data_inc/D_L16_001C3A60.inc"
};

/* Adjusts both horizontal components of the forward vector. */
MotionSpring mounted_turn_spring[1] = {
#include "data_inc/D_L17_001C82E8.inc"
};

u32 D_L17_001C82F4[1] = {0}; /* D_L17_001C82F4 */

/* Transformed by the source matrix. */
Vec4 mounted_transform_vector[1] = {
#include "data_inc/D_L17_001C82F8.inc"
};

/* Local point passed to the position transform. */
VectorSlot mounted_transform_point[1] = {
#include "data_inc/D_L17_001C8308.inc"
};

/* Adjusts tilt and its rate. */
MotionSpring mounted_tilt_spring[1] = {
#include "data_inc/D_L17_001C8318.inc"
};

/* Vertex buffers cached by surface index. */
RaceBufferList speed_surface_vertex_buffers[1] = {0}; /* D_L22_0016648C */

/* Border point buffers cached by surface index. */
RaceSurfaceBuffers speed_surface_border_buffers[1] = {
#include "data_inc/D_L22_00166490.inc"
};

/* Number of surfaces queued for the view test. */
u8 speed_surface_queue_count[1] = {0}; /* D_L22_001664A0 */

/* First byte counts surfaces passing the view test. */
u8 speed_surface_visible_count[11] = {
#include "data_inc/D_L22_001664A1.inc"
};

/* Source path for surface buffer allocations. */
char speed_surface_allocation_path[50] = {
#include "data_inc/D_L22_00178DF0.inc"
};

/* Source path for vent mesh allocations. */
char race_vent_allocation_path[34] = {
#include "data_inc/D_L22_00178F90.inc"
};

/* Shown when no other hint is active. */
char airboard_flight_hint[27] = {
#include "data_inc/D_L22_0017B6A0.inc"
};

/* Jump table of a switch in StartVehicleStateAnimation. */
u32 switch_start_vehicle_state_animation[72] = {
#include "data_inc/D_L22_0017BB10.inc"
};
