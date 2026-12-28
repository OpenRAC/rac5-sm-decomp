/* Medic turret compares its timer with this delay. */
f32 medic_turret_time_threshold[1] = {
#include "data_inc/D_L06_001F774C.inc"
};

/* Shield update plays the resolved sound with its own settings. */
DataAddress medic_bot_shield_sound[1] = {0}; /* D_L06_001F777C */

/* Shield setup stores the angle and its cosine and sine. */
ShieldSetup medic_bot_shield_setup[1] = {
#include "data_inc/D_L06_001F7780.inc"
};

/* Symmetric random range for emitted particle size. */
f32 robot_head_size_spread[1] = {
#include "data_inc/D_L06_001F7E14.inc"
};

/* Growth passed to the robot head particle emitter. */
f32 robot_head_particle_growth[1] = {
#include "data_inc/D_L06_001F7E18.inc"
};

/* First frame argument for robot head particles. */
f32 robot_head_particle_frames_a[1] = {
#include "data_inc/D_L06_001F7E1C.inc"
};

/* Second frame argument for robot head particles. */
f32 robot_head_particle_frames_b[1] = {
#include "data_inc/D_L06_001F7E20.inc"
};

/* Symmetric random range for particle turn. */
f32 robot_head_turn_spread[1] = {
#include "data_inc/D_L06_001F7E24.inc"
};

/* Symmetric random range for particle spin. */
f32 robot_head_spin_spread[1] = {0}; /* D_L06_001F7E28 */

/* Packed particle color passed to the emitter. */
u32 robot_head_particle_color[1] = {
#include "data_inc/D_L06_001F7E2C.inc"
};

/* Symmetric random range for emission rate. */
f32 robot_head_rate_spread[1] = {0}; /* D_L06_001F7E30 */

/* First word limits the particle emission loop. */
u32 robot_head_particle_count[2] = {
#include "data_inc/D_L06_001F7E34.inc"
};

/* Spoken help line requested by the medic turret. */
char medic_turret_help_line[20] = {
#include "data_inc/D_L06_00211A38.inc"
};

u32 D_L06_00211A4C[1] = {0}; /* D_L06_00211A4C */

/* Jump table of a switch. */
u32 switch_lvl06_medic_turret_update[7] = {
#include "data_inc/D_L06_00211A50.inc"
};

/* Passed to the proxy setup during turret activation. */
u32 medic_turret_proxy_settings[8] = {
#include "data_inc/D_L06_00211C20.inc"
};

/* Pitch components use the same spring while aiming. */
MotionSpring medic_turret_pitch_spring[1] = {
#include "data_inc/D_L06_00211C40.inc"
};

u32 D_L06_00211C4C[1] = {0}; /* D_L06_00211C4C */

/* Turret update submits the low byte of each entry. */
s32 medic_turret_event_ids[2] = {
#include "data_inc/D_L06_00211C50.inc"
};

/* Jump table of a switch in MedicBot_Update. */
u32 switch_medic_bot_update[17] = {
#include "data_inc/D_L06_002120D0.inc"
};

u32 D_L06_00212114[3] = {0}; /* D_L06_00212114 */

/* Jump table of a switch in SetCarrierEnemyState. */
u32 switch_set_carrier_enemy_state[17] = {
#include "data_inc/D_L06_00212120.inc"
};

u32 D_L06_00212164[1] = {0}; /* D_L06_00212164 */

u16 D_L06_0021225E[1] = {0}; /* D_L06_0021225E */

/* Path follower uses these values with the current waypoint. */
f32 medic_bot_path_settings[3] = {
#include "data_inc/D_L06_00212260.inc"
};

/* Forward alignment uses the leading spring settings. */
f32 medic_bot_forward_settings[9] = {
#include "data_inc/D_L06_0021226C.inc"
};

/* Path movement uses these values with the outside flag. */
f32 medic_bot_path_step[3] = {
#include "data_inc/D_L06_00212290.inc"
};

/* Turn toward a point is tested against an alignment threshold. */
f32 medic_bot_point_turn[9] = {
#include "data_inc/D_L06_0021229C.inc"
};

/* Movement result controls the next medic bot action. */
f32 medic_bot_path_move[12] = {
#include "data_inc/D_L06_002122C0.inc"
};

/* Color passed to the medic bot path follower. */
u8 medic_bot_path_color[4] = {
#include "data_inc/D_L06_002122F0.inc"
};

u32 D_L06_002122F4[1] = {0}; /* D_L06_002122F4 */

/* The medic bot chooses handlers and a radius by the class of the held object. */
MedicHandler medic_bot_handlers[2] = {
#include "data_inc/D_L06_002122F8.inc"
};

/* Object keys for five pieces created at joints. */
s32 carrier_debris_keys[6] = {
#include "data_inc/D_L06_00212318.inc"
};

/* Launch settings for pieces thrown from carrier joints. */
DebrisLaunch carrier_debris_launch[1] = {
#include "data_inc/D_L06_00212348.inc"
};

/* The debris helper reads signed joint indices. The last word is unidentified. */
CarrierJoints carrier_debris_joints[1] = {
#include "data_inc/D_L06_00212360.inc"
};

/* Address stored in each spawned piece record. */
u32 carrier_debris_data[16] = {
#include "data_inc/D_L06_00212378.inc"
};

/* Jump table of a switch in update. */
u32 switch_update_tm_robot_head_c[33] = {
#include "data_inc/D_L06_00216200.inc"
};

u32 D_L06_00216284[3] = {0}; /* D_L06_00216284 */

/* Jump table of a switch in SetRobotHeadMode. */
u32 switch_set_robot_head_mode[26] = {
#include "data_inc/D_L06_00216290.inc"
};

u16 D_L06_0021640E[1] = {0}; /* D_L06_0021640E */

/* Speed and turn settings used when the head is not alerted. */
RobotHeadTuning robot_head_normal_motion[1] = {
#include "data_inc/D_L06_00216410.inc"
};

/* Color used when following a path. */
u8 robot_head_path_color[4] = {
#include "data_inc/D_L06_00216490.inc"
};

u32 D_L06_00216494[1] = {0}; /* D_L06_00216494 */

/* Class key selects the carried object callbacks and animation. */
HeadVariant robot_head_variants[2] = {
#include "data_inc/D_L06_00216498.inc"
};
