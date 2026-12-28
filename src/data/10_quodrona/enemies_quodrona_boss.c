/* Row pointers indexed by pattern and then by step. */
DataAddress otto_pattern_rows[1] = {
#include "data_inc/D_L10_002117E0.inc"
};

/* Passed after setting the horizontal path goal. */
OttoSteering otto_goal_steering[1] = {
#include "data_inc/D_L10_0022DD50.inc"
};

/* Supplies turn tuning during attacks and movement. */
OttoSteering otto_turn_steering[1] = {
#include "data_inc/D_L10_0022DD80.inc"
};

/* Used after setting the alternate path goal. */
OttoSteering otto_alternate_steering[1] = {
#include "data_inc/D_L10_0022DDB0.inc"
};

/* Vertical offset added to the base height by index. */
Vec3 otto_position_offsets[2] = {
#include "data_inc/D_L10_0022DDE0.inc"
};

/* Transformed into the matrix position. */
Vec3 otto_local_offset[1] = {
#include "data_inc/D_L10_0022DE48.inc"
};
