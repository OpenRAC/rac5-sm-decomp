u32 D_L16_001BDC14[2] = {
#include "data_inc/D_L16_001BDC14.inc"
};

/* Released and cleared during objective advancement. */
DataAddress mp_objective_object[1] = {0}; /* D_L16_001BDC1C */

/* Team compared against each player for objective messages. */
s32 mp_objective_team[1] = {
#include "data_inc/D_L16_001BDC20.inc"
};

/* Highest objective index reached so far. */
u32 mp_furthest_objective[1] = {
#include "data_inc/D_L16_001BDC24.inc"
};

/* Team used to identify the side behind in objectives. */
u32 mp_last_objective_team[1] = {
#include "data_inc/D_L16_001BDC28.inc"
};

u32 D_L16_001BDC2C[1] = {0}; /* D_L16_001BDC2C */

/* Prevents repeated hints for each player. */
u8 mp_objective_hint_sent[2] = {0}; /* D_L16_001BDC30 */

u16 D_L16_001BDC32[3] = {0}; /* D_L16_001BDC32 */

/* The objective step supplies the marker width. */
MpMarkerSize mp_objective_marker_size[1] = {
#include "data_inc/D_L16_001BDC38.inc"
};

/* First record visited in the power cell texture range. */
DataAddress mp_power_cell_begin[1] = {0}; /* D_L16_001BE004 */

/* End of the range computed from the texture block count. */
DataAddress mp_power_cell_end[1] = {0}; /* D_L16_001BE008 */

/* Sound resolved during power cell initialization. */
DataAddress mp_power_cell_state_sound[1] = {0}; /* D_L16_001BE010 */

/* Sound read when a player picks up a power cell. */
DataAddress mp_power_cell_pickup_sound[1] = {0}; /* D_L16_001BE014 */

/* The first word holds a sound used with its playback parameters. */
AddressBlock16 mp_power_cell_release_sound[1] = {
#include "data_inc/D_L16_001BE018.inc"
};

/* Beam settings passed between consecutive canister points. */
u32 mp_canister_beam_style[4] = {
#include "data_inc/D_L16_001BE028.inc"
};

/* The first word receives a handle resolved from a packed identifier. */
s32 mp_grid_particle_handle[14] = {
#include "data_inc/D_L16_001BE038.inc"
};

/* Added to the selected object position. */
Vec3 mp_grid_marker_offset[1] = {
#include "data_inc/D_L16_001BE070.inc"
};

/* Used for both dimensions of the selectable marker. */
f32 mp_grid_marker_size[1] = {
#include "data_inc/D_L16_001BE07C.inc"
};

/* First word supplies the packed marker identifier. */
u32 mp_grid_marker_id[5] = {
#include "data_inc/D_L16_001BE080.inc"
};

/* Multiplies the tile size when locating the view on the grid. */
f32 mp_water_grid_scale[1] = {
#include "data_inc/D_L16_001BE3B4.inc"
};

u8 D_L16_001D2043[5] = {0}; /* D_L16_001D2043 */

/* Passed to both attached object checks. */
f32 mp_attachment_steering[3] = {
#include "data_inc/D_L16_001D2048.inc"
};

/* Shared path parameters used to check progress toward a target. */
f32 mp_attachment_heading_settings[9] = {
#include "data_inc/D_L16_001D2054.inc"
};

/* Four bytes copied into the attached object check. */
u8 mp_attachment_move_colour[4] = {
#include "data_inc/D_L16_001D20C8.inc"
};

u32 D_L16_001D20CC[1] = {0}; /* D_L16_001D20CC */

/* Path parameters passed with the crab movement goal. */
SpringBlock mp_attachment_heading_spring[1] = {
#include "data_inc/D_L16_001D20D0.inc"
};

/* Shown after the initial delay if the player has not seen it. */
char mp_opening_objective_hint[19] = {
#include "data_inc/D_L16_001D4DC8.inc"
};

u8 D_L16_001D4DDB[5] = {0}; /* D_L16_001D4DDB */

/* Shown above the player health threshold. */
char mp_objective_health_hint[21] = {
#include "data_inc/D_L16_001D4DE0.inc"
};

u8 D_L16_001D4DF5[3] = {0}; /* D_L16_001D4DF5 */

/* The controller marks this hint as shown for each player. */
char mp_objective_once_hint[21] = {
#include "data_inc/D_L16_001D4DF8.inc"
};

u8 D_L16_001D4E0D[3] = {0}; /* D_L16_001D4E0D */

u8 D_L16_001D4E1F[1] = {0}; /* D_L16_001D4E1F */

/* Shared announcement when the first team advances. */
char mp_first_team_objective_hint[14] = {
#include "data_inc/D_L16_001D4E20.inc"
};

u16 D_L16_001D4E2E[1] = {0}; /* D_L16_001D4E2E */

/* Sent to players on the advancing team. */
char mp_objective_progress_hint[17] = {
#include "data_inc/D_L16_001D4E30.inc"
};

/* Passed with the position when a cell is destroyed. */
MatchSpawnEffect mp_power_cell_cloud[1] = {
#include "data_inc/D_L16_001D66B8.inc"
};

/* Shown near a canister belonging to the player team. */
char mp_canister_proximity_hint[17] = {
#include "data_inc/D_L16_001D6850.inc"
};

u8 D_L16_001D6861[7] = {0}; /* D_L16_001D6861 */

/* Sent to members of the canister team. */
char mp_canister_team_hint[16] = {
#include "data_inc/D_L16_001D6868.inc"
};

u8 D_L16_001D68E7[1] = {0}; /* D_L16_001D68E7 */

/* Keys compared with the kind during canister activation. */
s32 mp_canister_kinds[3] = {
#include "data_inc/D_L16_001D68E8.inc"
};

u32 D_L16_001D68F4[1] = {0}; /* D_L16_001D68F4 */

/* Target cell counts indexed by canister type. */
u8 mp_canister_capacities[8] = {
#include "data_inc/D_L16_001D68F8.inc"
};

/* Passed with the point at the active canister slot. */
MatchParticleRange mp_canister_particles[1] = {
#include "data_inc/D_L16_001D6970.inc"
};

/* Local point transformed by the socket matrix. */
Vec3 mp_canister_socket_offset[1] = {
#include "data_inc/D_L16_001D69B0.inc"
};

u32 D_L16_001D69BC[1] = {0}; /* D_L16_001D69BC */

/* Four words copied to ordinary grid cells. */
s32 mp_grid_default_value[4] = {
#include "data_inc/D_L16_001D69C0.inc"
};

/* Four words copied to the first three cells of the first column. */
s32 mp_grid_column_value[4] = {
#include "data_inc/D_L16_001D69D0.inc"
};

u32 D_L16_001D6BC8[2] = {0}; /* D_L16_001D6BC8 */

/* Jump table of a switch in UpdatePowerCellSpawner. */
u32 switch_update_power_cell_spawner[5] = {
#include "data_inc/D_L16_001D6BD0.inc"
};

u32 D_L16_001D6BE4[3] = {0}; /* D_L16_001D6BE4 */

/* Jump table of a switch in SetPowerCellSpawnerState. */
u32 switch_set_power_cell_spawner_state[5] = {
#include "data_inc/D_L16_001D6BF0.inc"
};
