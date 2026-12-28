/* Point index found in the downward direction. */
s32 shield_charger_down_point[1] = {0}; /* D_L01_00208C2C */

/* Point index found in the upward direction. */
s32 shield_charger_up_point[1] = {0}; /* D_L01_00208C30 */

/* Passed with the trail style at shield activation. */
s32 shield_charger_group_handle[1] = {0}; /* D_L01_00208C3C */

/* Charge update writes the start and end colors. */
ShieldTrailStyle shield_charger_trail[1] = {
#include "data_inc/D_L01_00208C40.inc"
};

/* Distance used for the contact test and the unobstructed endpoint. */
f32 shield_charger_ray_length[1] = {
#include "data_inc/D_L01_00208C64.inc"
};

/* Initial shield color and second interpolation endpoint. */
u32 shield_charger_initial_color[1] = {
#include "data_inc/D_L01_00208C68.inc"
};

/* First color in the charge interpolation. */
u32 shield_charger_base_color[1] = {
#include "data_inc/D_L01_00208C6C.inc"
};

/* Counts down before the movement test can trigger again. */
s32 shield_movement_countdown[1] = {0}; /* D_L01_00208C80 */

/* Help text shown on shield charger activation. */
char shield_charger_help[14] = {
#include "data_inc/D_L01_002269A0.inc"
};

/* Initial point copied during the charger update. */
ShieldChargerData shield_charger_point[1] = {
#include "data_inc/D_L01_002269B0.inc"
};

/* Charge by level used at activation and during damage. */
f32 shield_charger_charge[8] = {
#include "data_inc/D_L01_00226A48.inc"
};
