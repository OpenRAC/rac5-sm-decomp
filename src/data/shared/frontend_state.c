/* Callback tested before invoking the confirmation action. */
u32 menu_confirm_condition[1] = {0}; /* D_L01_00200CCC */

/* Callback executed when the condition succeeds. */
u32 menu_confirm_action[3] = {
#include "data_inc/D_L01_00200CD0.inc"
};
