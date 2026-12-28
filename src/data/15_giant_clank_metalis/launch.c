/* Passed with the trail emission vectors. */
u32 giant_clank_speed_trail_preset[24] = {
#include "data_inc/D_L15_0015BA30.inc"
};

/* Particle index and parameters at the start of the burst style table. */
GunBurstStart giant_clank_burst_styles[1] = {
#include "data_inc/D_L15_0015BA90.inc"
};

/* Secondary preset used by sampled particles. */
u32 giant_clank_sampled_preset[6] = {
#include "data_inc/D_L15_0015BE88.inc"
};

/* Trail setup reads the texture index and patches the following word. */
FlyerTrailStyle giant_clank_bomber_trail_first[1] = {
#include "data_inc/D_L15_0015BEA0.inc"
};

/* Trail setup reads the texture index and patches the following word. */
FlyerTrailStyle giant_clank_bomber_trail_second[1] = {
#include "data_inc/D_L15_0015C040.inc"
};

/* Trail setup reads the texture index and patches the following word. */
FlyerTrailStyle giant_clank_bomber_trail_third[1] = {
#include "data_inc/D_L15_0015C1E0.inc"
};

/* Trail setup reads the texture index and patches the following word. */
FlyerTrailStyle giant_clank_ship_trail_first[1] = {
#include "data_inc/D_L15_0015C3A0.inc"
};

/* Trail setup reads the texture index and patches the following word. */
FlyerTrailStyle giant_clank_ship_trail_second[1] = {
#include "data_inc/D_L15_0015C540.inc"
};

/* Width settings and point data used by the flyer trail. */
FlyerTrailStyle giant_clank_flyer_trail[1] = {
#include "data_inc/D_L15_0015C808.inc"
};

GiantLaserLayer giant_clank_laser_layers[2] = {
#include "data_inc/D_L15_0015C9A8.inc"
};

GiantLaserSettings giant_clank_laser_settings[1] = {
#include "data_inc/D_L15_0015C9E8.inc"
};

u32 D_L15_0015CA10[64] = {
#include "data_inc/D_L15_0015CA10.inc"
};

/* Secondary preset used by target facing particles. */
u32 giant_clank_facing_preset[6] = {
#include "data_inc/D_L15_0015CB10.inc"
};

/* Width settings and points used for turret trails. */
GiantTrailStyle giant_clank_turret_trail[1] = {
#include "data_inc/D_L15_0015CB28.inc"
};

/* Shot setup initializes subobjects in the first group. */
u32 giant_clank_first_shot_group[88] = {
#include "data_inc/D_L15_0015CCD0.inc"
};

/* Shot setup initializes subobjects in the second group. */
u32 giant_clank_second_shot_group[88] = {
#include "data_inc/D_L15_0015CE30.inc"
};

/* Width and texture data used for the homing shot trail. */
GiantTrailStyle giant_clank_shot_trail[1] = {
#include "data_inc/D_L15_0015CF90.inc"
};

LaunchPresetInput giant_clank_launch_0_input[1] = {
#include "data_inc/D_L15_0015DE48.inc"
};

/* Address passed as the unused first argument to the first shot setup. */
DataAddress giant_clank_launch_0_input_ref[1] = {
#include "data_inc/D_L15_0015DE68.inc"
};

LaunchInputTail giant_clank_launch_0_input_tail[1] = {
#include "data_inc/D_L15_0015DE6C.inc"
};

LaunchPresetInput giant_clank_launch_5_input[1] = {
#include "data_inc/D_L15_0015DE78.inc"
};

/* Address passed as the unused first argument to the second shot setup. */
DataAddress giant_clank_launch_5_input_ref[1] = {
#include "data_inc/D_L15_0015DE98.inc"
};

LaunchInputTail giant_clank_launch_5_input_tail[1] = {
#include "data_inc/D_L15_0015DE9C.inc"
};

LaunchPresetInput giant_clank_launch_1_input[1] = {
#include "data_inc/D_L15_0015DEA8.inc"
};

/* Address passed as the unused first argument to turret setup. */
DataAddress giant_clank_launch_1_input_ref[1] = {
#include "data_inc/D_L15_0015DEC8.inc"
};

LaunchInputTail giant_clank_launch_1_input_tail[1] = {
#include "data_inc/D_L15_0015DECC.inc"
};

LaunchPresetInput giant_clank_launch_2_input[1] = {
#include "data_inc/D_L15_0015DED8.inc"
};

/* Address passed as the unused first argument to ship setup. */
DataAddress giant_clank_launch_2_input_ref[1] = {
#include "data_inc/D_L15_0015DEF8.inc"
};

LaunchInputTail giant_clank_launch_2_input_tail[1] = {
#include "data_inc/D_L15_0015DEFC.inc"
};

LaunchPresetInput giant_clank_launch_3_input[1] = {
#include "data_inc/D_L15_0015DF08.inc"
};

/* Address passed as the unused first argument to bomber setup. */
DataAddress giant_clank_launch_3_input_ref[1] = {
#include "data_inc/D_L15_0015DF28.inc"
};

LaunchInputTail giant_clank_launch_3_input_tail[1] = {
#include "data_inc/D_L15_0015DF2C.inc"
};

LaunchPresetInput giant_clank_launch_4_input[1] = {
#include "data_inc/D_L15_0015DF38.inc"
};

