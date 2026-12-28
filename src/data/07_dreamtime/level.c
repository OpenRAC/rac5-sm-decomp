char D_L07_00203480[8] = {
#include "data_inc/D_L07_00203480.inc"
};

u32 D_L07_0021B93C[1] = {0}; /* D_L07_0021B93C */

/* Joint update supplies this preset to the first emission call. */
JointParticlePreset dreamtime_joint_effect_a[1] = {
#include "data_inc/D_L07_0021B940.inc"
};

/* Resolved handle paired with the first joint effect. */
s32 dreamtime_joint_handle_a[1] = {
#include "data_inc/D_L07_0021B980.inc"
};

u32 D_L07_0021B984[1] = {0}; /* D_L07_0021B984 */

/* Joint update supplies this preset to the second emission call. */
JointParticlePreset dreamtime_joint_effect_b[1] = {
#include "data_inc/D_L07_0021B988.inc"
};

/* Resolved handle paired with the second joint effect. */
s32 dreamtime_joint_handle_b[1] = {
#include "data_inc/D_L07_0021B9C8.inc"
};

/* Played at the source when the object breaks. */
DataAddress dreamtime_break_sound[1] = {0}; /* D_L07_0021B9CC */

/* Countdown update passes this resource to marker placement. */
DataAddress dreamtime_countdown_marker[1] = {0}; /* D_L07_0021B9D4 */

/* Class key selects the entry used by the breakable object. */
u32 dreamtime_breakable_kinds[10] = {
#include "data_inc/D_L07_0021B9E8.inc"
};

/* First pointer supplies the four playback parameters when available. */
AddressBlock8 dreamtime_frame_effect_node[1] = {
#include "data_inc/D_L07_0021BA24.inc"
};

/* Played on creation of a trail object. */
DataAddress dreamtime_trail_sound[1] = {0}; /* D_L07_0021BB90 */

/* Leading sound pointer used for nonzero trail kinds. */
u32 dreamtime_trail_variant_sound[2] = {
#include "data_inc/D_L07_0021BB94.inc"
};

/* Set when the linked record is marked during activation. */
u8 dreamtime_link_latch[1] = {0}; /* D_L07_0021BB9C */

/* Leading byte gates the linked record flag. */
LinkFlagStorage dreamtime_link_state_flag[1] = {
#include "data_inc/D_L07_0021BB9D.inc"
};

u32 D_L07_0021C2BC[1] = {0}; /* D_L07_0021C2BC */

/* Setup builds a rotation used to transform the linked position. */
u32 dreamtime_link_rotation[13] = {
#include "data_inc/D_L07_0021CFB0.inc"
};

/* Playback uses the resolved pointer at the start. */
AddressBlock8 dreamtime_tagged_spawn_sound[1] = {
#include "data_inc/D_L07_0021D064.inc"
};

/* Pending sound flag cleared after playback. */
u8 dreamtime_sound_pending[1] = {
#include "data_inc/D_L07_0021D0A8.inc"
};

u8 D_L07_0021D0A9[3] = {0}; /* D_L07_0021D0A9 */

/* Handle passed with endpoints and color to draw lines. */
s32 dreamtime_ride_line_handle[1] = {
#include "data_inc/D_L07_0021D0AC.inc"
};

/* Leading float advances the blend and changes sign. */
u32 camera_ride_blend_step[3] = {
#include "data_inc/D_L07_0021D0B0.inc"
};

u32 D_L07_0021D1E4[1] = {0}; /* D_L07_0021D1E4 */

u32 D_L07_002348E8[32] = {
#include "data_inc/D_L07_002348E8.inc"
};

/* Piece kinds and offsets used for the tall model. */
BreakPiece tall_breakable_pieces[4] = {
#include "data_inc/D_L07_00234AD0.inc"
};

/* Piece kinds and offsets used for the small model. */
BreakPiece small_breakable_pieces[4] = {
#include "data_inc/D_L07_00234B10.inc"
};

/* Launch ranges used when throwing pieces from a breakable object. */
DebrisLaunch dreamtime_break_launch[1] = {
#include "data_inc/D_L07_00234B78.inc"
};

/* The second duration of the cargo effect also controls the beam delay. */
PairedParticleSettings dreamtime_cargo_effect[1] = {
#include "data_inc/D_L07_00234BB0.inc"
};

char D_L07_00234C10[120] = {
#include "data_inc/D_L07_00234C10.inc"
};

u16 D_L07_00234E2E[1] = {0}; /* D_L07_00234E2E */

/* First motion preset passed to the tumbling piece update. */
PiecePhysics dreamtime_piece_physics_a[1] = {
#include "data_inc/D_L07_00234E30.inc"
};

/* Alternate motion preset passed to the tumbling piece update. */
PiecePhysics dreamtime_piece_physics_b[1] = {
#include "data_inc/D_L07_00234E48.inc"
};

/* Launch ranges used after aiming along a direction. */
DebrisLaunch dreamtime_direction_launch[1] = {
#include "data_inc/D_L07_00234E60.inc"
};

/* Leading launch ranges used after aiming at a target. */
LaunchBlock dreamtime_target_launch[1] = {
#include "data_inc/D_L07_00234E78.inc"
};

/* Trail creation uses these settings between aim and tail. */
u32 dreamtime_trail_preset[38] = {
#include "data_inc/D_L07_00234F80.inc"
};

u32 D_L07_002357F8[2] = {0}; /* D_L07_002357F8 */

