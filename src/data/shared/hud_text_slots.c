/* Remaining display time for each overlay slot */
s32 overlay_slot_timer[2] = {0}; /* D_L01_001FC668 */

/* Chooses which input actions the slot accepts */
u32 overlay_input_state[2] = {
#include "data_inc/D_L01_001FC670.inc"
};

/* Delay copied into the slot when initialized */
s32 overlay_initial_delay[2] = {0}; /* D_L01_001FC678 */

/* Countdown before slot input is accepted */
s32 overlay_input_delay[2] = {0}; /* D_L01_001FC680 */

/* Set on first use of a text slot */
s32 overlay_slot_initialized[2] = {0}; /* D_L01_001FC688 */

/* Result code returned for each overlay slot */
s32 overlay_input_result[2] = {0}; /* D_L01_001FC698 */
