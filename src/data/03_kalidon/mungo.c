/* Multiplied by the selected health scale when Mungo activates. */
f32 mungo_base_health[1] = {
#include "data_inc/D_L03_002216DC.inc"
};

/* Copied to boss health and used to compute its reciprocal. */
f32 mungo_starting_health[1] = {
#include "data_inc/D_L03_002216E0.inc"
};

/* Copied to base health on conditional activation. */
f32 mungo_base_health_override[1] = {
#include "data_inc/D_L03_002216E4.inc"
};

u32 D_L03_002216E8[1] = {0}; /* D_L03_002216E8 */

/* Selects a health scale and probably counts attempts. */
u32 mungo_health_scale_counter[1] = {0}; /* D_L03_002216EC */

/* Activation hashes a string and saves the result for a later lookup. */
u32 mungo_lookup_key[1] = {0}; /* D_L03_002216F0 */

/* Mungo controller sets up a directional link and tests the enable byte. */
ControllerLinkSettings mungo_controller_link_settings[1] = {
#include "data_inc/D_L03_00221720.inc"
};

/* The first word caches the sound played by the drone. */
AddressBlock16 mungo_drone_state_sound[1] = {
#include "data_inc/D_L03_0022173C.inc"
};

/* Level selects the divisor used to test the spawn count. */
u32 mungo_spawn_intervals[4] = {
#include "data_inc/D_L03_0023F288.inc"
};

/* Hashed for the first argument when spawning both sides. */
char mungo_spawn_first_name[11] = {
#include "data_inc/D_L03_0023F308.inc"
};

u8 D_L03_0023F313[5] = {0}; /* D_L03_0023F313 */

/* Hashed for the second argument when spawning both sides. */
char mungo_spawn_second_name[6] = {
#include "data_inc/D_L03_0023F318.inc"
};

u16 D_L03_0023F31E[1] = {0}; /* D_L03_0023F31E */

/* Activation hashes this string into the saved lookup key. */
char mungo_key_name[15] = {
#include "data_inc/D_L03_0023F320.inc"
};

u8 D_L03_0023F32F[1] = {0}; /* D_L03_0023F32F */

/* Mungo update passes this string with a signed code and mask. */
char kalidon_mungo_help_voice[12] = {
#include "data_inc/D_L03_0023F330.inc"
};

u32 D_L03_0023F33C[1] = {0}; /* D_L03_0023F33C */

/* Initial contact vector copied during the boss update. */
Vec4 mungo_contact_initial[1] = {
#include "data_inc/D_L03_0023F340.inc"
};

/* Jump table of a switch in UpdateMungo. */
u32 switch_update_mungo[39] = {
#include "data_inc/D_L03_0023F350.inc"
};

u16 D_L03_0023F782[3] = {0}; /* D_L03_0023F782 */

/* Side selects the horizontal movement target. */
Vec4 mungo_side_targets[2] = {
#include "data_inc/D_L03_0023F788.inc"
};

/* Side selects the vector supplied to turning and facing tests. */
Vec4 mungo_side_directions[2] = {
#include "data_inc/D_L03_0023F7A8.inc"
};

/* Health multiplier selected by the boss controller. */
f32 mungo_health_scales[4] = {
#include "data_inc/D_L03_0023F7C8.inc"
};

/* First table used before clearing the actor update callback. */
BoneTrailSettings kalidon_mungo_bone_trail[1] = {
#include "data_inc/D_L03_0023F7D8.inc"
};

/* Second table used before clearing the actor update callback. */
BoneSparkSettings kalidon_mungo_bone_sparks[1] = {
#include "data_inc/D_L03_0023F808.inc"
};

/* Count controls the trail loop and speed is sampled between the bounds. */
MungoBurst mungo_trail_burst[1] = {
#include "data_inc/D_L03_0023F840.inc"
};

/* First vector copied to the caller. */
Vec3 mungo_first_output[1] = {
#include "data_inc/D_L03_0023F880.inc"
};

u32 D_L03_0023F88C[1] = {0}; /* D_L03_0023F88C */

/* Second vector copied to the caller. */
Vec3 mungo_second_output[1] = {
#include "data_inc/D_L03_0023F890.inc"
};

u32 D_L03_0023F89C[1] = {0}; /* D_L03_0023F89C */

/* Passed with the boss mover to the movement test. */
f32 mungo_movement_settings[3] = {
#include "data_inc/D_L03_0023F8A0.inc"
};

/* Turn parameters used with an explicit forward vector. */
f32 mungo_forward_turn_settings[12] = {
#include "data_inc/D_L03_0023F8AC.inc"
};

/* Turn parameters used when testing alignment. */
f32 mungo_turn_settings[9] = {
#include "data_inc/D_L03_0023F8DC.inc"
};

char kalidon_mungo_control_resource_strings[123] = {
#include "data_inc/D_L03_0023FA4D.inc"
};

/* Jump table of a switch in update. */
u32 switch_update_mungo_drone[11] = {
#include "data_inc/D_L03_0023FB40.inc"
};

u32 D_L03_0023FB6C[1] = {0}; /* D_L03_0023FB6C */

/* Jump table of a switch in SetMungoDroneState. */
u32 switch_set_mungo_drone_state[11] = {
#include "data_inc/D_L03_0023FB70.inc"
};

u32 D_L03_0023FB9C[1] = {0}; /* D_L03_0023FB9C */

u8 D_L03_0023FC83[5] = {0}; /* D_L03_0023FC83 */

/* Passed with the drone turn rates and direction. */
f32 mungo_drone_turn_settings[4] = {
#include "data_inc/D_L03_0023FC88.inc"
};

/* Three coefficients used to smooth drone speed. */
f32 mungo_drone_speed_spring[3] = {
#include "data_inc/D_L03_0023FC98.inc"
};

u32 D_L03_0023FCA4[1] = {0}; /* D_L03_0023FCA4 */

/* Piece index selects the identifier passed to the object spawner. */
s32 mungo_drone_piece_ids[4] = {
#include "data_inc/D_L03_0023FCA8.inc"
};

/* Piece index selects the matrix key used to place the spawned object. */
s32 mungo_drone_matrix_keys[4] = {
#include "data_inc/D_L03_0023FCB8.inc"
};

/* Stored on the spawned piece for its motion update. */
PieceMotion mungo_drone_piece_motion[1] = {
#include "data_inc/D_L03_0023FCC8.inc"
};

/* Opening ranges set launch vector scale and piece size and duration. */
DroneEffectSettings kalidon_mungo_drone_piece_launch[1] = {
#include "data_inc/D_L03_0023FCE0.inc"
};

u16 D_L03_0023FE16[1] = {0}; /* D_L03_0023FE16 */

/* Shockwave uses the first forty eight horizontal offsets in cyclic order. */
ShockwaveOffsets kalidon_mungo_shockwave_offsets[1] = {
#include "data_inc/D_L03_0023FE18.inc"
};
