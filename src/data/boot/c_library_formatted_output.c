/* Points to the current C library state including the error stream. */
u32 _impure_ptr[1] = {
#include "data_inc/D_01EFE72C.inc"
};

/* Number of bytes waiting for formatted output. */
s32 vfprintf_buffer_used[1] = {0}; /* D_01EFEAC0 */

/* Address of the next byte written by formatted output. */
u32 vfprintf_buffer_cursor[1] = {
#include "data_inc/D_01EFEAC4.inc"
};

/* Number of bytes waiting for integer formatted output. */
s32 vfiprintf_buffer_used[1] = {0}; /* D_01EFEAC8 */

/* Address of the next byte written by integer formatted output. */
u32 vfiprintf_buffer_cursor[1] = {
#include "data_inc/D_01EFEACC.inc"
};

/* Byte limit for decoding a multibyte format character. */
s32 __mb_cur_max[1] = {
#include "data_inc/D_01EFEF28.inc"
};
