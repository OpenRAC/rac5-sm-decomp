/* First field gives the frame duration used for movement and timers. */
FrameStep frame_step_seconds[1] = {
#include "data_inc/D_L01_001EF29C.inc"
};

/* Address of player settings and progress including subtitles and sound volume. */
u32 player_settings_address[1] = {0}; /* D_L01_001F3FAC */

/* Address of the state containing both player records. */
u32 player_state_address[1] = {0}; /* D_L01_001F3FB0 */

/* The status gauge uses consecutive level thresholds to compute progress. */
PlayerLevelTable player_level_thresholds[1] = {
#include "data_inc/D_L01_001F3FD0.inc"
};

/* Player update stores the current player pointer at the start of this block. */
u8 current_player_slot[] = {
#include "data_inc/D_L01_001F45E4.inc"
};

/* Controls the extra player attachment update after the setup test. */
u8 player_marker_found[1] = {0}; /* D_L01_001F45E9 */

u16 D_L01_001F45EA[1] = {0}; /* D_L01_001F45EA */

/* State entry sets the speed target used during player updates. */
f32 player_state_speed_target[1] = {
#include "data_inc/D_L01_001F45EC.inc"
};

/* Player update tests the step index and restores this flag after the passes. */
u8 player_first_update_pass[1] = {
#include "data_inc/D_L01_001F4630.inc"
};

u8 D_L01_001F4631[7] = {0}; /* D_L01_001F4631 */

/* The movement animation selector reads speed limits from three ranges. */
MovementAnimationRange player_motion_ranges[3] = {
#include "data_inc/D_L01_001F4638.inc"
};

u32 D_L01_001F468C[1] = {0}; /* D_L01_001F468C */

/* Wading uses the second range for animation playback. */
MovementAnimationRange player_wading_ranges[2] = {
#include "data_inc/D_L01_001F4690.inc"
};

/* Player state changes pass the second range to the animation helper. */
u32 player_state_motion_ranges[] = {
#include "data_inc/D_L01_001F46C8.inc"
};

/* Used to look up the placement template for an attached part. */
s32 player_attachment_template_key[1] = {
#include "data_inc/D_L01_001F4718.inc"
};

/* Damage converts this duration to the invincibility timer. */
f32 player_invincibility_duration[1] = {
#include "data_inc/D_L01_001F4724.inc"
};

/* State entry takes horizontal coordinates from the saved object. */
s32 player_position_source[1] = {0}; /* D_L01_001F4728 */

/* State entry copies this value before computing vertical velocity. */
f32 player_vertical_motion_initial_value[1] = {
#include "data_inc/D_L01_001F472C.inc"
};

/* Divided by squared time in the gravity calculation. */
f32 player_gravity_numerator[1] = {
#include "data_inc/D_L01_001F4730.inc"
};

/* Scales gravity after initial vertical velocity is set. */
f32 player_gravity_scale[1] = {
#include "data_inc/D_L01_001F4734.inc"
};

/* Sets the time used for vertical velocity and gravity. */
f32 player_vertical_motion_time[1] = {
#include "data_inc/D_L01_001F4738.inc"
};

/* Time argument for the state animation. */
f32 player_state_animation_time[1] = {
#include "data_inc/D_L01_001F473C.inc"
};

/* Lower argument for the random target height. */
f32 player_height_target_min[1] = {0}; /* D_L01_001F4744 */

/* Upper argument for the random target height. */
f32 player_height_target_max[1] = {
#include "data_inc/D_L01_001F4748.inc"
};

/* Upper bound applied to the angle during player update. */
f32 player_angle_limit[1] = {
#include "data_inc/D_L01_001F474C.inc"
};

/* Lower bound applied to the idle value. */
f32 player_idle_floor[1] = {
#include "data_inc/D_L01_001F4750.inc"
};

u32 D_L01_001F4754[1] = {0}; /* D_L01_001F4754 */

/* Scales the computed vertical velocity. */
f32 player_vertical_velocity_scale[1] = {
#include "data_inc/D_L01_001F4758.inc"
};

