char D_L16_0019AC00[8] = {
#include "data_inc/D_L16_0019AC00.inc"
};

/* Incremented for missing markers before spawning. */
u32 mp_marker_spawn_counter[1] = {0}; /* D_L16_001BDC40 */

/* Setup replaces the packed index bits in this word. */
u32 mp_packed_lookup_key[1] = {
#include "data_inc/D_L16_001BDDFC.inc"
};

/* Passed to initialization and later used with the stored handle. */
SparkColorEnvelope mp_actor_colour_envelope[1] = {
#include "data_inc/D_L16_001BDE00.inc"
};

/* The first word is passed with the object position. */
s32 mp_actor_joint_id[3] = {
#include "data_inc/D_L16_001BDE48.inc"
};

/* First packed effect identifier registered for the mutant cow. */
u32 mp_cow_first_effect[1] = {
#include "data_inc/D_L16_001BDE54.inc"
};

/* Second packed effect identifier registered for the mutant cow. */
u32 mp_cow_second_effect[1] = {
#include "data_inc/D_L16_001BDE58.inc"
};

/* The first word holds the head of a linked list. */
AddressBlock32 mp_linked_object_head[1] = {
#include "data_inc/D_L16_001BDFA4.inc"
};

/* Packed identifier used to draw step markers. */
u32 mp_step_marker_id[1] = {
#include "data_inc/D_L16_001BE00C.inc"
};

/* Sound read by the silo door update. */
DataAddress mp_silo_door_sound[1] = {0}; /* D_L16_001BE304 */

/* Base horizontal size of a water tile. */
f32 mp_water_tile_size[1] = {
#include "data_inc/D_L16_001BE3B8.inc"
};

/* Accumulated elapsed time used to animate water height. */
f32 mp_water_wave_time[1] = {0}; /* D_L16_001BE3BC */

u16 D_L16_001CCC52[3] = {0}; /* D_L16_001CCC52 */

u32 D_L16_001CCC58[10] = {
#include "data_inc/D_L16_001CCC58.inc"
};

u32 D_L16_001D1EF8[2] = {0}; /* D_L16_001D1EF8 */

/* Jump table of a switch in UpdateCrabMP. */
u32 switch_update_crab_mp[23] = {
#include "data_inc/D_L16_001D1F00.inc"
};

u32 D_L16_001D1F5C[1] = {0}; /* D_L16_001D1F5C */

/* Jump table of a switch in SetCreatureState. */
u32 switch_set_creature_state_5[27] = {
#include "data_inc/D_L16_001D1F60.inc"
};

u32 D_L16_001D1FCC[1] = {0}; /* D_L16_001D1FCC */

/* Jump table of a switch in UpdateRobotTorsoState. */
u32 switch_update_robot_torso_state[33] = {
#include "data_inc/D_L16_001D4440.inc"
};

u32 D_L16_001D44C4[3] = {0}; /* D_L16_001D44C4 */

/* Jump table of a switch in EnterRobotState. */
u32 switch_enter_robot_state[23] = {
#include "data_inc/D_L16_001D44D0.inc"
};

u32 D_L16_001D452C[1] = {0}; /* D_L16_001D452C */

u16 D_L16_001D45AA[3] = {0}; /* D_L16_001D45AA */

/* Thresholds checked for the first two steps. */
f32 mp_probe_step_thresholds[5] = {
#include "data_inc/D_L16_001D45B0.inc"
};

/* Movement settings passed with the robot torso goal. */
f32 mp_torso_path_settings[9] = {
#include "data_inc/D_L16_001D45C4.inc"
};

/* Settings passed with the robot torso target. */
f32 mp_torso_target_settings[12] = {
#include "data_inc/D_L16_001D45E8.inc"
};

/* First four bytes passed by value to the robot torso target check. */
u32 mp_attack_steering[32] = {
#include "data_inc/D_L16_001D4628.inc"
};

u16 D_L16_001D4F6E[77] = {
#include "data_inc/D_L16_001D4F6E.inc"
};

