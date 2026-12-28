char D_L05_001DE500[8] = {
#include "data_inc/D_L05_001DE500.inc"
};

u8 D_L05_001F6A4C[1] = {0}; /* D_L05_001F6A4C */

u8 D_L05_001F6A4D[3] = {0}; /* D_L05_001F6A4D */

/* Spring stiffness damping and limit steer the forward axis toward the target. */
HeadingSpringSettings outpost_actor_turn_settings[1] = {
#include "data_inc/D_L05_001F6A50.inc"
};

/* Spring stiffness damping and limit steer the forward axis toward the target. */
HeadingSpringSettings hypodermic_turn_settings[1] = {
#include "data_inc/D_L05_001F6A60.inc"
};

/* Flash setup also supplies the bounds for the random sway period. */
OutpostFlashRange hypodermic_flash_settings[1] = {
#include "data_inc/D_L05_001F6A70.inc"
};

/* Lookup caches the sound used by the flying hypodermic. */
DataAddress hypodermic_sound[1] = {0}; /* D_L05_001F6AA4 */

/* Flash settings end with the upper and lower bounds of the random range. */
OutpostFlashRange outpost_boat_flash_settings[1] = {
#include "data_inc/D_L05_001F7658.inc"
};

/* Activation stores the controller object for later access. */
DataAddress outpost_controller_object[1] = {0}; /* D_L05_001F7694 */

/* Passed during activation and again by the controller update. */
f32 outpost_controller_initial_value[1] = {
#include "data_inc/D_L05_001F769C.inc"
};

/* Supplied to the second controller transition call. */
f32 outpost_controller_update_value[1] = {
#include "data_inc/D_L05_001F76A0.inc"
};

/* Cleared after checking the camera outside the room. */
u8 outpost_room_hint_pending[1] = {
#include "data_inc/D_L05_001F76A4.inc"
};

u8 D_L05_001F76A5[3] = {0}; /* D_L05_001F76A5 */

/* Played at the actor with the stored volume and pitch. */
DataAddress outpost_controller_actor_sound[1] = {0}; /* D_L05_001F76A8 */

/* Started through the controller voice slot. */
DataAddress outpost_controller_loop_sound[1] = {0}; /* D_L05_001F76AC */

/* Activation writes zero only when the word is already zero. */
u32 D_L05_001F76B0[1] = {0}; /* D_L05_001F76B0 */

/* Beam update plays this when the voice slot is free. */
DataAddress outpost_beam_voice_sound[1] = {0}; /* D_L05_001F76C4 */

/* Passed to the helper for each subobject. */
EyeSubobjectSettings outpost_grid_subobject_settings[1] = {
#include "data_inc/D_L05_001F76C8.inc"
};

/* Bomb update plays the sound resolved during setup. */
DataAddress outpost_bomb_sound[1] = {0}; /* D_L05_001F771C */

/* Releasing an object clears its indexed slot. */
DataAddress outpost_object_slots[4] = {0}; /* D_L05_001F7720 */

/* Sound played through the object voice slot. */
DataAddress outpost_object_voice[1] = {0}; /* D_L05_001F7730 */

u32 D_L05_001F7734[1] = {0}; /* D_L05_001F7734 */

/* Width and height are set to the same marker size. */
BombMarker outpost_bomb_marker[1] = {
#include "data_inc/D_L05_001F7738.inc"
};

/* Boss plays this sound without saving a voice. */
DataAddress outpost_boss_sound[1] = {0}; /* D_L05_001F775C */

/* Boss plays this sound through its voice slot. */
DataAddress outpost_boss_voice_sound[1] = {0}; /* D_L05_001F7760 */

u32 D_L05_001F7764[1] = {0}; /* D_L05_001F7764 */

/* First message flag selects these position effect parameters. */
f32 outpost_first_message_effect[6] = {
#include "data_inc/D_L05_001F7768.inc"
};

/* Second message flag selects these position effect parameters. */
f32 outpost_second_message_effect[6] = {
#include "data_inc/D_L05_001F7780.inc"
};

/* Third message flag selects these parameters after computing a midpoint. */
f32 outpost_third_message_effect[6] = {
#include "data_inc/D_L05_001F7798.inc"
};

/* Effect handle used with the boss matrix position. */
u32 outpost_boss_position_effect[1] = {0}; /* D_L05_001F77B0 */