/* Scales the centered ratio before taking its tangent. */
f32 player_tangent_angle_scale[1] = {
#include "data_inc/D_L01_001F475C.inc"
};

/* Scales the initial advance of the float timer. */
f32 player_float_initial_rate[1] = {
#include "data_inc/D_L01_001F4760.inc"
};

/* Stored alongside the initial advance of the float timer. */
f32 player_float_initial_setting[1] = {
#include "data_inc/D_L01_001F4764.inc"
};

/* Elapsed fraction above which the middle or final rate applies. */
f32 player_float_middle_threshold[1] = {
#include "data_inc/D_L01_001F4768.inc"
};

/* Scales the middle advance of the float timer. */
f32 player_float_middle_rate[1] = {
#include "data_inc/D_L01_001F476C.inc"
};

/* Stored alongside the middle advance of the float timer. */
f32 player_float_middle_setting[1] = {
#include "data_inc/D_L01_001F4770.inc"
};

/* Elapsed fraction above which the final rate applies. */
f32 player_float_final_threshold[1] = {
#include "data_inc/D_L01_001F4774.inc"
};

/* Scales the final advance of the float timer. */
f32 player_float_final_rate[1] = {
#include "data_inc/D_L01_001F4778.inc"
};

/* Stored alongside the final advance of the float timer. */
f32 player_float_final_setting[1] = {
#include "data_inc/D_L01_001F477C.inc"
};

/* The exposure check consumes this flag as an alternative to a full meter. */
u8 exposure_meter_override[12] = {
#include "data_inc/D_L01_001F4780.inc"
};

/* Cleared when resetting player action. */
s32 player_action_reset_state[1] = {0}; /* D_L01_001F478C */

/* Converted to the turn timer when computing a turn angle. */
u32 hero_turn_duration[1] = {
#include "data_inc/D_L01_001F4790.inc"
};

/* Sets the offset length between the held object and the grip. */
f32 held_grip_distance[1] = {
#include "data_inc/D_L01_001F4798.inc"
};

/* Jet drawing receives this settings block for both phases. */
PlayerJetSettings player_jet_settings[1] = {
#include "data_inc/D_L01_001F4840.inc"
};

/* The leading vector is added to the player position for the jet effect. */
PlayerJetOffset player_jet_offset[1] = {
#include "data_inc/D_L01_001F48A8.inc"
};

/* The part hook inserts the resource index into the key used to draw a point. */
u32 player_part_point_key[1] = {
#include "data_inc/D_L01_001F49EC.inc"
};

/* Looks up the bone matrix used by the part hook. */
s32 player_part_bone_key[1] = {
#include "data_inc/D_L01_001F49F8.inc"
};

/* Passed with the object and attachment point. */
s32 attachment_hook_bones[9] = {
#include "data_inc/D_L01_001F49FC.inc"
};

/* Object switching saves the leading health value for later restoration. */
ControlledObjectSave controlled_object_saved_health[1] = {
#include "data_inc/D_L01_001F4A54.inc"
};

/* Suppresses the controller loss callback */
u8 pad_lost_callback_disabled[1] = {0}; /* D_L01_001F6260 */

u8 D_L01_001F6261[3] = {0}; /* D_L01_001F6261 */

/* First word holds the callback for a lost controller */
u32 pad_lost_callback[2] = {
#include "data_inc/D_L01_001F6264.inc"
};

/* Stores the presentation result for each slot */
s32 score_slot_ranks[15] = {
#include "data_inc/D_L01_001FC320.inc"
};

/* Light pointer saved for each attached model */
u32 player_attachment_lights[6] = {0}; /* D_L01_001FCB30 */

/* Set or cleared according to the selected item kind */
u8 input_page_alternate_handler[1] = {0}; /* D_L01_001FEAE4 */

u8 D_L01_001FEAE5[3] = {0}; /* D_L01_001FEAE5 */

MenuItem input_page_first_item[1] = {
#include "data_inc/D_L01_001FEAE8.inc"
};

MenuItem input_page_second_item[1] = {
#include "data_inc/D_L01_001FEBD0.inc"
};

