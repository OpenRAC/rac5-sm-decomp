/* Cache lookup and file close compare the file identifier for each page slot. */
u32 rad_cache_files[16] = {
#include "data_inc/D_01EFC170.inc"
};

/* New cache entries receive this increasing sequence number. */
u32 rad_cache_sequence[1] = {0}; /* D_01EFC1B0 */

/* Counts nested completion calls for reads satisfied from the cache. */
s32 rad_cached_read_callback_depth[1] = {0}; /* D_01EFC1C8 */
