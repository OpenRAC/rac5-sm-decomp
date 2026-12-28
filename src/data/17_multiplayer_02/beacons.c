/* Start of the vehicle range scanned for available mounts. */
DataAddress mp_beacon_vehicles[1] = {0}; /* D_L17_001B11FC */

/* Exclusive end of the vehicle marker scan. */
DataAddress mp_beacon_vehicles_end[1] = {0}; /* D_L17_001B1200 */

/* Start of the base range counted by team. */
DataAddress mp_beacon_bases[1] = {0}; /* D_L17_001B1204 */

/* Exclusive end of the base range. */
DataAddress mp_beacon_bases_end[1] = {0}; /* D_L17_001B1208 */

/* Start of the seeker range scanned by the controller. */
DataAddress mp_beacon_seekers[1] = {0}; /* D_L17_001B120C */

/* Exclusive end of the seeker range. */
DataAddress mp_beacon_seekers_end[1] = {0}; /* D_L17_001B1210 */

u32 D_L17_001B1214[1] = {0}; /* D_L17_001B1214 */

/* Width and height for markers at base positions. */
MpMarkerSize mp_beacon_base_marker_size[1] = {
#include "data_inc/D_L17_001B1218.inc"
};

/* Width and height for markers above available vehicles. */
MpMarkerSize mp_beacon_vehicle_marker_size[1] = {
#include "data_inc/D_L17_001B1220.inc"
};

/* Lowest team base count seen by the controller. */
u32 mp_beacon_min_base_count[1] = {
#include "data_inc/D_L17_001B1228.inc"
};

/* Team last announced when the minimum base count fell. */
s32 mp_beacon_announced_leader[1] = {
#include "data_inc/D_L17_001B122C.inc"
};

/* Compared with elapsed object time before the retrieval hint. */
f32 mp_beacon_hint_delay[1] = {
#include "data_inc/D_L17_001B1230.inc"
};

/* Played at the exploding building. */
DataAddress spawn_building_explosion_sound[1] = {0}; /* D_L17_001B1814 */

/* First byte prevents a second walk of the node chain. */
u8 spawn_building_nodes_ready[28] = {
#include "data_inc/D_L17_001B1818.inc"
};

/* Sent to the matching player when the field hint is enabled. */
char mp_place_on_forcefield_hint[25] = {
#include "data_inc/D_L17_001C6CD8.inc"
};

u8 D_L17_001C6CF1[7] = {0}; /* D_L17_001C6CF1 */

/* Pulls the angle toward its target and clamps the rate. */
MotionSpring beacon_angle_spring[1] = {
#include "data_inc/D_L17_001C6CF8.inc"
};

u32 D_L17_001C6D04[1] = {0}; /* D_L17_001C6D04 */

/* Local point transformed to place beacon sparks. */
PositionBlock beacon_spark_offset[1] = {
#include "data_inc/D_L17_001C6D08.inc"
};

/* Shown after the controller delay when the hint is inactive. */
char mp_retrieve_beacon_hint[21] = {
#include "data_inc/D_L17_001C73C0.inc"
};

u8 D_L17_001C73D5[3] = {0}; /* D_L17_001C73D5 */

u8 D_L17_001C73E7[1] = {0}; /* D_L17_001C73E7 */

/* Announced when the opposing base count reaches a new low. */
char mp_beacon_red_lead_message[14] = {
#include "data_inc/D_L17_001C73E8.inc"
};

u16 D_L17_001C73F6[1] = {0}; /* D_L17_001C73F6 */

/* Sent to both players for the blue building. */
char blue_forcefield_message[21] = {
#include "data_inc/D_L17_001C9608.inc"
};

u8 D_L17_001C961D[3] = {0}; /* D_L17_001C961D */

/* Sent to both players for the red building. */
char red_forcefield_message[20] = {
#include "data_inc/D_L17_001C9620.inc"
};

u32 D_L17_001C9634[1] = {0}; /* D_L17_001C9634 */

/* Announced when the blue building explodes. */
char blue_generator_message[20] = {
#include "data_inc/D_L17_001C9638.inc"
};

u32 D_L17_001C964C[1] = {0}; /* D_L17_001C964C */

/* Announced when the red building explodes. */
char red_generator_message[19] = {
#include "data_inc/D_L17_001C9650.inc"
};

u8 D_L17_001C9663[5] = {0}; /* D_L17_001C9663 */

/* Warns both players of low blue building health. */
char blue_generator_critical_message[19] = {
#include "data_inc/D_L17_001C9668.inc"
};

u8 D_L17_001C967B[5] = {0}; /* D_L17_001C967B */

/* Warns both players of low red building health. */
char red_generator_critical_message[18] = {
#include "data_inc/D_L17_001C9680.inc"
};

u16 D_L17_001C9692[3] = {0}; /* D_L17_001C9692 */

u8 D_L17_001C96CD[3] = {0}; /* D_L17_001C96CD */

/* Debris kinds emitted for the first building variant. */
u8 spawn_building_first_debris[8] = {
#include "data_inc/D_L17_001C96D0.inc"
};

/* Debris kinds emitted for the other building variant. */
u8 spawn_building_other_debris[136] = {
#include "data_inc/D_L17_001C96D8.inc"
};

/* Object creation identifiers indexed by debris kind. */
u32 spawn_debris_models[12] = {
#include "data_inc/D_L17_001C97E0.inc"
};

/* Fade gravity and bounce parameters indexed by debris kind. */
MpDebrisMotion spawn_debris_motion[12] = {
#include "data_inc/D_L17_001C9810.inc"
};

/* Local launch directions transformed by the source matrix. */
Vec3 spawn_debris_directions[12] = {
#include "data_inc/D_L17_001C9930.inc"
};

/* Rotation angles indexed by debris kind. */
f32 spawn_debris_angles[12] = {
#include "data_inc/D_L17_001C99C0.inc"
};

/* Ranges used to randomize launch speed and lifetime. */
MpDebrisSettings spawn_debris_settings[1] = {
#include "data_inc/D_L17_001C99F0.inc"
};