u32 D_L05_001F77B4[1] = {0}; /* D_L05_001F77B4 */

/* Default tuning initialisation stores this table pointer. */
u32 outpost_default_tuning_table[14] = {
#include "data_inc/D_L05_001F77B8.inc"
};

/* Used to emit a single particle from the boss emitter. */
s32 outpost_boss_emitter_handle[1] = {
#include "data_inc/D_L05_001F77F0.inc"
};

/* The first word receives an image index for the boss glow. */
DrawWordBlock8 outpost_miniboss_glow_flags[1] = {
#include "data_inc/D_L05_001F77F4.inc"
};

/* Image index inserted before creating the spark effect. */
u32 outpost_spark_flags[1] = {
#include "data_inc/D_L05_001F7804.inc"
};

/* Used to emit a pair of particles. */
u32 outpost_spark_pair_handle[1] = {
#include "data_inc/D_L05_001F7808.inc"
};

/* Passed with the tail and spark direction. */
u32 outpost_spark_tail_handle[1] = {
#include "data_inc/D_L05_001F780C.inc"
};

/* Jump table of a switch in update. */
u32 switch_update_flying_hypo[19] = {
#include "data_inc/D_L05_0020F190.inc"
};

u32 D_L05_0020F1DC[1] = {0}; /* D_L05_0020F1DC */

/* Jump table of a switch in SetCreatureState. */
u32 switch_set_creature_state_3[12] = {
#include "data_inc/D_L05_0020F1E0.inc"
};

u8 D_L05_0020F281[7] = {0}; /* D_L05_0020F281 */

/* Smooths speed using the stored stiffness damping and limit. */
MotionSpring outpost_path_speed_spring[1] = {
#include "data_inc/D_L05_0020F288.inc"
};

u32 D_L05_0020F294[1] = {0}; /* D_L05_0020F294 */

/* Particle density scales with bone length and size spin and lifetime vary within bounds. */
BoneTrailSettings hypodermic_bone_trail[1] = {
#include "data_inc/D_L05_0020F298.inc"
};

char D_L05_0020F328[128] = {
#include "data_inc/D_L05_0020F328.inc"
};

char D_L05_00210468[128] = {
#include "data_inc/D_L05_00210468.inc"
};

/* Jump table of a switch. */
u32 switch_lvl05_boat_update[5] = {
#include "data_inc/D_L05_00210560.inc"
};

u32 D_L05_00210574[1] = {0}; /* D_L05_00210574 */

u8 D_L05_00210605[163] = {
#include "data_inc/D_L05_00210605.inc"
};

u32 D_L05_00210720[12] = {
#include "data_inc/D_L05_00210720.inc"
};

/* Controller displays this line during the timed run. */
char outpost_timer_message[15] = {
#include "data_inc/D_L05_00210750.inc"
};

u8 D_L05_0021075F[1] = {0}; /* D_L05_0021075F */

/* Controller uses this line when the camera leaves the room. */
char outpost_room_hint_message[18] = {
#include "data_inc/D_L05_00210760.inc"
};

u16 D_L05_00210772[3] = {0}; /* D_L05_00210772 */

/* Texture scale copied into the draw parameters. */
TextureCoordinates outpost_draw_scale[1] = {
#include "data_inc/D_L05_00210960.inc"
};

/* Texture scale passed with the scrolling beam. */
TextureCoordinates outpost_beam_scale[1] = {
#include "data_inc/D_L05_002109E8.inc"
};

u32 D_L05_00210BC4[1] = {0}; /* D_L05_00210BC4 */

/* Setup resolves three keys into a second table. */
SetupKindsBlock outpost_setup_kinds[1] = {
#include "data_inc/D_L05_00210BC8.inc"
};

/* Copied to the second vector output. */
Vec3 outpost_second_output_vector[1] = {
#include "data_inc/D_L05_00210E40.inc"
};

u32 D_L05_00210E4C[1] = {0}; /* D_L05_00210E4C */

/* Opening vector copied to the first output. */
PositionBlock outpost_first_output_vector[1] = {
#include "data_inc/D_L05_00210E50.inc"
};

/* Acceleration vector used with initial velocity and elapsed time along the bomb path. */
f32 outpost_bomb_acceleration[4] = {
#include "data_inc/D_L05_00210F50.inc"
};

