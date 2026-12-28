/* Used to start a burst at each emitter center. */
u32 quodrona_burst_handle[4] = {
#include "data_inc/D_L10_002114E4.inc"
};

/* Transformed before and after moving the street light. */
LevelPoint street_light_local_point[1] = {
#include "data_inc/D_L10_0022C6D8.inc"
};

/* Burst parameters shared by the emitter centers. */
QuodronaBurst quodrona_burst_settings[1] = {
#include "data_inc/D_L10_0022C6F8.inc"
};

/* Rotates a copy of the emitter transform. */
u32 quodrona_burst_rotation[36] = {
#include "data_inc/D_L10_0022C718.inc"
};
