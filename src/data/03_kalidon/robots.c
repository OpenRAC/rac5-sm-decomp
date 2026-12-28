/* Sound checked before playback on the worker. */
u32 factory_worker_sound[1] = {0}; /* D_L03_0021FF34 */

/* Five directions normalized at setup and transformed during the update. */
PieceDirections red_robot_directions[1] = {
#include "data_inc/D_L03_00221458.inc"
};

/* The torso caches and plays a sound through the first word. */
AddressBlock48 detached_torso_sound_slot[1] = {
#include "data_inc/D_L03_00221E4C.inc"
};

/* Jump table of a switch in SetDroneMode. */
u32 switch_set_drone_mode[16] = {
#include "data_inc/D_L03_00238DD0.inc"
};

/* Piece index selects the identifier passed to the object spawner. */
s32 kalidon_drone_piece_ids[4] = {
#include "data_inc/D_L03_00238F58.inc"
};

/* Piece index selects the matrix key used to place the spawned object. */
s32 kalidon_drone_matrix_keys[4] = {
#include "data_inc/D_L03_00238F68.inc"
};

/* Stored on the spawned piece for its motion update. */
PieceMotion kalidon_drone_piece_motion[1] = {
#include "data_inc/D_L03_00238F78.inc"
};

/* Ranges for the launch vector scale and the size and duration of the piece. */
DebrisLaunch kalidon_drone_piece_launch[1] = {
#include "data_inc/D_L03_00238F90.inc"
};

/* Movement helper takes these with the drone setup. */
f32 kalidon_drone_move_settings[3] = {
#include "data_inc/D_L03_00238FA8.inc"
};

/* Controls the heading update with or without a forward vector. */
f32 kalidon_drone_heading_settings[9] = {
#include "data_inc/D_L03_00238FB4.inc"
};

/* Passed with the goal state to movement helpers. */
f32 kalidon_drone_goal_settings[12] = {
#include "data_inc/D_L03_00238FD8.inc"
};

/* Four bytes passed by value with movement settings. */
u8 kalidon_drone_steps[4] = {
#include "data_inc/D_L03_00239008.inc"
};

u32 D_L03_0023900C[1] = {0}; /* D_L03_0023900C */

u32 D_L03_00239EF8[2] = {0}; /* D_L03_00239EF8 */

/* Jump table of a switch in UpdateFactoryInspector. */
u32 switch_update_factory_inspector[5] = {
#include "data_inc/D_L03_00239F00.inc"
};

u32 D_L03_00239F14[1] = {0}; /* D_L03_00239F14 */

u8 D_L03_00239F6F[13] = {
#include "data_inc/D_L03_00239F6F.inc"
};

/* Passed with the factory inspector path and node. */
HeadingSpring factory_inspector_heading_settings[1] = {
#include "data_inc/D_L03_00239F7C.inc"
};

/* Jump table of a switch in FactoryWorker_Update. */
u32 switch_factory_worker_update[7] = {
#include "data_inc/D_L03_0023A0E0.inc"
};

u32 D_L03_0023A0FC[1] = {0}; /* D_L03_0023A0FC */

u8 D_L03_0023A195[3] = {0}; /* D_L03_0023A195 */

/* Inclusive lower time bound by worker row. */
f32 factory_worker_time_start[4] = {
#include "data_inc/D_L03_0023A198.inc"
};

/* Inclusive upper time bound by worker row. */
f32 factory_worker_time_end[4] = {
#include "data_inc/D_L03_0023A1A8.inc"
};

/* First word compared with the active model entry identifier. */
WorkerModelKeyBlock factory_worker_model_key_block[1] = {
#include "data_inc/D_L03_0023A1B8.inc"
};

u16 D_L03_0023E126[1] = {0}; /* D_L03_0023E126 */

/* Piece index selects the identifier passed to the object spawner. */
s32 kalidon_red_robot_piece_ids[5] = {
#include "data_inc/D_L03_0023E128.inc"
};

