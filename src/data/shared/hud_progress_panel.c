/* Per player override for the weapon display state */
s32 weapon_display_mode[2] = {0}; /* D_L01_001FC7C0 */

/* Maximum amount shown in the first gauge */
f32 progress_panel_maximum[2] = {
#include "data_inc/D_L01_001FC7F8.inc"
};

/* Current amount rounded up for display */
f32 progress_panel_current[2] = {0}; /* D_L01_001FC800 */

/* Lower bound for the second gauge */
s32 progress_panel_lower[2] = {0}; /* D_L01_001FC808 */

/* Upper bound for the second gauge */
s32 progress_panel_upper[2] = {
#include "data_inc/D_L01_001FC810.inc"
};

/* Value measured between the gauge bounds */
s32 progress_panel_points[2] = {
#include "data_inc/D_L01_001FC818.inc"
};

/* Fill color for the second gauge */
u32 progress_panel_color[2] = {
#include "data_inc/D_L01_001FC820.inc"
};

/* Fade state for each progress panel */
HudFadeSlot progress_panel_slots[2] = {
#include "data_inc/D_L01_001FC928.inc"
};
