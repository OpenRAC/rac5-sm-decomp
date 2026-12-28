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
MpSoundRef cannon_controller_voice[1] = {0}; /* D_L18_001BF10C */

/* Played when the siren countdown expires. */
MpSoundRef cannon_controller_siren[1] = {0}; /* D_L18_001BF110 */

/* Shown when the base or team test succeeds. */
char cannon_polarizer_hint[20] = {
#include "data_inc/D_L18_001D5C78.inc"
};

/* Shown when the player passes the base interaction test. */
char cannon_use_hint[17] = {
#include "data_inc/D_L18_001D5C90.inc"
};

/* Shown on entering the next player state. */
char cannon_destroy_hint[20] = {
#include "data_inc/D_L18_001D5CA8.inc"
};

/* Announced when the first base pulls ahead. */
char cannon_red_lead_message[14] = {
#include "data_inc/D_L18_001D5CC0.inc"
};

/* Shown after the initial controller delay. */
char cannon_capture_generators_hint[24] = {
#include "data_inc/D_L18_001D5CE0.inc"
};

/* Shown near a capture node. */
char cannon_crank_hint[22] = {
#include "data_inc/D_L18_001D5CF8.inc"
};

/* Shown when the player operates a turret. */
char cannon_cogs_hint[21] = {
#include "data_inc/D_L18_001D5D10.inc"
};

/* Announced once for the second base. */
char blue_cannon_warning[17] = {
#include "data_inc/D_L18_001D5D28.inc"
};

/* Announced once for the first base. */
char red_cannon_warning[16] = {
#include "data_inc/D_L18_001D5D40.inc"
};
