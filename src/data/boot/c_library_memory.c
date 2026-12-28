/* Thread identifier compared on recursive allocator lock entry. */
s32 malloc_lock_owner[1] = {
#include "data_inc/D_01EFEA90.inc"
};

/* Nested allocator locks held by the owning thread. */
s32 malloc_lock_depth[1] = {0}; /* D_01EFEA94 */

/* Allocator bin links used when allocating and freeing chunks. */
u32 __malloc_av_[258] = {
#include "data_inc/D_01EFEAD0.inc"
};

/* Extra space requested when growing or trimming the heap. */
u32 __malloc_top_pad[2] = {0}; /* D_01EFEEE0 */

/* First break address recorded by the allocator. */
u32 __malloc_sbrk_base[1] = {
#include "data_inc/D_01EFEEE8.inc"
};

/* Peak amount of memory obtained by extending the break. */
u32 __malloc_max_sbrked_mem[2] = {0}; /* D_01EFEEF0 */

/* Peak total memory recorded on heap growth. */
u32 __malloc_max_total_mem[2] = {0}; /* D_01EFEEF8 */

/* Allocator statistics with the arena size in the first word. */
AllocatorInfo __malloc_current_mallinfo[1] = {0}; /* D_01EFEF00 */

/* Semaphore held by the outermost allocator lock. */
s32 __sce_sema_id[1] = {0}; /* D_01EFF018 */
