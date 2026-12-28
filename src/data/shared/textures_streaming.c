/* Remaining bytes in the current texture transfer. */
u32 texture_stream_bytes_left[1] = {0}; /* D_L01_00207074 */

/* Destination address advanced after copying each chunk. */
u32 texture_stream_destination[1] = {0}; /* D_L01_00207078 */

/* Source offset advanced after each texture chunk. */
s32 texture_stream_offset[1] = {0}; /* D_L01_0020707C */

/* Index of the active texture request or a negative idle value. */
s32 texture_stream_slot[1] = {
#include "data_inc/D_L01_00207084.inc"
};
