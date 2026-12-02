/* USA boot at 0x01ECD0A0. Isolated prodg2953/ps2eeas link emitted 592 bytes for a 612-byte
 * retail body. 101 word positions differ, starting at +0x8.
 * Recover the original lifetime of the first break value and sentinel, then compare the
 * quad-save register assignment and page-adjustment path.
 */

/* Reconstructed USA boot arena extension at 0x01ECD0A0. */
struct _reent;

typedef struct Chunk Chunk;
struct Chunk {
    unsigned int previous_size;
    unsigned int size;
    Chunk *forward;
    Chunk *backward;
};

struct mallinfo {
    int arena, ordblks, smblks, hblks, hblkhd, usmblks, fsmblks, uordblks, fordblks, keepcost;
};

extern Chunk *__malloc_av_[258];
extern unsigned long __malloc_top_pad;
extern char *__malloc_sbrk_base;
extern unsigned long __malloc_max_sbrked_mem;
extern unsigned long __malloc_max_total_mem;
extern struct mallinfo __malloc_current_mallinfo;
extern char *_sbrk_r(struct _reent *, int);
extern void _free_r(struct _reent *, void *);

#define top_chunk (__malloc_av_[2])
#define arena_bytes (__malloc_current_mallinfo.arena)

void func_01ECD0A0(struct _reent *reent, unsigned int requested)
{
    Chunk *old_top = top_chunk;
    unsigned int old_size = old_top->size & ~3U;
    char *old_end = (char *)old_top + old_size;
    int grow = requested + __malloc_top_pad + 16;
    char *const failure = (char *)-1;
    char *base;

    if (__malloc_sbrk_base != failure)
        grow = ((unsigned int)grow + 4095UL) & ~4095UL;

    base = _sbrk_r(reent, grow);
    if (base == failure || ((unsigned int)base < (unsigned int)old_end && old_top != (Chunk *)__malloc_av_))
        return;

    arena_bytes += grow;
    if (base == old_end) {
        top_chunk->size = (grow + old_size) | 1;
    } else {
        unsigned int misalignment;
        int correction;
        char *end;

        if (__malloc_sbrk_base == failure)
            __malloc_sbrk_base = base;
        else
            arena_bytes += base - old_end;

        misalignment = (unsigned int)(base + 8) & 15;
        correction = 0;
        if (misalignment != 0) {
            correction = 16 - misalignment;
            base += correction;
        }
        correction += 4096L - ((unsigned int)(base + grow) & 4095U);
        end = _sbrk_r(reent, correction);
        if (end == failure)
            return;

        arena_bytes += correction;
        top_chunk = (Chunk *)base;
        top_chunk->size = ((end - base) + correction) | 1;

        if (old_top != (Chunk *)__malloc_av_) {
            Chunk *fence;
            if (old_size < 16) {
                top_chunk->size = 1;
                return;
            }

            old_size = (old_size - 12) & ~15U;
            old_top->size = (old_top->size & 1) | old_size;
            fence = (Chunk *)((char *)old_top + old_size);
            fence->forward = (Chunk *)5;
            fence->size = 5;
            if (old_size >= 16)
                _free_r(reent, (char *)old_top + 8);
        }
    }

    if ((unsigned long)arena_bytes > __malloc_max_sbrked_mem)
        __malloc_max_sbrked_mem = arena_bytes;
    if ((unsigned long)arena_bytes > __malloc_max_total_mem)
        __malloc_max_total_mem = arena_bytes;
}