/* The menu indexes these item pointers by selection and display row. */
DataAddress input_page_pointers[2] = {
#include "data_inc/D_L01_001FECB8.inc"
};

/* Points to surface records indexed by ground and contact queries. */
u32 surface_table_base[1] = {0}; /* D_L01_00206DA4 */

/* The player hook moves this pickup until completion clears it. */
u32 active_armor_pickup[] = {
#include "data_inc/D_L01_002071B4.inc"
};

/* Used as a payout object in some levels and a sound reference in others. */
u32 bolt_controller[] = {
#include "data_inc/D_L01_00207404.inc"
};

/* Cached model lookup used to create crate data. */
u32 health_crate_model[] = {
#include "data_inc/D_L01_002074EC.inc"
};

/* Saves an actor pointer for later animation processing. */
DataAddress active_titanium_bolt[1] = {0}; /* D_L01_00208E6C */

/* Multiplayer pickup code reads a sound pointer here. */
u32 nearest_entry_type[3] = {
#include "data_inc/D_L01_00208E80.inc"
};

/* Damage reduction indexed by armor set. */
f32 armor_set_defense[8] = {
#include "data_inc/D_L01_0020B4B0.inc"
};

/* The first fourteen records contain four slot keys and a value each. */
u32 equipment_set_entries[] = {
#include "data_inc/D_L01_0020B810.inc"
};

/* Damage calculation multiplies the amount by this factor. */
f32 electro_torso_damage_scale[1] = {
#include "data_inc/D_L01_0020DA28.inc"
};

/* Final argument of the ground height query during launch. */
f32 launched_player_ground_probe_parameter[1] = {
#include "data_inc/D_L01_0020DE44.inc"
};

/* Sets the up direction during player updates. */
Vec3 player_up_vector[1] = {
#include "data_inc/D_L01_0020DE60.inc"
};

u32 D_L01_0020DE6C[1] = {0}; /* D_L01_0020DE6C */

/* Jump table of a switch in SetHeroPartVisible. */
u32 switch_set_hero_part_visible[6] = {
#include "data_inc/D_L01_0020DE70.inc"
};

/* Supplies both keys for the Clank attachment. */
char clank_attachment_name[10] = {
#include "data_inc/D_L01_0020DEA8.inc"
};

u16 D_L01_0020DEB2[3] = {0}; /* D_L01_0020DEB2 */

/* Supplies both keys for the helipack attachment. */
char helipack_attachment_name[9] = {
#include "data_inc/D_L01_0020DEB8.inc"
};

u8 D_L01_0020DEC1[15] = {0}; /* D_L01_0020DEC1 */

/* Jump table of a switch in LeaveHeroState. */
u32 switch_leave_hero_state[70] = {
#include "data_inc/D_L01_0020DED0.inc"
};

u32 D_L01_0020DFE8[2] = {0}; /* D_L01_0020DFE8 */

/* Jump table of a switch in EnterPlayerState. */
u32 switch_enter_player_state[80] = {
#include "data_inc/D_L01_0020DFF0.inc"
};

/* Jump table of a switch in SetPlayerActionFlags. */
u32 switch_set_player_action_flags[73] = {
#include "data_inc/D_L01_0020E130.inc"
};

/* First dot product threshold when snapping to ground. */
f32 landing_first_dot_limit[1] = {
#include "data_inc/D_L01_0020E254.inc"
};

/* Second dot product threshold when snapping to ground. */
f32 landing_second_dot_limit[1] = {
#include "data_inc/D_L01_0020E258.inc"
};

u32 D_L01_0020E25C[1] = {0}; /* D_L01_0020E25C */

/* Jump table of a switch in UpdatePlayerState. */
u32 switch_update_player_state[79] = {
#include "data_inc/D_L01_0020E260.inc"
};

/* Pose completion indexes the cooldown by level. Restart also reads the final delay directly. */
f32 restartable_move_cooldowns[3] = {
#include "data_inc/D_L01_0020E3B8.inc"
};

/* The interaction search takes its bounds from the leading vector. */
VectorBlock player_search_box[1] = {
#include "data_inc/D_L01_0020E488.inc"
};

