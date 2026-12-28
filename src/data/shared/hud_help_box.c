/* Display duration stored when a message is queued */
s32 help_slot_timer[2] = {0}; /* D_L01_001FC2D0 */

/* Uniform scale applied to the help box */
f32 help_slot_scale[2] = {
#include "data_inc/D_L01_001FC2E0.inc"
};

/* Active byte for each help message slot */
u8 help_slot_active[8] = {
#include "data_inc/D_L01_001FC2F8.inc"
};

/* Flag set on queue and consumed by the help update */
u8 help_slot_pending[8] = {0}; /* D_L01_001FC300 */
