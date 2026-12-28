/* First of two sound pointers used by the riot car. */
u32 riot_car_sounds_start[1] = {0}; /* D_L07_0021D8A0 */

/* Spring for turning the car toward a direction. */
TurnSpring riot_car_turn_spring[1] = {
#include "data_inc/D_L07_0023C7F0.inc"
};

/* Horizontal spring for drift toward the point ahead. */
TurnSpring riot_car_drift_spring[1] = {
#include "data_inc/D_L07_0023C800.inc"
};

/* Spring that aligns the car with the leader. */
TurnSpring riot_car_leader_spring[1] = {
#include "data_inc/D_L07_0023C810.inc"
};

/* Shared settings for drifting effects moving downward. */
DriftSettings riot_car_drift_settings[1] = {
#include "data_inc/D_L07_0023C840.inc"
};

/* First starting point for a downward effect. */
AlignedPoint riot_car_drift_origin_a[1] = {
#include "data_inc/D_L07_0023C860.inc"
};

/* Second starting point for a downward effect. */
PositionBlock riot_car_drift_origin_b[1] = {
#include "data_inc/D_L07_0023C870.inc"
};
