/* Leading pointer supplies the sound tracked by the trap. */
u32 flame_trap_sound[3] = {
#include "data_inc/D_L08_00252048.inc"
};

/* Pair passed with the trap matrix and contact normal. */
PlanePair flame_trap_plane_offset[1] = {
#include "data_inc/D_L08_00272230.inc"
};

/* Trap transforms each local point into world space. */
TrapPoints flame_trap_points[1] = {
#include "data_inc/D_L08_00272250.inc"
};
