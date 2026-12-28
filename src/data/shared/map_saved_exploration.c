/* Second saved argument restored by the map update */
s32 map_saved_second[1] = {
#include "data_inc/D_L01_001F7168.inc"
};

/* First saved argument restored by the map update */
s32 map_saved_first[1] = {
#include "data_inc/D_L01_001F716C.inc"
};

/* Selects the next step of the map pause sequence */
u32 map_pause_state[1] = {0}; /* D_L01_001F7170 */

/* Request byte consumed by the map pause sequence */
u8 map_pause_pending[1] = {0}; /* D_L01_001F7178 */

/* First word counts down during map pause */
s32 map_pause_countdown[] = {
#include "data_inc/D_L01_001F717C.inc"
};

/* Printed while loading the map with audio paused. */
char map_load_notice[68] = {
#include "data_inc/D_L01_00211198.inc"
};