/* Starts with a three component offset for the falling marker. */
PositionBlock falling_marker_local_offset[1] = {
#include "data_inc/D_L05_00210F60.inc"
};

/* Jump table of a switch in update. */
u32 switch_update_lvl05_mini_boss[11] = {
#include "data_inc/D_L05_00211060.inc"
};

u32 D_L05_0021108C[1] = {0}; /* D_L05_0021108C */

/* Jump table of a switch. */
u32 switch_lvl05_mini_boss_set_state[11] = {
#include "data_inc/D_L05_00211090.inc"
};

u32 D_L05_002110BC[1] = {0}; /* D_L05_002110BC */

u32 D_L05_0021110C[1] = {0}; /* D_L05_0021110C */

/* Spring parameters turn the horizontal heading toward the velocity. */
HeadingSpringSettings outpost_velocity_steering[1] = {
#include "data_inc/D_L05_00211110.inc"
};

/* Two indices used to obtain points on the boss. */
s32 outpost_miniboss_point_ids[2] = {
#include "data_inc/D_L05_00211120.inc"
};

/* Emitter descriptor takes its type from this address. */
HandSparkBlock outpost_miniboss_hand_spark_type[1] = {
#include "data_inc/D_L05_00211128.inc"
};

u32 D_L05_00211314[1] = {0}; /* D_L05_00211314 */

/* Ten pairs of distances along the right and forward axes. */
SparkOffset outpost_spark_offsets[10] = {
#include "data_inc/D_L05_00211318.inc"
};

/* Assigned to a pointer field of the local effect description. */
BurstSettingsBlock outpost_trailing_spawn_settings[1] = {
#include "data_inc/D_L05_00211368.inc"
};

/* Displayed when the secret area timer reaches its threshold. */
char outpost_secret_message[12] = {
#include "data_inc/D_L05_002115B8.inc"
};

u32 D_L05_002115C4[1] = {0}; /* D_L05_002115C4 */

u8 D_L05_0021161F[1] = {0}; /* D_L05_0021161F */

/* Trigger setup passes this address to the buffer builder. */
PositionBlock outpost_trigger_query_center[1] = {
#include "data_inc/D_L05_00211620.inc"
};

/* Successive signatures are resolved into a parallel sound table. */
OutpostSoundLookupBlock outpost_sound_lookup_signatures[1] = {
#include "data_inc/D_L05_00211DA8.inc"
};

u32 D_L05_00212D38[2] = {0}; /* D_L05_00212D38 */

/* Jump table of a switch in SetTargetingObjectState. */
u32 switch_set_targeting_object_state[8] = {
#include "data_inc/D_L05_00212D40.inc"
};

/* Quark doctor uses this spring to turn toward a target. */
MotionSpring doctor_turn_spring[1] = {
#include "data_inc/D_L05_00212DF8.inc"
};

u32 D_L05_00212E04[1] = {0}; /* D_L05_00212E04 */

u32 D_L05_00212E14[1] = {0}; /* D_L05_00212E14 */

/* Local displacement along the attachment axes before emission. */
Vec3 doctor_emission_offset[1] = {
#include "data_inc/D_L05_00212E18.inc"
};

u32 D_L05_00212E24[1] = {0}; /* D_L05_00212E24 */

/* Seeds the three minimum coordinates before computing shape bounds. */
f32 outpost_bounds_min_seed[4] = {
#include "data_inc/D_L05_00212E28.inc"
};

/* Seeds the three maximum coordinates before computing shape bounds. */
f32 outpost_bounds_max_seed[4] = {
#include "data_inc/D_L05_00212E38.inc"
};

char D_L05_00212EA8[128] = {
#include "data_inc/D_L05_00212EA8.inc"
};

u16 D_L05_002144D6[61] = {
#include "data_inc/D_L05_002144D6.inc"
};

/* Ribbon drawing multiplies the first width coordinate by the texture parameter. */
s32 outpost_ribbon_width_u[92] = {
#include "data_inc/D_L05_002165D0.inc"
};

char D_PAL_L05_001DFA00[8] = {
#include "data_inc/D_PAL_L05_001DFA00.inc"
};

u32 D_PAL_L05_001FB6EC[1] = {
#include "data_inc/D_PAL_L05_001FB6EC.inc"
};

char D_PAL_L05_001FB6F0[136] = {
#include "data_inc/D_PAL_L05_001FB6F0.inc"
};