/* Address passed as the unused first argument to flyer setup. */
DataAddress giant_clank_launch_4_input_ref[1] = {
#include "data_inc/D_L15_0015DF58.inc"
};

LaunchInputTailExtended giant_clank_launch_4_input_tail[1] = {
#include "data_inc/D_L15_0015DF5C.inc"
};

/* First vector in the trail sum and difference. */
Vec3 giant_clank_trail_vector_a[1] = {
#include "data_inc/D_L15_0016F348.inc"
};

u32 D_L15_0016F354[1] = {0}; /* D_L15_0016F354 */

/* Second vector in the trail sum and difference. */
Vec3 giant_clank_trail_vector_b[1] = {
#include "data_inc/D_L15_0016F358.inc"
};

/* Jump table of a switch in FireGunByKind. */
u32 switch_fire_gun_by_kind[12] = {
#include "data_inc/D_L15_0016F7F0.inc"
};

/* Beam index selects a light. */
GunBeamStart giant_clank_beam_styles[1] = {
#include "data_inc/D_L15_0016F838.inc"
};

/* Beam setup records overlap the start of the burst index table. */
u32 giant_clank_beam_data[64] = {
#include "data_inc/D_L15_0016F840.inc"
};

s32 giant_clank_burst_indices_tail[10] = {
#include "data_inc/D_L15_0016F940.inc"
};

/* Maps gun kind to beam style. */
s32 giant_clank_beam_indices[12] = {
#include "data_inc/D_L15_0016F998.inc"
};

/* Local start positions for ship trails. */
Vec3 giant_clank_ship_trail_offsets[3] = {
#include "data_inc/D_L15_0016FC98.inc"
};

/* Model reference used by cannon ball initialization. */
u32 giant_clank_cannon_ball_model[12] = {
#include "data_inc/D_L15_0016FF20.inc"
};

/* Mode selected by the shot configuration. */
s32 giant_clank_shot_modes[2] = {0}; /* D_L15_0016FF58 */

/* Table assigned to shots spawned from requests. */
u32 giant_clank_shot_callbacks[10] = {
#include "data_inc/D_L15_0016FF60.inc"
};

/* Local positions for the turret trails. */
Vec3 giant_clank_turret_trail_offsets[2] = {
#include "data_inc/D_L15_001700C8.inc"
};

/* Lifetime speed cone and spin settings shared by the debris emitters. */
GiantDebrisSettings giant_clank_homing_shot_debris_settings[1] = {
#include "data_inc/D_L15_001702F0.inc"
};

/* Local position used to move the homing trail. */
VectorSlot giant_clank_homing_trail_offset[1] = {
#include "data_inc/D_L15_00170318.inc"
};

/* Initial state selected by beam particle configuration. */
s32 giant_clank_beam_states[2] = {
#include "data_inc/D_L15_00170330.inc"
};

DataAddress giant_clank_beam_callbacks[10] = {
#include "data_inc/D_L15_00170338.inc"
};

/* Allocation source name for aligned records. */
char giant_clank_laser_alloc_file[24] = {
#include "data_inc/D_L15_00170A68.inc"
};

/* Jump table of a switch in UpdateGiantClankLaser. */
u32 switch_update_giant_clank_laser[5] = {
#include "data_inc/D_L15_00170A80.inc"
};

/* Style assigned when emitting a beam with sound. */
u32 giant_clank_beam_style[10] = {
#include "data_inc/D_L15_00170B40.inc"
};

/* Passed to the sweep along the shot velocity. */
u32 giant_clank_shot_sweep[62] = {
#include "data_inc/D_L15_00170C28.inc"
};

/* The launch index selects a grid preset with dimensions and a random value. */
GiantLaunchPreset giant_clank_launch_presets[6] = {
#include "data_inc/D_L15_00170FE8.inc"
};

u32 giant_clank_launch_dimensions_0[2] = {
#include "data_inc/D_L15_00171390.inc"
};

u32 giant_clank_launch_dimensions_5[2] = {
#include "data_inc/D_L15_00171398.inc"
};

u32 giant_clank_launch_dimensions_1[2] = {
#include "data_inc/D_L15_001713A0.inc"
};

u32 giant_clank_launch_dimensions_2[2] = {
#include "data_inc/D_L15_001713A8.inc"
};

u32 giant_clank_launch_dimensions_3[2] = {
#include "data_inc/D_L15_001713B0.inc"
};

GiantLaunchDimensionBlock giant_clank_launch_dimensions_4[1] = {
#include "data_inc/D_L15_001713B8.inc"
};

/* Timed bone offsets selected as the interval crosses each event. */
GunEvent giant_clank_gun_events[2] = {
#include "data_inc/D_L15_00171B90.inc"
};

/* Bone identifier and placement for each mount. */
GunMount giant_clank_gun_mounts[2] = {
#include "data_inc/D_L15_00171BB8.inc"
};

/* Local offset passed for each member of the trail pair. */
Vec3 giant_clank_trail_pair_offsets[2] = {
#include "data_inc/D_L15_00171BE8.inc"
};

/* Gun setup supplies a spark and an embedded effect. The last word is unidentified. */
GiantGunSetup giant_clank_gun_setup[1] = {
#include "data_inc/D_L15_00171C00.inc"
};
