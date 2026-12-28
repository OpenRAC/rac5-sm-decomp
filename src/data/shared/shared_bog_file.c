/* Added to relative offsets when activating level objects. */
u32 level_asset_base[2] = {
#include "data_inc/D_L01_00206D94.inc"
};

/* Compared with the level geometry header. */
char bog_header_magic[5] = {
#include "data_inc/D_L01_002175F8.inc"
};

/* Allocation site for the level geometry record. */
char bog_level_alloc_file[23] = {
#include "data_inc/D_L01_00217600.inc"
};
