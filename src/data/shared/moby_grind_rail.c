/* Table construction stores the number of rail records written. */
s32 grind_rail_count[1] = {0}; /* D_L01_001F482C */

/* Points to the output buffer for the rail records. */
GrindRailTableSlot grind_rail_table[1] = {0}; /* D_L01_001F4830 */

/* Allocation site for the grind rail table. */
char grind_rail_alloc_file[26] = {
#include "data_inc/D_L01_0020E858.inc"
};

/* Its components determine the reference length for rail setup. */
Vec3 grind_rail_reference_vector[1] = {
#include "data_inc/D_L01_0020E928.inc"
};
