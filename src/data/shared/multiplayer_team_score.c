/* A nonzero target is checked against the team score. */
u32 mp_team_score_limit[1] = {0}; /* D_L16_001B836C */

/* Hint when the second team takes the lead. */
char mp_second_team_lead_hint[15] = {
#include "data_inc/D_L16_001CF938.inc"
};

/* Hint when the first team takes the lead. */
char mp_first_team_lead_hint[14] = {
#include "data_inc/D_L16_001CF948.inc"
};
