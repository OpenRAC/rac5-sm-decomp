/* Counts down before the exit fade starts. */
s32 level_exit_fade_delay[1] = {0}; /* D_L01_001EF42C */

/* First byte prevents repeating the level change. */
u8 level_exit_applied[] = {
#include "data_inc/D_L01_001EF430.inc"
};

/* Text keys selected without level remapping. */
s32 level_text_keys[12] = {
#include "data_inc/D_L01_00206F88.inc"
};

/* Text keys used with the alternate level mapping. */
s32 alternate_level_text_keys[] = {
#include "data_inc/D_L01_00206FB8.inc"
};
