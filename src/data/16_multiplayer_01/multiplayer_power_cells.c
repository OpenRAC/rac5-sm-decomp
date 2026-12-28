/* Beam settings passed between consecutive canister points. */
u32 mp_canister_beam_style[4] = {
#include "data_inc/D_L16_001BE028.inc"
};

/* Shown near a canister belonging to the player team. */
char mp_canister_proximity_hint[17] = {
#include "data_inc/D_L16_001D6850.inc"
};

/* Sent to members of the canister team. */
char mp_canister_team_hint[16] = {
#include "data_inc/D_L16_001D6868.inc"
};

/* Shown when the canister reaches capacity. */
char mp_generator_powered_hint[23] = {
#include "data_inc/D_L16_001D6878.inc"
};

/* Target cell counts indexed by canister type. */
u8 mp_canister_capacities[8] = {
#include "data_inc/D_L16_001D68F8.inc"
};

/* Offsets in rows of three vectors indexed by canister and cell count. */
MatchCellOffsets mp_cell_offsets[1] = {0}; /* D_L16_001D6900 */

/* Passed with the point at the active canister slot. */
u32 D_L16_001D6970[16] = {
#include "data_inc/D_L16_001D6970.inc"
};
