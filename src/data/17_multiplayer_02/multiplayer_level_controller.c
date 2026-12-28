/* Start of the vehicle range scanned for available mounts. */
MpObjectRef mp_beacon_vehicles[1] = {0}; /* D_L17_001B11FC */

/* Exclusive end of the vehicle marker scan. */
MpObjectRef mp_beacon_vehicles_end[1] = {0}; /* D_L17_001B1200 */

/* Start of the base range counted by team. */
MpObjectRef mp_beacon_bases[1] = {0}; /* D_L17_001B1204 */

/* Exclusive end of the base range. */
MpObjectRef mp_beacon_bases_end[1] = {0}; /* D_L17_001B1208 */

/* Start of the seeker range scanned by the controller. */
MpObjectRef mp_beacon_seekers[1] = {0}; /* D_L17_001B120C */

/* Exclusive end of the seeker range. */
MpObjectRef mp_beacon_seekers_end[1] = {0}; /* D_L17_001B1210 */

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

/* Shown after the controller delay when the hint is inactive. */
char mp_retrieve_beacon_hint[21] = {
#include "data_inc/D_L17_001C73C0.inc"
};

/* Announced when the opposing base count reaches a new low. */
char mp_beacon_red_lead_message[14] = {
#include "data_inc/D_L17_001C73E8.inc"
};