char D_L16_001D5200[120] = {
#include "data_inc/D_L16_001D5200.inc"
};

u32 D_L16_001D59E8[2] = {0}; /* D_L16_001D59E8 */

/* Jump table of a switch in UpdateMultiplayerEnemyFirstPass. */
u32 switch_update_multiplayer_enemy_first_pass[12] = {
#include "data_inc/D_L16_001D59F0.inc"
};

/* Jump table of a switch in UpdateMultiplayerEnemy. */
u32 switch_update_multiplayer_enemy[12] = {
#include "data_inc/D_L16_001D5A20.inc"
};

/* Jump table of a switch in SetMutantPhase. */
u32 switch_set_mutant_phase[12] = {
#include "data_inc/D_L16_001D5A50.inc"
};

SurfaceMotion mp_chase_settings[1] = {
#include "data_inc/D_L16_001D5A80.inc"
};

u32 D_L16_001D5A9C[9] = {
#include "data_inc/D_L16_001D5A9C.inc"
};

SurfaceMotion mp_surface_movement_settings[1] = {
#include "data_inc/D_L16_001D5AC0.inc"
};

u32 D_L16_001D5ADC[9] = {
#include "data_inc/D_L16_001D5ADC.inc"
};

/* Shared argument for both positions in the record. */
MatchSpawnEffect mp_unlink_cloud[1] = {
#include "data_inc/D_L16_001D5B00.inc"
};

char D_L16_001D5F1C[124] = {
#include "data_inc/D_L16_001D5F1C.inc"
};

/* Matrix copied when the power cell activates or drops. */
MatchCellMatrix mp_cell_orientation[1] = {
#include "data_inc/D_L16_001D65D8.inc"
};

u32 D_L16_001D65FC[1] = {0}; /* D_L16_001D65FC */

/* Announces a cell dropped by the second team. */
char mp_second_team_drop_hint[18] = {
#include "data_inc/D_L16_001D6600.inc"
};

u16 D_L16_001D6612[3] = {0}; /* D_L16_001D6612 */

/* Announces a cell dropped by the first team. */
char mp_first_team_drop_hint[17] = {
#include "data_inc/D_L16_001D6618.inc"
};

u8 D_L16_001D6629[7] = {0}; /* D_L16_001D6629 */

/* Power cell hint selected by the third flag bit. */
char mp_owner_hint_first[21] = {
#include "data_inc/D_L16_001D6630.inc"
};

u8 D_L16_001D6645[3] = {0}; /* D_L16_001D6645 */

/* Power cell hint selected by the second flag bit. */
char mp_owner_hint_second[20] = {
#include "data_inc/D_L16_001D6648.inc"
};

u32 D_L16_001D665C[1] = {0}; /* D_L16_001D665C */

/* Additional hint for the same player under the second flag bit. */
char mp_owner_hint_third[23] = {
#include "data_inc/D_L16_001D6660.inc"
};

u8 D_L16_001D6677[1] = {0}; /* D_L16_001D6677 */

/* Spring parameters shared by the tumble axis and angle. */
MotionSpring mp_cell_tumble_spring[1] = {
#include "data_inc/D_L16_001D6678.inc"
};

u32 D_L16_001D6684[1] = {0}; /* D_L16_001D6684 */

/* Factors used with the current step to select marker size. */
f32 mp_step_marker_factors[6] = {
#include "data_inc/D_L16_001D6688.inc"
};

/* Distances along the marker direction. */
f32 mp_step_marker_offsets[6] = {
#include "data_inc/D_L16_001D66A0.inc"
};

/* Shown when the canister reaches capacity. */
char mp_generator_powered_hint[23] = {
#include "data_inc/D_L16_001D6878.inc"
};

u8 D_L16_001D688F[1] = {0}; /* D_L16_001D688F */

/* Offsets in rows of three vectors indexed by canister and cell count. */
MatchCellOffsets mp_cell_offsets[1] = {0}; /* D_L16_001D6900 */