/* Jump table of a switch in update. */
u32 switch_update_electro_soldier02[14] = {
#include "data_inc/D_L07_00235800.inc"
};

u32 D_L07_00235838[2] = {0}; /* D_L07_00235838 */

char D_L07_00235A48[128] = {
#include "data_inc/D_L07_00235A48.inc"
};

u8 D_L07_00236AB9[127] = {
#include "data_inc/D_L07_00236AB9.inc"
};

u8 D_L07_00238DED[3] = {0}; /* D_L07_00238DED */

/* Initial position copied to the linked body on first update. */
PositionBlock dreamtime_linked_body_start[1] = {
#include "data_inc/D_L07_00238DF0.inc"
};

u8 D_L07_00238F37[121] = {
#include "data_inc/D_L07_00238F37.inc"
};

/* Initial line that starts both follow up timers. */
char dreamtime_gadget_help[23] = {
#include "data_inc/D_L07_00239428.inc"
};

u8 D_L07_0023943F[1] = {0}; /* D_L07_0023943F */

/* Spoken line requested after the leave timer expires. */
char dreamtime_leave_help[19] = {
#include "data_inc/D_L07_00239440.inc"
};

u8 D_L07_00239453[5] = {0}; /* D_L07_00239453 */

/* Follow up requested by timeout or the second object state. */
char dreamtime_second_help[22] = {
#include "data_inc/D_L07_00239458.inc"
};

u16 D_L07_0023946E[1] = {0}; /* D_L07_0023946E */

/* Spoken line gated by the third and fourth object states. */
char dreamtime_third_help[21] = {
#include "data_inc/D_L07_00239470.inc"
};

u8 D_L07_00239485[3] = {0}; /* D_L07_00239485 */

/* Timed help line tied to the end volume. */
char dreamtime_end_help[18] = {
#include "data_inc/D_L07_00239488.inc"
};

u16 D_L07_0023949A[3] = {0}; /* D_L07_0023949A */

u16 D_L07_0023955A[63] = {
#include "data_inc/D_L07_0023955A.inc"
};

char D_L07_00239650[120] = {
#include "data_inc/D_L07_00239650.inc"
};

/* Vector copied to the first output. */
Vec3 dreamtime_vector_pair_a_first[1] = {
#include "data_inc/D_L07_00239750.inc"
};

u32 D_L07_0023975C[1] = {0}; /* D_L07_0023975C */

/* Vector copied to the second output. */
Vec3 dreamtime_vector_pair_a_second[1] = {
#include "data_inc/D_L07_00239760.inc"
};

u32 D_L07_0023976C[1] = {0}; /* D_L07_0023976C */

/* Each component scales the corresponding output. */
f32 dreamtime_horizontal_offset_scale[2] = {
#include "data_inc/D_L07_002399E0.inc"
};

/* Object kinds used to create pieces after a hit. */
s32 dreamtime_hit_piece_kinds[3] = {
#include "data_inc/D_L07_002399E8.inc"
};

u32 D_L07_002399F4[1] = {0}; /* D_L07_002399F4 */

/* Stored on pieces spawned by a hit. */
u32 dreamtime_hit_piece_motion[6] = {
#include "data_inc/D_L07_002399F8.inc"
};

/* Leading launch ranges used for pieces spawned by a hit. */
LaunchBlock dreamtime_hit_piece_launch[1] = {
#include "data_inc/D_L07_00239A10.inc"
};

/* Vector copied to the first output. */
Vec3 dreamtime_vector_pair_b_first[1] = {
#include "data_inc/D_L07_00239B50.inc"
};

u32 D_L07_00239B5C[1] = {0}; /* D_L07_00239B5C */

/* Vector copied to the second output. */
Vec3 dreamtime_vector_pair_b_second[1] = {
#include "data_inc/D_L07_00239B60.inc"
};

u32 D_L07_00239B6C[1] = {0}; /* D_L07_00239B6C */

/* Ride update offsets the position along the local axes. */
VectorSlot camera_ride_local_offset[1] = {0}; /* D_L07_00239E68 */

/* Ride update supplies these settings with the spring and direction. */
u32 camera_ride_spring_settings[4] = {
#include "data_inc/D_L07_00239E78.inc"
};

/* Jump table of a switch in UpdateShockSoldier. */
u32 switch_update_shock_soldier[19] = {
#include "data_inc/D_L07_0023D460.inc"
};

u32 D_L07_0023D4AC[1] = {0}; /* D_L07_0023D4AC */

/* Jump table of a switch in SetGroupEnemyState. */
u32 switch_set_group_enemy_state_3[12] = {
#include "data_inc/D_L07_0023D4B0.inc"
};

/* Movement settings also used for turning. */
PathMotion shock_soldier_turn_path[1] = {
#include "data_inc/D_L07_0023D608.inc"
};

/* Turning settings for facing the path points. */
f32 shock_soldier_point_turn[4] = {
#include "data_inc/D_L07_0023D638.inc"
};

/* Turning uses the start and damage code indexes the second half by level. */
DamageSpeedTables dreamtime_damage_speeds[1] = {
#include "data_inc/D_L07_0023D648.inc"
};

char D_L07_0023D6D8[128] = {
#include "data_inc/D_L07_0023D6D8.inc"
};

char D_PAL_L07_00204A00[8] = {
#include "data_inc/D_PAL_L07_00204A00.inc"
};
