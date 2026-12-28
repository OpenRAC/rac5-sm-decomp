/* Used for markers at capture nodes. */
MpMarkerSize cannon_node_marker_size[1] = {
#include "data_inc/D_L18_001BF0E8.inc"
};

/* Used for markers just below turret positions. */
MpMarkerSize cannon_turret_marker_size[1] = {
#include "data_inc/D_L18_001BF0F0.inc"
};

/* Used for the marker raised above the goal. */
MpMarkerSize cannon_goal_marker_size[1] = {
#include "data_inc/D_L18_001BF0F8.inc"
};

/* Used by the first marker at the flag position. */
MpMarkerSize cannon_flag_marker_size[1] = {
#include "data_inc/D_L18_001BF100.inc"
};

/* Tracks which base led at the last announcement. */
s32 cannon_announced_leader[1] = {
#include "data_inc/D_L18_001BF108.inc"
};

/* Started when the opening voice slot is empty. */
DataAddress cannon_controller_voice[1] = {0}; /* D_L18_001BF10C */

/* Played when the siren countdown expires. */
DataAddress cannon_controller_siren[1] = {0}; /* D_L18_001BF110 */

/* Cached owner used as the attachment manager. */
DataAddress cannon_attachment_manager[1] = {0}; /* D_L18_001BF23C */

/* Played as the attachment starts moving along its axis. */
DataAddress cannon_attachment_sound[1] = {0}; /* D_L18_001BF240 */

/* Checked before playing a different sound at the raised position. */
DataAddress cannon_release_sound_gate[1] = {0}; /* D_L18_001BF244 */

/* Played at a position adjusted by the vertical sound offset. */
DataAddress cannon_position_sound[1] = {0}; /* D_L18_001BF248 */

/* Played with the angular speed and stored in the slot. */
DataAddress cannon_rotation_sound[1] = {0}; /* D_L18_001BF24C */

/* Resolved during setup and used by the manned turret. */
DataAddress cannon_turret_sound[1] = {0}; /* D_L18_001BF250 */

/* Added to the vertical coordinate before positional playback. */
f32 cannon_sound_y_offset[1] = {
#include "data_inc/D_L18_001BF254.inc"
};

/* Copied to the first of two adjacent turret sound fields. */
f32 cannon_sound_first_setting[1] = {
#include "data_inc/D_L18_001BF258.inc"
};

/* Copied to the second turret sound field. */
MpTurretSoundValue cannon_sound_second_setting[1] = {
#include "data_inc/D_L18_001BF25C.inc"
};

/* Played with the firing object and sound parameters. */
DataAddress cannon_weapon_shot_sound[1] = {0}; /* D_L18_001BF264 */

/* Played during the cannon shot update. */
DataAddress mega_cannon_shot_sound[1] = {0}; /* D_L18_001BF274 */

/* The mega cannon passes consecutive settings to the beam builder. */
MpBeamConfig mega_cannon_beam_configs[3] = {
#include "data_inc/D_L18_001BF278.inc"
};

/* Fourth handle replaces the second for the shot variant. */
MpBeamHandles mega_cannon_beam_handles[1] = {
#include "data_inc/D_L18_001BF380.inc"
};

/* Right and forward offsets applied to the launch frame. */
MpBarrelShift cannon_launch_shift[1] = {
#include "data_inc/D_L18_001D4988.inc"
};

/* Returned as the carried object fall settings. */
MpFallBlock cannon_fall_settings[1] = {
#include "data_inc/D_L18_001D5B60.inc"
};

/* Shown when the base or team test succeeds. */
char cannon_polarizer_hint[20] = {
#include "data_inc/D_L18_001D5C78.inc"
};

u32 D_L18_001D5C8C[1] = {0}; /* D_L18_001D5C8C */

/* Shown when the player passes the base interaction test. */
char cannon_use_hint[17] = {
#include "data_inc/D_L18_001D5C90.inc"
};

u8 D_L18_001D5CA1[7] = {0}; /* D_L18_001D5CA1 */

/* Shown on entering the next player state. */
char cannon_destroy_hint[20] = {
#include "data_inc/D_L18_001D5CA8.inc"
};

u32 D_L18_001D5CBC[1] = {0}; /* D_L18_001D5CBC */

/* Announced when the first base pulls ahead. */
char cannon_red_lead_message[14] = {
#include "data_inc/D_L18_001D5CC0.inc"
};

u16 D_L18_001D5CCE[1] = {0}; /* D_L18_001D5CCE */

u8 D_L18_001D5CDF[1] = {0}; /* D_L18_001D5CDF */

/* Shown after the initial controller delay. */
char cannon_capture_generators_hint[24] = {
#include "data_inc/D_L18_001D5CE0.inc"
};

/* Shown near a capture node. */
char cannon_crank_hint[22] = {
#include "data_inc/D_L18_001D5CF8.inc"
};

u16 D_L18_001D5D0E[1] = {0}; /* D_L18_001D5D0E */

/* Shown when the player operates a turret. */
char cannon_cogs_hint[21] = {
#include "data_inc/D_L18_001D5D10.inc"
};

u8 D_L18_001D5D25[3] = {0}; /* D_L18_001D5D25 */

/* Announced once for the second base. */
char blue_cannon_warning[17] = {
#include "data_inc/D_L18_001D5D28.inc"
};