/* Groups of twelve floats combined in different orders to build records. */
f32 mp_template_pieces[60] = {
#include "data_inc/D_L16_001D69E0.inc"
};

u32 D_L16_001D6C04[1] = {0}; /* D_L16_001D6C04 */

/* Shown to the player carrying the cell. */
char mp_deliver_cell_hint[18] = {
#include "data_inc/D_L16_001D6C08.inc"
};

u16 D_L16_001D6C1A[3] = {0}; /* D_L16_001D6C1A */

u16 D_L16_001D6C7A[3] = {0}; /* D_L16_001D6C7A */

/* Initial spring parameters control the moving spawner pad. */
SpawnerSpring mp_cell_spawner_spring[1] = {
#include "data_inc/D_L16_001D6C80.inc"
};

char D_L16_001D74D3[133] = {
#include "data_inc/D_L16_001D74D3.inc"
};

/* Jump table of a switch in RobotHeadMP_update. */
u32 switch_robot_head_mp_update[13] = {
#include "data_inc/D_L16_001D75D0.inc"
};

u32 D_L16_001D7604[3] = {0}; /* D_L16_001D7604 */

u32 D_L16_001D7610[12] = {
#include "data_inc/D_L16_001D7610.inc"
};

u32 D_L16_001D768C[4] = {
#include "data_inc/D_L16_001D768C.inc"
};

/* Turning parameters used with the target position. */
f32 mp_robot_head_turn_settings[9] = {
#include "data_inc/D_L16_001D769C.inc"
};

/* Passed with the robot head target and animations. */
u32 mp_robot_head_target_settings[16] = {
#include "data_inc/D_L16_001D76C0.inc"
};

/* First four bytes copied as animation settings for the target check. */
MatchRobotAttackBlock mp_robot_head_attack_animations[1] = {
#include "data_inc/D_L16_001D7720.inc"
};

/* Hint addressed to the targeted player. */
char mp_sharkagator_hint[17] = {
#include "data_inc/D_L16_001D7C68.inc"
};

u8 D_L16_001D7C79[7] = {0}; /* D_L16_001D7C79 */

/* Used for the second team in the alternate round mode. */
char mp_silo_team_notice[17] = {
#include "data_inc/D_L16_001D8268.inc"
};

u8 D_L16_001D8279[7] = {0}; /* D_L16_001D8279 */

/* Used for the remaining silo door announcements. */
char mp_silo_default_notice[16] = {
#include "data_inc/D_L16_001D8280.inc"
};

/* The search copies three identifiers from the start of the block. */
MatchIdBlock mp_class_item_callback_ids[1] = {
#include "data_inc/D_L16_001D8290.inc"
};

u32 D_L16_001D83F4[1] = {0}; /* D_L16_001D83F4 */

/* Initial spring parameters turn the flight axis toward the path. */
SpringBlock mp_flight_spring[1] = {
#include "data_inc/D_L16_001D83F8.inc"
};

/* Shown to a player inside the entrance trigger. */
char mp_crank_hint[16] = {
#include "data_inc/D_L16_001D8D68.inc"
};

char D_L16_001D8DCC[124] = {
#include "data_inc/D_L16_001D8DCC.inc"
};

char D_L16_001D8EC0[8] = {
#include "data_inc/D_L16_001D8EC0.inc"
};

/* Supplies the first components of the three water axes. */
VectorSlot water_wave_axis_x[1] = {
#include "data_inc/D_L16_001D8EC8.inc"
};

/* Supplies the vertical components of the three water axes. */
VectorSlot water_wave_axis_y[1] = {
#include "data_inc/D_L16_001D8ED8.inc"
};

/* Supplies the depth components of the three water axes. */
VectorSlot water_wave_axis_z[1] = {
#include "data_inc/D_L16_001D8EE8.inc"
};

char D_PAL_L16_0019BF80[8] = {
#include "data_inc/D_PAL_L16_0019BF80.inc"
};
