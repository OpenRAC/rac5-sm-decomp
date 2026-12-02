/* USA boot 0x01ECD308. Isolated sdk991111sq/ps2eeas body 1764 bytes.
 * First differing word at +0x0.
 * Recover the original arena word layout and live ranges at the large-bin scan while keeping a
 * true two-argument heap extension call.
 */
/*
 * SCUS_976.15 reentrant allocator, reconstructed from the retail code.
 * The chunk links and bin headers overlap the same arena word table.
 */
struct _reent;

struct malloc_chunk {
    unsigned int previous_size;
    unsigned int size;
    struct malloc_chunk *next;
    struct malloc_chunk *previous;
};

typedef struct malloc_chunk Chunk;

extern Chunk *__malloc_av_[258];
extern void __malloc_lock(struct _reent *);
extern void __malloc_unlock(struct _reent *);
extern void func_1ECD0A0(struct _reent *, unsigned int);

static __inline__ Chunk *bin_at(int index)
{
    return (Chunk *)(__malloc_av_ + 2 * index);
}

static __inline__ unsigned int chunk_size(const Chunk *chunk)
{
    return chunk->size & ~3U;
}

static __inline__ Chunk *chunk_after(Chunk *chunk, unsigned int size)
{
    return (Chunk *)((char *)chunk + size);
}

static __inline__ void unlink_chunk(Chunk *chunk)
{
    Chunk *previous = chunk->previous;
    Chunk *next = chunk->next;
    next->previous = previous;
    previous->next = next;
}

static __inline__ int size_bin(unsigned int size)
{
    unsigned int scale = size >> 9;
    if (scale == 0)
        return size >> 3;
    if (scale < 5)
        return 56 + (size >> 6);
    if (scale < 21)
        return 91 + scale;
    if (scale < 85)
        return 110 + (size >> 12);
    if (scale < 341)
        return 119 + (size >> 15);
    if (scale < 1365)
        return 124 + (size >> 18);
    return 126;
}

static __inline__ long long split_size(unsigned int size, unsigned int needed)
{
    if (size < needed)
        return -(long long)(needed - size);
    return (long long)(size - needed);
}

void *_malloc_r(struct _reent *reent, unsigned int bytes)
{
    unsigned int needed = bytes + 19;
    Chunk *victim;
    Chunk *bin;
    Chunk *remainder;
    Chunk *remainder_bin = bin_at(1);
    unsigned int *bin_map = (unsigned int *)(__malloc_av_ + 1);
    unsigned int available;
    long long remaining;
    unsigned long long block;
    int index;

    if (needed < 31)
        needed = 16;
    else
        needed &= ~15U;
    __malloc_lock(reent);

    if (needed < 504) {
        index = needed >> 3;
        bin = bin_at(index);
        victim = bin->previous;
        if (victim != bin) {
            unlink_chunk(victim);
            chunk_after(victim, chunk_size(victim))->size |= 1;
            goto allocated;
        }
        index += 2;
    } else {
        index = size_bin(needed);
        bin = bin_at(index);
        for (victim = bin->previous; victim != bin; victim = victim->previous) {
            available = chunk_size(victim);
            remaining = split_size(available, needed);
            if (remaining >= 16)
                break;
            if (remaining >= 0) {
                unlink_chunk(victim);
                chunk_after(victim, available)->size |= 1;
                goto allocated;
            }
        }
        if (victim == bin)
            ++index;
    }

    victim = remainder_bin->next;
    if (victim != remainder_bin) {
        Chunk *following;
        Chunk *previous;
        available = chunk_size(victim);
        remaining = split_size(available, needed);
        if (remaining >= 16) {
            victim->size = needed | 1;
            remainder = chunk_after(victim, needed);
            remainder_bin->previous = remainder;
            remainder_bin->next = remainder;
            remainder->next = remainder_bin;
            remainder->size = (unsigned int)remaining | 1;
            remainder->previous = remainder_bin;
            chunk_after(remainder, (unsigned int)remaining)->previous_size = (unsigned int)remaining;
            goto allocated;
        }
        remainder_bin->previous = remainder_bin;
        remainder_bin->next = remainder_bin;
        if (remaining >= 0) {
            chunk_after(victim, available)->size |= 1;
            goto allocated;
        }

        if (available < 512) {
            int bucket = available >> 3;
            *bin_map |= (unsigned int)(1ULL << (bucket / 4));
            following = bin_at(bucket)->next;
        } else {
            int bucket = size_bin(available);
            bin = bin_at(bucket);
            following = bin->next;
            if (following == bin) {
                *bin_map |= (unsigned int)(1ULL << (bucket / 4));
            } else {
                while (following != bin && available < chunk_size(following))
                    following = following->next;
            }
        }
        previous = following->previous;
        victim->previous = previous;
        victim->next = following;
        previous->next = victim;
        following->previous = victim;
    }

    block = 1ULL << (index / 4);
    if (block <= *bin_map) {
        if ((block & *bin_map) == 0) {
            index &= ~3;
            do {
                block <<= 1;
                index += 4;
            } while ((block & *bin_map) == 0);
        }
        for (;;) {
            int first = index;
            do {
                bin = bin_at(index);
                for (victim = bin->previous; victim != bin; victim = victim->previous) {
                    available = chunk_size(victim);
                    remaining = split_size(available, needed);
                    if (remaining >= 16)
                        goto take_split;
                    if (remaining >= 0)
                        goto take_unsplit;
                }
                index += index < 63 ? 2 : 1;
            } while ((index & 3) != 0);

            while ((first & 3) != 0) {
                --first;
                bin = bin_at(first);
                if (bin->next != bin)
                    goto next_group;
            }
            *bin_map &= ~(unsigned int)block;
        next_group:
            block <<= 1;
            if (block > *bin_map || block == 0)
                break;
            while ((block & *bin_map) == 0) {
                block <<= 1;
                index += 4;
            }
        }
    }

    victim = bin_at(0)->next;
    available = chunk_size(victim);
    remaining = split_size(available, needed);
    if (available < needed || remaining < 16) {
        func_1ECD0A0(reent, needed);
        victim = bin_at(0)->next;
        available = chunk_size(victim);
        remaining = split_size(available, needed);
        if (available < needed || remaining < 16) {
            __malloc_unlock(reent);
            return 0;
        }
    }
    victim->size = needed | 1;
    remainder = chunk_after(victim, needed);
    bin_at(0)->next = remainder;
    remainder->size = (unsigned int)remaining | 1;
    goto allocated;

take_unsplit:
    chunk_after(victim, available)->size |= 1;
    unlink_chunk(victim);
    goto allocated;

take_split:
    victim->size = needed | 1;
    unlink_chunk(victim);
    remainder = chunk_after(victim, needed);
    remainder_bin->previous = remainder;
    remainder_bin->next = remainder;
    remainder->size = (unsigned int)remaining | 1;
    remainder->next = remainder_bin;
    remainder->previous = remainder_bin;
    chunk_after(remainder, (unsigned int)remaining)->previous_size = (unsigned int)remaining;

allocated:
    __malloc_unlock(reent);
    return (char *)victim + 8;
}
