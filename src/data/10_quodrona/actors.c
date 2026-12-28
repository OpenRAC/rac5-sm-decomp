/* Receives a clamped distance adjustment plus a base shift. */
u32 attached_view_shift[2] = {
#include "data_inc/D_L10_00211804.inc"
};

TubeBandMotion tube_band_motion[2] = {
#include "data_inc/D_L10_00211D98.inc"
};

TubeRingMotion tube_ring_motion[2] = {
#include "data_inc/D_L10_00211E98.inc"
};

TubeTables tube_effect_tables[1] = {
#include "data_inc/D_L10_00211F00.inc"
};

u32 D_L10_00211F14[2] = {
#include "data_inc/D_L10_00211F14.inc"
};

/* Initial heading copied by the blaster shot update. */
Vec4 clone_shot_heading[1] = {
#include "data_inc/D_L10_00225D88.inc"
};

/* Used with the impact frame when the shot stops. */
u32 clone_shot_impact_settings[34] = {
#include "data_inc/D_L10_00225D98.inc"
};

u32 D_L10_00229228[2] = {0}; /* D_L10_00229228 */

/* Jump table of a switch in EliteCloneSpeedy_SetState. */
u32 switch_elite_clone_speedy_set_state[12] = {
#include "data_inc/D_L10_00229230.inc"
};

/* Jump table of a switch in FastClone_UpdateMotion. */
u32 switch_fast_clone_update_motion[12] = {
#include "data_inc/D_L10_00229290.inc"
};

u32 D_L10_0022931C[1] = {0}; /* D_L10_0022931C */

/* Passed to the clone path update. */
f32 fast_clone_path_settings[12] = {
#include "data_inc/D_L10_00229320.inc"
};

/* Passed to the alternate clone path update. */
f32 fast_clone_target_settings[3] = {
#include "data_inc/D_L10_00229350.inc"
};

/* Used with both horizontal velocity components. */
f32 fast_clone_turn_settings[9] = {
#include "data_inc/D_L10_0022935C.inc"
};

/* Used to turn toward the target position. */
f32 fast_clone_target_turn[4] = {
#include "data_inc/D_L10_00229380.inc"
};

/* Offset added to the first output point. */
VectorSlot elite_spawner_point_offset_0[1] = {
#include "data_inc/D_L10_00229618.inc"
};

/* Offset added to the second output point. */
VectorSlot elite_spawner_point_offset_1[1] = {
#include "data_inc/D_L10_00229628.inc"
};

/* Orientation used to place the attached camera. */
ViewBasis attached_view_basis[1] = {
#include "data_inc/D_L10_0022E020.inc"
};

u32 D_L10_0022E044[1] = {0}; /* D_L10_0022E044 */

u16 D_L10_0022E09E[1] = {0}; /* D_L10_0022E09E */

/* Second endpoint of the distance blend. */
Vec3 attached_view_far_offset[1] = {
#include "data_inc/D_L10_0022E0A0.inc"
};

u32 D_L10_0022E0AC[1] = {0}; /* D_L10_0022E0AC */

/* First endpoint of the distance blend. */
Vec3 attached_view_near_offset[1] = {
#include "data_inc/D_L10_0022E0B0.inc"
};

u32 D_L10_0022E0BC[1] = {0}; /* D_L10_0022E0BC */

/* Used to compute the attached view position. */
Vec3 attached_view_local_offset[1] = {
#include "data_inc/D_L10_0022E0C0.inc"
};

u32 D_L10_0022E0CC[1] = {0}; /* D_L10_0022E0CC */

/* Controls pitch and pitch speed. */
MotionSpring attached_view_pitch_spring[1] = {
#include "data_inc/D_L10_0022E0D0.inc"
};

/* Used to place the local frame. */
Vec4 attached_model_origin[1] = {
#include "data_inc/D_L10_0022E100.inc"
};

/* Start point transformed by the local frame. */
Vec4 attached_model_from[1] = {
#include "data_inc/D_L10_0022E110.inc"
};

/* End point transformed by the local frame. */
VectorWithResources attached_model_to[1] = {
#include "data_inc/D_L10_0022E120.inc"
};

/* Positive entries are negated for the selected object. */
f32 attached_effect_strength[14] = {
#include "data_inc/D_L10_0022E428.inc"
};

/* The effect uses the follower count after the motion ranges and before the color limits. */
EffectSlotConfig attached_effect_followers[1] = {
#include "data_inc/D_L10_0022E460.inc"
};

/* Transformed into the destination position. */
u32 attached_effect_local_point[36] = {
#include "data_inc/D_L10_0022E498.inc"
};

u32 D_L10_0022F2D8[2] = {0}; /* D_L10_0022F2D8 */

/* Jump table of a switch in RatchetCloneBlaster_Update. */
u32 switch_ratchet_clone_blaster_update[23] = {
#include "data_inc/D_L10_0022F2E0.inc"
};

u8 D_L10_0022F463[5] = {0}; /* D_L10_0022F463 */

/* Local point used to compute the eye position. */
Vec3 clone_blaster_eye[1] = {
#include "data_inc/D_L10_0022F468.inc"
};

u32 D_L10_0022F474[1] = {0}; /* D_L10_0022F474 */

CloneMovement clone_blaster_steering[1] = {
#include "data_inc/D_L10_0022F478.inc"
};

u32 D_L10_0022F4A0[2] = {0}; /* D_L10_0022F4A0 */

/* Object setup must succeed before activation continues. */
CloneBlasterHooks clone_blaster_spawn_hooks[1] = {
#include "data_inc/D_L10_0022F4A8.inc"
};

u32 D_L10_0022F5A8[2] = {0}; /* D_L10_0022F5A8 */

/* Jump table of a switch in RatchetCloneWrench_Update. */
u32 switch_ratchet_clone_wrench_update[25] = {
#include "data_inc/D_L10_0022F5B0.inc"
};

u8 D_L10_0022F74B[5] = {0}; /* D_L10_0022F74B */

/* Shared by movement and state transition checks. */
f32 clone_wrench_movement[12] = {
#include "data_inc/D_L10_0022F750.inc"
};

/* Object setup must succeed before activation continues. */
CloneWrenchHooks clone_wrench_spawn_hooks[1] = {
#include "data_inc/D_L10_0022F780.inc"
};

/* Jump table of a switch in TrainingDummy_Update. */
u32 switch_training_dummy_update[7] = {
#include "data_inc/D_L10_00232920.inc"
};

u32 D_L10_002329E4[1] = {0}; /* D_L10_002329E4 */

/* Used to initialize and place the dummy member. */
Vec3 training_dummy_offset[1] = {
#include "data_inc/D_L10_002329E8.inc"
};

u32 D_L10_002329F4[1] = {0}; /* D_L10_002329F4 */

/* Used with turn speed and direction. */
f32 training_dummy_turn[4] = {
#include "data_inc/D_L10_002329F8.inc"
};

/* First components control the offset spring. */
QuodronaTrainingData training_dummy_spring[1] = {
#include "data_inc/D_L10_00232A08.inc"
};

u16 D_L10_00232EC2[3] = {0}; /* D_L10_00232EC2 */

/* First key resolved into the tube resource table. */
s32 tube_resource_keys[32] = {
#include "data_inc/D_L10_00232EC8.inc"
};
