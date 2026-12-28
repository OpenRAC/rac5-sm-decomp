/* The race update finishes the run and clears this request. */
s32 skyboard_finish_requested[1] = {0}; /* D_L01_001F48C8 */

/* The handler sets the leading byte. */
u8 D_L01_00201258[12] = {
#include "data_inc/D_L01_00201258.inc"
};

/* Jump table of a switch in SetupTrackRequest. */
u32 switch_setup_track_request[5] = {
#include "data_inc/D_L01_0020F5B0.inc"
};

/* Track table for request mode zero. */
u32 track_table_mode_zero[8] = {
#include "data_inc/D_L01_0020F5E8.inc"
};

/* Track table for request mode one. */
u32 track_table_mode_one[8] = {
#include "data_inc/D_L01_0020F608.inc"
};

/* Starts with the track table shared by modes two and three. */
u32 track_table_shared_modes[40] = {
#include "data_inc/D_L01_0020F628.inc"
};

/* Settings passed when starting the attached effect. */
u32 bury_blossom_bone_track_settings[] = {
#include "data_inc/D_L01_00225058.inc"
};

/* Jump table of a switch in UpdateAirRaceInvitation. */
u32 switch_update_air_race_invitation[5] = {
#include "data_inc/D_L03_00234F60.inc"
};

u32 D_L03_00234F74[1] = {0}; /* D_L03_00234F74 */

/* Arena code passes this string with a source line number. */
char air_race_skill_notification_key[21] = {
#include "data_inc/D_L03_00234F78.inc"
};

/* Track setup uses the segment count and texture scale. */
SurvivalBeamSettings survival_bot_track_setup[1] = {
#include "data_inc/D_L04_00222578.inc"
};

/* Teleport tracks share the segment count and texture scale. */
SurvivalBeamSettings survival_bot_teleport_track_setup[1] = {
#include "data_inc/D_L04_002225F8.inc"
};

/* Passed to the track setup after the animation identifiers. */
u32 flinger_vehicle_track_table[8] = {
#include "data_inc/D_L04_0023A258.inc"
};

/* Number of ring owners submitted this frame. */
u8 race_ring_queue_count[1] = {0}; /* D_L22_001660D8 */

/* First byte counts ring owners inside the view planes. */
u8 race_ring_visible_count[15] = {
#include "data_inc/D_L22_001660D9.inc"
};

/* First byte enables an additional update for active pickups. */
u8 boost_active_update_enabled[16] = {
#include "data_inc/D_L22_00166438.inc"
};

/* First byte stops the timer and state handlers when set. */
u8 race_vent_update_disabled[12] = {
#include "data_inc/D_L22_001664AC.inc"
};

/* Number of vents submitted for visibility testing. */
u8 race_vent_queue_count[1] = {0}; /* D_L22_001664B8 */

/* First byte counts vents whose bounds are in view. */
u8 race_vent_visible_count[] = {
#include "data_inc/D_L22_001664B9.inc"
};

/* Set on activation and used to find racers by index. */
DataAddress skyboard_race_controller[1] = {0}; /* D_L22_001668A4 */

/* Compared with the run counter before changing the state byte. */
f32 skyboard_run_threshold[1] = {
#include "data_inc/D_L22_001668A8.inc"
};

/* Enables race state handlers and tutorial updates. */
s32 skyboard_controller_enabled[1] = {
#include "data_inc/D_L22_001668AC.inc"
};

/* Selects a bit of the group mask when nonnegative. */
s32 skyboard_group_bit[1] = {
#include "data_inc/D_L22_001668B0.inc"
};

/* Prevents the lap counter from advancing at the trigger. */
u8 skyboard_lap_increment_disabled[1] = {0}; /* D_L22_001668B4 */

u8 D_L22_001668B5[3] = {0}; /* D_L22_001668B5 */

/* Saved on the first tap and checked against the double tap window. */
u32 skyboard_last_tap_frame[1] = {0}; /* D_L22_001668B8 */

/* First word advances after each double tap check. */
u32 skyboard_tap_frame[] = {
#include "data_inc/D_L22_001668C0.inc"
};

/* Jump table of a switch in SetSkyboardObjectState. */
u32 switch_set_skyboard_object_state[5] = {
#include "data_inc/D_L22_00178770.inc"
};

/* Attached to the drifting marker descriptor. */
u32 race_marker_drift_data[10] = {
#include "data_inc/D_L22_00178830.inc"
};

/* Texture scale for the first ring pass. */
TextureCoordinates race_ring_first_uv_scale[1] = {
#include "data_inc/D_L22_00178CE8.inc"
};

/* Texture scale for the second ring pass. */
RaceTexBlock race_ring_second_uv_scale[1] = {
#include "data_inc/D_L22_00178CF0.inc"
};

/* Texture offset for the first cone pass. */
TextureCoordinates boost_cone_first_uv_offset[1] = {
#include "data_inc/D_L22_00179068.inc"
};

/* Texture offset for the second cone pass. */
RaceTexBlock boost_cone_second_uv_offset[1] = {
#include "data_inc/D_L22_00179070.inc"
};

/* Shown on entry and repeated when the basic hint is pending. */
char airboard_basic_hint[18] = {
#include "data_inc/D_L22_0017B658.inc"
};

u16 D_L22_0017B66A[3] = {0}; /* D_L22_0017B66A */

/* Shown when the boost hint is pending. */
char airboard_boost_hint[18] = {
#include "data_inc/D_L22_0017B670.inc"
};

u16 D_L22_0017B682[3] = {0}; /* D_L22_0017B682 */

/* Shown when the pending count exceeds the display count. */
char airboard_collect_hint[20] = {
#include "data_inc/D_L22_0017B688.inc"
};
