/* Handle returned when opening the archive for reading. */
s32 wad_file_handle[1] = {0}; /* D_L01_00206E7C */

/* First word tracks bytes left as archive chunks are read. */
u32 wad_bytes_remaining[3] = {
#include "data_inc/D_L01_00206E80.inc"
};

/* File mode passed with the archive path. */
char wad_open_mode[3] = {
#include "data_inc/D_L01_00217F48.inc"
};

/* Checked after reading the archive header. */
char wad_header_magic[5] = {
#include "data_inc/D_L01_00217F50.inc"
};

/* Allocation site for the aligned archive buffer. */
char wad_buffer_alloc_file[23] = {
#include "data_inc/D_L01_00217F58.inc"
};