u32 D_L01_0020E518[2] = {0}; /* D_L01_0020E518 */

/* Jump table of a switch in StartHeroStateAnimation. */
u32 switch_start_hero_state_animation[6] = {
#include "data_inc/D_L01_0020E520.inc"
};

/* Search extent used to find a zip line ahead. */
VectorSlot zip_line_search_extent[1] = {
#include "data_inc/D_L01_0020E5E8.inc"
};

/* Converted to a key for the zip line search. */
char zip_line_lookup_name[18] = {
#include "data_inc/D_L01_0020E5F8.inc"
};

/* Jump table of a switch in StartHeroMovementState. */
u32 switch_start_hero_movement_state[11] = {
#include "data_inc/D_L01_0020E780.inc"
};

/* Jump table of a switch in EnterHeroMovementState. */
u32 switch_enter_hero_movement_state[10] = {
#include "data_inc/D_L01_0020E880.inc"
};

/* Lean selected when the stick input is zero or negative. */
f32 ride_nonpositive_stick_lean[1] = {
#include "data_inc/D_L01_0020EA78.inc"
};

/* Jump table of a switch in UpdateLaunchedPlayer. */
u32 switch_update_launched_player[7] = {
#include "data_inc/D_L01_0020ED30.inc"
};

/* The leading vector supplies the second held item offset. */
u32 held_item_second_offset[] = {
#include "data_inc/D_L01_0020EE90.inc"
};

/* The first words supply colors for the melee arc. */
u32 melee_arc_colors[272] = {
#include "data_inc/D_L01_00216D00.inc"
};

char player_config_key_18[10] = {
#include "data_inc/D_L01_00217B38.inc"
};

u16 D_L01_00217B42[3] = {0}; /* D_L01_00217B42 */

u32 D_L01_00217B48[1] = {
#include "data_inc/D_L01_00217B48.inc"
};

u32 D_L01_00217B4C[9] = {
#include "data_inc/D_L01_00217B4C.inc"
};

char player_config_key_19[11] = {
#include "data_inc/D_L01_00217B70.inc"
};

u8 D_L01_00217B7B[5] = {0}; /* D_L01_00217B7B */

u32 D_L01_00217B80[1] = {
#include "data_inc/D_L01_00217B80.inc"
};

u32 D_L01_00217B84[9] = {
#include "data_inc/D_L01_00217B84.inc"
};

char player_config_key_20[14] = {
#include "data_inc/D_L01_00217BA8.inc"
};

u16 D_L01_00217BB6[1] = {0}; /* D_L01_00217BB6 */

u32 D_L01_00217BB8[1] = {
#include "data_inc/D_L01_00217BB8.inc"
};

u32 D_L01_00217BBC[9] = {
#include "data_inc/D_L01_00217BBC.inc"
};

char player_config_key_21[6] = {
#include "data_inc/D_L01_00217BE0.inc"
};

u16 D_L01_00217BE6[1] = {0}; /* D_L01_00217BE6 */

u32 D_L01_00217BE8[1] = {
#include "data_inc/D_L01_00217BE8.inc"
};

u32 D_L01_00217BEC[3] = {
#include "data_inc/D_L01_00217BEC.inc"
};

char player_config_key_22[5] = {
#include "data_inc/D_L01_00217BF8.inc"
};

u8 D_L01_00217BFD[3] = {0}; /* D_L01_00217BFD */

u32 D_L01_00217C00[1] = {
#include "data_inc/D_L01_00217C00.inc"
};

char D_L01_00217C04[12] = {
#include "data_inc/D_L01_00217C04.inc"
};

char player_config_key_23[10] = {
#include "data_inc/D_L01_00217C10.inc"
};

u16 D_L01_00217C1A[3] = {0}; /* D_L01_00217C1A */

u32 D_L01_00217C20[1] = {
#include "data_inc/D_L01_00217C20.inc"
};

/* Copied as a four component vector during effect initialization. */
Vec4 shared_homogeneous_origin[1] = {
#include "data_inc/D_L01_00217E68.inc"
};

