/* Blade update tests and clears the queued marker count. */
s32 energy_blade_queue_count[1] = {0}; /* D_L08_00250B00 */

/* Blade damage selected by difficulty slot. */
u32 energy_blade_damage[34] = {
#include "data_inc/D_L08_0026C140.inc"
};
