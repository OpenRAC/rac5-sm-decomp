/* Vehicle steering and animation selection share these settings. */
DriveSettings farmer_vehicle_drive[1] = {
#include "data_inc/D_L08_0026C6F8.inc"
};

/* Vehicle update reads an animation blend from this table. */
u32 farmer_vehicle_animations[36] = {
#include "data_inc/D_L08_0026C728.inc"
};