/* Starts with damage records indexed by the hit type. */
AttackDamageWithResources attack_damage_entries[1] = {
#include "data_inc/D_L01_00218D58.inc"
};

/* Passed with the count during agent level setup. */
u32 agent_level_setup_input[4] = {
#include "data_inc/D_L01_0021B438.inc"
};

/* Resource names follow the settings. */
s32 area_damage_hit_rows[] = {
#include "data_inc/D_L01_0021BD70.inc"
};

/* Resource names follow the settings. */
LocalVector armor_pickup_local_point[1] = {
#include "data_inc/D_L01_0021C210.inc"
};

/* Passed with the direction when starting a bolt fall. */
u32 bolt_fall_settings[4] = {
#include "data_inc/D_L01_0021D380.inc"
};

/* Compared with the key for each bolt size. */
u32 bolt_size_keys[3] = {
#include "data_inc/D_L01_0021D390.inc"
};

/* Resource names follow the settings. */
BoltLinks bolt_controller_link_data[1] = {
#include "data_inc/D_L01_0021D480.inc"
};

/* First coordinate by timed hit index. */
f32 timed_hit_x_values[4] = {
#include "data_inc/D_L01_0021EA18.inc"
};

/* Second coordinate by timed hit index. */
f32 timed_hit_y_values[4] = {
#include "data_inc/D_L01_0021EA28.inc"
};

/* Jump table of a switch in UpdateHealthPickup. */
u32 switch_update_health_pickup[6] = {
#include "data_inc/D_L01_00225310.inc"
};

/* Jump table of a switch in PlaceRatchetContactMarks. */
u32 switch_place_ratchet_contact_marks[26] = {
#include "data_inc/D_L01_00225500.inc"
};

/* Joint index for each foot contact mark. */
s32 ratchet_contact_joints[2] = {
#include "data_inc/D_L01_002255A0.inc"
};

/* Scales the forward vector for each contact mark. */
ContactMarkData ratchet_contact_forward_scales[1] = {
#include "data_inc/D_L01_002255A8.inc"
};

/* Jump table of a switch in RatchetShipAnimation_activate. */
u32 switch_ratchet_ship_animation_activate[24] = {
#include "data_inc/D_L01_002259A0.inc"
};

/* Jump table of a switch in UpdateRatchetShipAnimation. */
u32 switch_update_ratchet_ship_animation[7] = {
#include "data_inc/D_L01_00225A00.inc"
};

/* Indexed thresholds compared with animation progress. */
u32 sharkagator_progress_thresholds[34] = {
#include "data_inc/D_L01_002266B8.inc"
};

/* Local point transformed by the bolt matrix. */
Vec4 titanium_bolt_local_point[1] = {
#include "data_inc/D_L01_002286B8.inc"
};

/* First swing parameter by index. */
f32 titanium_bolt_swing_first[2] = {
#include "data_inc/D_L01_002286C8.inc"
};

/* Color selected by the bolt effect index. */
s32 titanium_bolt_colors[2] = {
#include "data_inc/D_L01_002286D0.inc"
};

/* Second swing parameter by index. */
f32 titanium_bolt_swing_second[2] = {
#include "data_inc/D_L01_002286D8.inc"
};

/* Third swing parameter by index. */
f32 titanium_bolt_swing_third[2] = {
#include "data_inc/D_L01_002286E0.inc"
};

/* Fourth swing parameter by index. */
f32 titanium_bolt_swing_fourth[2] = {
#include "data_inc/D_L01_002286E8.inc"
};

/* First motion parameter indexed by damage level. */
f32 enemy_damage_motion_first[4] = {
#include "data_inc/D_L01_00228A00.inc"
};

/* Second motion parameter indexed by damage level. */
f32 enemy_damage_motion_second[4] = {
#include "data_inc/D_L01_00228A10.inc"
};

/* Jump table of a switch in StrikeGroundForArmor. */
u32 switch_strike_ground_for_armor[12] = {
#include "data_inc/D_L01_0022A070.inc"
};

