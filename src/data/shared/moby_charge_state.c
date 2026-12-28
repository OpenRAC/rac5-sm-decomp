/* Charge steering reads spring settings from the start. */
u32 group_charge_spring[6] = {
#include "data_inc/D_L08_00251E68.inc"
};

/* Charge state passes these settings to the movement helper. */
u32 group_charge_path[12] = {
#include "data_inc/D_L08_002716D8.inc"
};
