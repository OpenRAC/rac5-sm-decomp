/* Clock hour decoded at activation. */
s32 teleporter_start_hour[1] = {0}; /* D_L01_00208E50 */

/* Clock minute decoded at activation. */
s32 teleporter_start_minute[1] = {0}; /* D_L01_00208E54 */

/* Clock seconds converted to floating point at activation. */
f32 teleporter_start_seconds[1] = {0}; /* D_L01_00208E58 */

/* Frame saved at activation to measure elapsed time. */
u32 teleporter_start_frame[] = {
#include "data_inc/D_L01_00208E5C.inc"
};

/* Destination records searched by the actor key. */
u32 teleporter_destinations[] = {
#include "data_inc/D_L01_00228098.inc"
};
