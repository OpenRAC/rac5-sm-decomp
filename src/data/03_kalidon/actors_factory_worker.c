/* Sound checked before playback on the worker. */
u32 factory_worker_sound[1] = {0}; /* D_L03_0021FF34 */

/* Inclusive lower time bound by worker row. */
f32 factory_worker_time_start[4] = {
#include "data_inc/D_L03_0023A198.inc"
};

/* Inclusive upper time bound by worker row. */
f32 factory_worker_time_end[4] = {
#include "data_inc/D_L03_0023A1A8.inc"
};
