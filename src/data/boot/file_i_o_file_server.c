/* Selects the uncached file service reply buffer. */
s32 fs_reply_buffer_index[1] = {0}; /* D_01EFEFD8 */

/* Selects the buffer index supplied by the file service reply. */
s32 fs_use_packet_buffer[1] = {0}; /* D_01EFEFE0 */

/* Protects file slot allocation and lookup. */
s32 fs_slot_sema[1] = {
#include "data_inc/D_01EFEFE8.inc"
};
