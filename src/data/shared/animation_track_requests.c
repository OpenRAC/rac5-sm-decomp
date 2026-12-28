/* Track table for request mode zero. */
u32 track_table_mode_zero[8] = {
#include "data_inc/D_L01_0020F5E8.inc"
};

/* Track table for request mode one. */
u32 track_table_mode_one[8] = {
#include "data_inc/D_L01_0020F608.inc"
};

/* Starts with the track table shared by modes two and three. */
u32 D_L01_0020F628[40] = {
#include "data_inc/D_L01_0020F628.inc"
};
