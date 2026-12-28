/* Shared opacity packed into status icon colours. */
s32 mp_status_icon_alpha[1] = {0}; /* D_L16_001B859C */

/* Panel entries grouped in rows of eight for the individual display. */
MatchPanelSlot mp_status_slots[40] = {
#include "data_inc/D_L16_001B85A0.inc"
};

/* Panel entries grouped in rows of eight for the team display. */
MatchPanelSlot mp_team_status_slots[40] = {
#include "data_inc/D_L16_001B8BE0.inc"
};

/* Counts down in the panel animation update. */
u32 mp_status_pulse_delay[1] = {0}; /* D_L16_001B9228 */

/* Number of individual entries drawn and animated for each layout. */
u32 mp_panel_counts[6] = {
#include "data_inc/D_L16_001CFF20.inc"
};

/* Number of team entries drawn and animated for each layout. */
u32 mp_team_panel_counts[6] = {
#include "data_inc/D_L16_001CFF38.inc"
};
