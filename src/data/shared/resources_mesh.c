/* Bounds the search through surface entries. */
u32 surface_table_count[1] = {0}; /* D_L01_00206DA0 */

/* Allocation site for mesh records. */
char mesh_record_alloc_file[31] = {
#include "data_inc/D_L01_00217698.inc"
};

/* Checked before accepting the mesh version. */
char mesh_record_magic[5] = {
#include "data_inc/D_L01_002176B8.inc"
};
