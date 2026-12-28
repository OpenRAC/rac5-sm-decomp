/* Each pair of exhaust outlets shares yaw and pitch. */
ExhaustAngles giant_clank_exhaust_angles[7] = {
#include "data_inc/D_L15_0015DFC0.inc"
};

/* Configuration assigned to the engine exhaust emitter. */
u32 giant_clank_exhaust_config[14] = {
#include "data_inc/D_L15_0015DFF8.inc"
};

/* Initial nozzle position for the exhaust update. */
LevelPoint giant_clank_exhaust_nozzle[1] = {
#include "data_inc/D_L15_00171B80.inc"
};
