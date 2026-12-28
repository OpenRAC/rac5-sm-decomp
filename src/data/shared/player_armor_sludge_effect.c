/* Second handle written during paired effect registration. */
s32 sludge_secondary_group[1] = {
#include "data_inc/D_L01_00209294.inc"
};

/* First handle also guards shared effect registration. */
s32 sludge_primary_group[1] = {
#include "data_inc/D_L01_00209298.inc"
};

/* First parameter block used for the flung armor effect. */
u32 sludge_armor_first_burst[10] = {
#include "data_inc/D_L01_0022AC50.inc"
};

/* Second parameter block used for the flung armor effect. */
u32 sludge_armor_second_burst[] = {
#include "data_inc/D_L01_0022AC78.inc"
};