u8 D_L18_001D5D39[7] = {0}; /* D_L18_001D5D39 */

/* Announced once for the first base. */
char red_cannon_warning[16] = {
#include "data_inc/D_L18_001D5D40.inc"
};

/* Announced on critical damage to the red cannon. */
char red_cannon_critical_message[26] = {
#include "data_inc/D_L18_001D61F0.inc"
};

u16 D_L18_001D620A[3] = {0}; /* D_L18_001D620A */

/* Announced on critical damage to the blue cannon. */
char blue_cannon_critical_message[27] = {
#include "data_inc/D_L18_001D6210.inc"
};

/* Announced when the red cannon reaches full charge. */
char red_cannon_power_message[15] = {
#include "data_inc/D_L18_001D6250.inc"
};

u8 D_L18_001D625F[1] = {0}; /* D_L18_001D625F */

/* Announced when the blue cannon reaches full charge. */
char blue_cannon_power_message[16] = {
#include "data_inc/D_L18_001D6260.inc"
};

/* Initial center used when spawning pieces. */
VectorSlot cannon_piece_center[1] = {
#include "data_inc/D_L18_001D6270.inc"
};

u8 D_L18_001D62E1[7] = {0}; /* D_L18_001D62E1 */

/* Pointer table installed on the owner during attachment. */
DataAddress cannon_owner_table[6] = {
#include "data_inc/D_L18_001D62E8.inc"
};

/* Local endpoints indexed by attachment slot. */
MpTripleOffsets cannon_attachment_offsets[1] = {
#include "data_inc/D_L18_001D6300.inc"
};

/* Transformed to orient each attachment. */
Vec4 cannon_attachment_axes[3] = {
#include "data_inc/D_L18_001D6328.inc"
};

/* Supplies the horizontal reach while the height changes. */
VectorSlot cannon_attachment_reach[1] = {
#include "data_inc/D_L18_001D6358.inc"
};

/* Used with the contact matrix for the target. */
VectorSlot cannon_contact_reach[1] = {
#include "data_inc/D_L18_001D6368.inc"
};

/* Used with the slot axes for players and targets. */
VectorSlot cannon_slot_reach[1] = {
#include "data_inc/D_L18_001D6378.inc"
};

/* Transformed together with a copy of the forward axis. */
Vec4 cannon_transform_vector[1] = {
#include "data_inc/D_L18_001D6388.inc"
};

/* Controls turret tilt and tilt rate. */
MotionSpring cannon_tilt_spring[1] = {
#include "data_inc/D_L18_001D6398.inc"
};

u32 D_L18_001D63A4[1] = {0}; /* D_L18_001D63A4 */

/* Controls horizontal turret turning. */
MotionSpring cannon_turn_spring[1] = {
#include "data_inc/D_L18_001D63A8.inc"
};

u32 D_L18_001D63B4[1] = {0}; /* D_L18_001D63B4 */

/* Compared with the turret forward vector. */
VectorSlot cannon_first_turn_axis[1] = {
#include "data_inc/D_L18_001D63B8.inc"
};

/* Used in dot and signed turn tests. */
VectorSlot cannon_second_turn_axis[1] = {
#include "data_inc/D_L18_001D63C8.inc"
};

/* Ring coordinates indexed by piece kind. */
MpTripleOffsets cannon_piece_rings[1] = {
#include "data_inc/D_L18_001D63D8.inc"
};

/* Creation identifiers indexed by the layout kind. */
s32 cannon_piece_kinds[4] = {
#include "data_inc/D_L18_001D6400.inc"
};

/* Kinds and headings selected by user with a view bit to hide. */
MpPieceLayout cannon_piece_layouts[4] = {
#include "data_inc/D_L18_001D6410.inc"
};

/* Passed to the particle initializer for newly spawned pieces. */
MpDebrisLaunch cannon_piece_launch[1] = {
#include "data_inc/D_L18_001D6480.inc"
};

/* Motion parameters stored on each new piece. */
MpDebrisMotion cannon_piece_motion[1] = {
#include "data_inc/D_L18_001D6498.inc"
};

/* Crossed with the slot axis to rebuild the attachment frame. */
PositionBlock cannon_attachment_reference[1] = {
#include "data_inc/D_L18_001D64B0.inc"
};

/* Lower bound for mounted view pitch. */
f32 mounted_pitch_min[1] = {
#include "data_inc/D_L18_001D65B0.inc"
};

/* Upper bound for mounted view pitch. */
f32 mounted_pitch_max[1] = {
#include "data_inc/D_L18_001D65B4.inc"
};

/* Added to the stored view pitch. */
f32 mounted_pitch_offset[1] = {
#include "data_inc/D_L18_001D65B8.inc"
};

u32 D_L18_001D65BC[1] = {0}; /* D_L18_001D65BC */

/* Transformed into the firing position. */
Vec4 cannon_shot_origin[1] = {
#include "data_inc/D_L18_001D65E8.inc"
};

/* Adjusts gun direction using the stored spin. */
SpringBlock mega_cannon_aim_spring[1] = {
#include "data_inc/D_L18_001D65F8.inc"
};

/* Setup packs each record into a beam handle. */
MpBeamResources mega_cannon_beam_resources[1] = {
#include "data_inc/D_L18_001D66F8.inc"
};