/* Points selected by index during a melee strike. */
Vec3 melee_points[8] = {
#include "data_inc/D_L01_0022A0A0.inc"
};

/* Damage indexed by upgrade and weapon level. */
f32 melee_hit_damage[34] = {
#include "data_inc/D_L01_0022A170.inc"
};

/* Jump table of a switch in UpdateDerbyPowerupHealth. */
u32 switch_update_derby_powerup_health[5] = {
#include "data_inc/D_L04_00239810.inc"
};

/* Effect mode selects the stored vector or a scaled copy. */
EmitterVector vehicle_damage_attached_preset[1] = {
#include "data_inc/D_L04_00244830.inc"
};

u8 D_L16_001C2EA1[15] = {0}; /* D_L16_001C2EA1 */

/* Jump table of a switch in LeavePlayerState. */
u32 switch_leave_player_state[70] = {
#include "data_inc/D_L16_001C2EB0.inc"
};

u32 D_L16_001C2FC8[2] = {0}; /* D_L16_001C2FC8 */

/* Jump table of a switch in EnterPlayerState. */
u32 switch_enter_player_state_2[80] = {
#include "data_inc/D_L16_001C2FD0.inc"
};

u32 D_L16_001C323C[1] = {0}; /* D_L16_001C323C */

/* Jump table of a switch in UpdatePlayerState. */
u32 switch_update_player_state_2[79] = {
#include "data_inc/D_L16_001C3240.inc"
};

/* Jump table of a switch in EnterNextHeroState. */
u32 switch_enter_next_hero_state[11] = {
#include "data_inc/D_L16_001C3640.inc"
};

/* Jump table of a switch in EnterHeroMovementState. */
u32 switch_enter_hero_movement_state_2[10] = {
#include "data_inc/D_L16_001C3740.inc"
};

/* Jump table of a switch in UpdatePlayerOnTrack. */
u32 switch_update_player_on_track[9] = {
#include "data_inc/D_L16_001C3790.inc"
};

/* Jump table of a switch in StrikeGroundForArmor. */
u32 switch_strike_ground_for_armor_2[12] = {
#include "data_inc/D_L16_001D92B0.inc"
};

/* Next vertex followed when searching for a usable point. */
u8 boost_pickup_next_vertex[60] = {
#include "data_inc/D_L22_001660E8.inc"
};

u32 D_L22_00166124[1] = {0}; /* D_L22_00166124 */

/* Paired vertex cleared with its partner after contact. */
u8 boost_pickup_paired_vertex[60] = {
#include "data_inc/D_L22_00166128.inc"
};

u32 D_L22_00166164[1] = {0}; /* D_L22_00166164 */

/* Horizontal grid coordinate indexed by vertex. */
f32 boost_pickup_vertex_x[60] = {
#include "data_inc/D_L22_00166168.inc"
};

/* Second grid coordinate indexed by vertex. */
f32 boost_pickup_vertex_y[60] = {
#include "data_inc/D_L22_00166258.inc"
};

/* Cached vertex buffers indexed by pickup instance. */
RaceBufferList boost_pickup_vertex_buffers[1] = {0}; /* D_L22_00166348 */

u32 D_L22_0016634C[1] = {0}; /* D_L22_0016634C */

/* Assigned to the arc during pickup activation. */
u32 boost_pickup_arc_data[40] = {
#include "data_inc/D_L22_00166350.inc"
};

/* Frame interval used to wrap the boost timer. */
RaceBoostTuning boost_pickup_tuning[1] = {
#include "data_inc/D_L22_001663F0.inc"
};

/* Number of pickups queued for the view test. */
u8 boost_pickup_queue_count[1] = {0}; /* D_L22_00166458 */

/* Number of pickups inside the view. */
u8 boost_pickup_visible_count[1] = {0}; /* D_L22_00166459 */

/* Button mask remembered until a matching second tap. */
s32 skyboard_last_tap_button[1] = {0}; /* D_L22_001668BC */

/* Source path for boost buffer allocations. */
char boost_pickup_allocation_path[48] = {
#include "data_inc/D_L22_00178998.inc"
};
