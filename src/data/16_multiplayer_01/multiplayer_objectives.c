/* Released and cleared during objective advancement. */
MatchObjectRef mp_objective_object[1] = {0}; /* D_L16_001BDC1C */

/* Team compared against each player for objective messages. */
s32 mp_objective_team[1] = {
#include "data_inc/D_L16_001BDC20.inc"
};

/* Highest objective index reached so far. */
u32 mp_furthest_objective[1] = {
#include "data_inc/D_L16_001BDC24.inc"
};

/* The objective step supplies the marker width. */
MatchMarkerSize mp_objective_marker_size[1] = {
#include "data_inc/D_L16_001BDC38.inc"
};

/* Shared announcement when the first team advances. */
char mp_first_team_objective_hint[14] = {
#include "data_inc/D_L16_001D4E20.inc"
};

/* Sent to players on the advancing team. */
char mp_objective_progress_hint[17] = {
#include "data_inc/D_L16_001D4E30.inc"
};
