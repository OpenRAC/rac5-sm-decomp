/* Multiplies the text length to determine display time. */
f32 subtitle_time_per_character[1] = {
#include "data_inc/D_L01_002067FC.inc"
};

/* Set when the current subtitle is returned in one piece. */
u8 subtitle_show_whole[1] = {0}; /* D_L01_00206800 */

/* Address of the last subtitle checked for splitting. */
u32 subtitle_last_record[1] = {0}; /* D_L01_00206804 */

/* Rotates through the temporary text buffers. */
s8 subtitle_buffer_index[1] = {0}; /* D_L01_00206808 */

/* Start of the last subtitle piece copied. */
u32 subtitle_piece_start[1] = {0}; /* D_L01_0020680C */

/* First word saves the end of the last subtitle piece. */
u32 subtitle_piece_end[] = {
#include "data_inc/D_L01_00206810.inc"
};