u32 D_L03_0023E13C[1] = {0}; /* D_L03_0023E13C */

/* Ranges for the launch vector scale and the size and duration of the piece. */
DebrisLaunch kalidon_red_robot_piece_launch[1] = {
#include "data_inc/D_L03_0023E158.inc"
};

/* Jump table of a switch in UpdateRobotHead. */
u32 switch_update_robot_head[28] = {
#include "data_inc/D_L03_00243BF0.inc"
};

/* Proxy setup saves the result of a lookup on this string. */
char kalidon_robot_head_proxy_class_key[14] = {
#include "data_inc/D_L03_00243CB8.inc"
};

u16 D_L03_00243CC6[1] = {0}; /* D_L03_00243CC6 */

/* Supplied with the robot head goal for movement. */
f32 robot_head_goal_settings[12] = {
#include "data_inc/D_L03_00243DB0.inc"
};

/* Four bytes passed together to the path and goal helpers. */
u8 robot_head_movement_bytes[4] = {
#include "data_inc/D_L03_00243E10.inc"
};

u32 D_L03_00243E14[1] = {0}; /* D_L03_00243E14 */

/* Jump table of a switch in update. */
u32 switch_update_tm_robot_torso_a[33] = {
#include "data_inc/D_L03_00243F70.inc"
};

u32 D_L03_00243FF4[3] = {0}; /* D_L03_00243FF4 */

/* Jump table of a switch in SetRobotState. */
u32 switch_set_robot_state[25] = {
#include "data_inc/D_L03_00244000.inc"
};

u32 D_L03_00244064[1] = {0}; /* D_L03_00244064 */

/* Turn helper receives these with the walker rates. */
f32 kalidon_torso_turn_settings[9] = {
#include "data_inc/D_L03_0024418C.inc"
};

/* Main walker settings used for movement and turning. */
KalidonWalkerTuning kalidon_torso_movement[1] = {
#include "data_inc/D_L03_002441B0.inc"
};

/* Alternate settings for the same turn helper. */
KalidonWalkerTuning kalidon_torso_alt_movement[1] = {
#include "data_inc/D_L03_002441E0.inc"
};

/* Animation bytes passed together to path and turn helpers. */
WalkerAnimations kalidon_torso_animations[1] = {
#include "data_inc/D_L03_00244220.inc"
};

u32 D_L03_00244224[1] = {0}; /* D_L03_00244224 */

/* Jump table of a switch in update. */
u32 switch_update_alternate_tm_robot_torso_a[33] = {
#include "data_inc/D_L03_002458F0.inc"
};

u32 D_L03_00245974[3] = {0}; /* D_L03_00245974 */

/* Jump table of a switch in SetRobotState. */
u32 switch_set_robot_state_2[25] = {
#include "data_inc/D_L03_00245980.inc"
};

u32 D_L03_002459E4[1] = {0}; /* D_L03_002459E4 */

/* The torso uses the movement and turn springs on its path. */
RobotTorsoTuning kalidon_torso_path_settings[1] = {
#include "data_inc/D_L03_00245B00.inc"
};

/* Main movement settings for the second torso update. */
KalidonWalkerTuning kalidon_second_torso_movement[1] = {
#include "data_inc/D_L03_00245B30.inc"
};

/* Alternate turning settings for the second torso update. */
KalidonWalkerTuning kalidon_second_torso_alt_movement[1] = {
#include "data_inc/D_L03_00245B60.inc"
};

/* Turn helper takes these with the explicit facing vector. */
f32 kalidon_torso_facing_settings[4] = {
#include "data_inc/D_L03_00245B90.inc"
};

/* Animation bytes for the second torso update. */
WalkerAnimations kalidon_second_torso_animations[1] = {
#include "data_inc/D_L03_00245BA0.inc"
};

u32 D_L03_00245BA4[1] = {0}; /* D_L03_00245BA4 */
