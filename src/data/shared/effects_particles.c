/* Cached group used to request smoke particles. */
s32 particle_smoke_group[1] = {
#include "data_inc/D_L01_001F607C.inc"
};

/* Cached group used to request cloud particles. */
s32 particle_cloud_group[1] = {
#include "data_inc/D_L01_001F6080.inc"
};

/* Cached group used to request dust particles. */
s32 particle_dust_group[1] = {
#include "data_inc/D_L01_001F6084.inc"
};

/* Cached group used to request glare particles. */
s32 particle_glare_group[5] = {
#include "data_inc/D_L01_001F6088.inc"
};

/* First particle group requested along each bone. */
s32 bone_trail_primary_group[1] = {
#include "data_inc/D_L01_001F609C.inc"
};

/* Second group supplies smaller particles turning the other way. */
s32 bone_trail_secondary_group[1] = {
#include "data_inc/D_L01_001F60A0.inc"
};

/* Optional spark requests use this group. */
s32 bone_trail_spark_group[3] = {
#include "data_inc/D_L01_001F60A8.inc"
};

/* Line particle emission tests whether the update flag is clear */
u8 particle_update_flag[1] = {0}; /* D_L01_001F6464 */

/* Particle pair creation uses the first word for the second particle. */
s32 D_L01_00207890[] = {
#include "data_inc/D_L01_00207890.inc"
};

/* Particle code reads a stream pointer. */
u32 D_L01_002079BC[1] = {0}; /* D_L01_002079BC */

/* Cone spark emission converts the leading float to a key. */
u32 D_L01_0020877C[] = {
#include "data_inc/D_L01_0020877C.inc"
};

/* Particle setup stores this address in the first descriptor. */
u32 D_L01_00208970[4] = {
#include "data_inc/D_L01_00208970.inc"
};

/* Particle setup stores this address in the second descriptor. */
u32 D_L01_00208980[20] = {
#include "data_inc/D_L01_00208980.inc"
};

/* Source pointer stored in the second particle descriptor. */
char D_L01_002089D0[5] = {
#include "data_inc/D_L01_002089D0.inc"
};

/* First object visited during burner emission. */
u32 burner_objects_begin[1] = {0}; /* D_L01_00208E1C */

/* Exclusive end of the burner object range. */
u32 burner_objects_end[3] = {
#include "data_inc/D_L01_00208E20.inc"
};

/* Positional sound played at the object during particle emission. */
u32 object_particle_sound[1] = {0}; /* D_L01_00208FC4 */

/* Particle setup passes this buffer with a packed texture. */
ParticleFadeSettings object_particle_fade[1] = {
#include "data_inc/D_L01_00208FC8.inc"
};

/* Pool handle created during particle setup. */
u32 D_L01_00209114[1] = {
#include "data_inc/D_L01_00209114.inc"
};

/* Cached particle group for the mark effect. */
u32 D_L01_00209640[1] = {
#include "data_inc/D_L01_00209640.inc"
};

/* The surface particle builder reads an axis vector at the start. */
u32 D_L01_00215B68[396] = {
#include "data_inc/D_L01_00215B68.inc"
};

/* Camera reset and graphics setup use the leading identity matrix. */
u32 shared_identity_matrix[] = {
#include "data_inc/D_L01_00217DC0.inc"
};

/* Used to clear vectors and reset camera state. */
Vec4 shared_zero_vector[1] = {0}; /* D_L01_00217E78 */

/* Used as the up axis for camera and object orientation. */
Vec4 shared_world_up[1] = {
#include "data_inc/D_L01_00217E88.inc"
};

/* First parameter pointer used by the health pickup pulse. */
u32 health_pickup_first_burst[10] = {
#include "data_inc/D_L01_00225398.inc"
};

/* Second parameter pointer used by the health pickup pulse. */
u32 health_pickup_second_burst[38] = {
#include "data_inc/D_L01_002253C0.inc"
};

/* Local offsets scaled to position the burner flames. */
u32 burner_flame_offsets[46] = {
#include "data_inc/D_L01_00227C78.inc"
};

/* Distances along the surface normal for burn marks. */
u32 burn_mark_normal_offsets[] = {
#include "data_inc/D_L01_0022AE00.inc"
};

/* Burst effect plays the sound referenced at the start. */
u32 torso_burst_sound[] = {
#include "data_inc/D_L06_001F7E40.inc"
};

/* Bone index and local endpoints used to emit particles. */
ParticleBoneLine multiplayer_particle_lines[54] = {
#include "data_inc/D_L16_001A3B90.inc"
};

/* Mode passed to the first particle spawn. */
s32 mp_first_particle_mode[1] = {
#include "data_inc/D_L16_001BDAB4.inc"
};

/* Beam colours and widths share each preset with muzzle flash and impact settings. */
u32 mp_beam_presets[174] = {
#include "data_inc/D_L16_001D1480.inc"
};

/* Effect records selected by mode and object configuration. */
MatchBreakEffect mp_break_effects[2] = {
#include "data_inc/D_L16_001D6478.inc"
};

/* Point settings selected using the same index as the break effect. */
u32 D_L16_001D64C8[] = {
#include "data_inc/D_L16_001D64C8.inc"
};

/* Enables color changes over the trail lifetime. */
u8 race_trail_color_enabled[1] = {
#include "data_inc/D_L22_0016700C.inc"
};

/* Moves the leading point toward its target when set. */
u8 race_trail_steering_enabled[1] = {
#include "data_inc/D_L22_0016700D.inc"
};

/* First byte enables pulling the remaining trail points. */
u8 race_trail_pull_enabled[2] = {
#include "data_inc/D_L22_0016700E.inc"
};
