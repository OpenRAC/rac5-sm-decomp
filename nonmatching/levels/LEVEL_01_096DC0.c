/* USA LEVEL_01.REL [0x096DC0, 0x097208).
 * pinned/gnu-ee-trial. Linked body 964 B, retail body 1096 B.
 * 264 differing words, first difference +0x0.
 * -quiet -O2 -G0. 20 reviewed placements.
 * Review the two repeated unlink paths and the aligned versus word-copy branch register
 * lifetimes.
 */
typedef struct ParticleBlock ParticleBlock;
typedef struct ParticleBucket ParticleBucket;
typedef struct Holder Holder;

struct ParticleBlock {
    ParticleBlock *prev;
    ParticleBlock *next;
    int *data;
    unsigned short offset;
    unsigned short used;
};

struct ParticleBucket {
    union {
        struct {
            ParticleBlock *prev;
            ParticleBlock *next;
            ParticleBucket *next_bucket;
            ParticleBucket *prev_bucket;
        } links;
        ParticleBlock sentinel;
    } list;
    char pad_10[2];
    unsigned char pool;
};

struct ParticleNode {
    char pad_00[8];
    unsigned short stride;
    char pad_0a[6];
    ParticleBucket head;
};

extern const unsigned int D_002108E0[];
extern ParticleBlock *D_00298290;
extern Holder D_0029829C;
extern Holder D_002982B0;

extern void func_097840(int *);
extern void func_0981F8(Holder *, ParticleBlock *);
extern void func_098380(Holder *, ParticleBlock *);
extern void func_026FE0(void *, const void *, unsigned int);

static __inline__ void release_block(unsigned int pool, ParticleBlock *block)
{
    block->prev->next = block->next;
    block->next->prev = block->prev;
    if (pool == 1) {
        func_0981F8(&D_0029829C, block);
    } else if (pool == 0) {
        block->next = D_00298290;
        D_00298290 = block;
    } else if (pool == 2) {
        func_098380(&D_002982B0, block);
    }
}

void func_096DC0(struct ParticleNode *node, ParticleBucket *bucket)
{
    ParticleBlock *head = &bucket->list.sentinel;
    unsigned int pool = bucket->pool;
    ParticleBlock *block;
    ParticleBlock *next;
    unsigned int stride;
    unsigned int capacity;
    unsigned int used;
    int remaining = -1;
    int size;

    if (pool & 0x80) {
        block = head->next;
        if (block->used == 0)
            func_097840(block->data);
        return;
    }
    stride = node->stride;
    capacity = D_002108E0[pool];
    if ((stride & 15) == 0) {
        for (block = head->next; block != head; block = next) {
            next = block->next;
            used = block->used;
            if (used == 0) {
                release_block(pool, block);
                continue;
            }
            size = (int)(stride * used);
            if (remaining < size) {
                remaining = (int)(capacity - (block->offset * stride + size));
            } else {
                ParticleBlock *prev = block->prev;
                func_026FE0((char *)prev->data + (prev->offset + prev->used) * stride,
                            (char *)block->data + block->offset * stride, size >> 4);
                prev->used += used;
                release_block(pool, block);
                remaining = (int)((unsigned int)remaining - size);
            }
        }
    } else {
        for (block = head->next; block != head; block = next) {
            used = block->used;
            next = block->next;
            if (used == 0) {
                release_block(pool, block);
                continue;
            }
            size = (int)(stride * used);
            if (remaining < size) {
                remaining = (int)(capacity - (block->offset * stride + size));
            } else {
                ParticleBlock *prev = block->prev;
                int *src = (int *)((char *)block->data + block->offset * stride);
                int *dst = (int *)((char *)prev->data + (prev->offset + prev->used) * stride);
                unsigned int end = (unsigned int)dst + (unsigned int)size;
                remaining = (int)((unsigned int)remaining - size);
                do {
                    *dst++ = *src++;
                } while ((unsigned int)dst != end);
                prev->used += used;
                release_block(pool, block);
            }
        }
    }
    if (head->next == head && bucket != &node->head) {
        bucket->list.links.next_bucket->list.links.prev_bucket = bucket->list.links.prev_bucket;
        bucket->list.links.prev_bucket->list.links.next_bucket = bucket->list.links.next_bucket;
        bucket->list.links.prev_bucket = bucket;
        bucket->list.links.next_bucket = bucket;
    }
}
