/*
 * Isolated SN link, pinned (-O2 -G0). 432 bytes for a 516-byte body.
 * 108 differing words, first at +0x48.
 * Confirm the pool worker prototype and signed mode dispatch before
 * considering the module leads.
 */
/* USA boot: reserve space at the tail of a particle group's active blocks. */
typedef struct ParticleBlock {
    struct ParticleBlock *previous;
    struct ParticleBlock *next;
    unsigned char *data;
    unsigned short consumed;
    unsigned short emitted;
} ParticleBlock;

typedef struct {
    ParticleBlock *tail;
    ParticleBlock *first;
    void *active_links[2];
    unsigned short block_index;
    unsigned char mode;
    unsigned char limit_minus_one;
} ParticleGroup;

typedef struct {
    unsigned char reserved[8];
    unsigned short stride;
} ParticleBlockType;

typedef struct {
    int reserved;
    ParticleBlock head;
} ParticlePool;

extern ParticleBlock *D_01F695A8;
extern ParticlePool gParPool1, gParPool2;
extern ParticleBlock *func_01E7B8A8(ParticlePool *);
extern ParticleBlock *func_01E7BA40(ParticlePool *);

void *func_01E7AC78(int *emitted, ParticleGroup *group,
                    const ParticleBlockType *type, int count)
{
    ParticleBlock *tail = group->tail;
    ParticleBlock *block = tail;
    unsigned int mode = group->mode;
    int capacity = group->limit_minus_one + 1;
    int stride = type->stride;
    int used, available, has_block;

    if (tail == (ParticleBlock *)group || tail->consumed + tail->emitted == capacity) {
        switch (mode) {
        case 0:
            has_block = D_01F695A8 != 0;
            break;
        case 1:
            has_block = gParPool1.head.next != &gParPool1.head || D_01F695A8 != 0;
            break;
        case 2:
            has_block = gParPool2.head.next != &gParPool2.head
                     || gParPool1.head.next != &gParPool1.head || D_01F695A8 != 0;
            break;
        default:
            has_block = 0;
            break;
        }
        if (!has_block) {
            *emitted = 0;
            return 0;
        }

        tail = group->tail;
        switch (mode) {
        case 0:
            block = D_01F695A8;
            D_01F695A8 = block->next;
            break;
        case 1:
            block = func_01E7B8A8(&gParPool1);
            break;
        case 2:
            block = func_01E7BA40(&gParPool2);
            break;
        }
        block->previous = tail;
        block->next = tail->next;
        tail->next->previous = block;
        tail->next = block;
        block->consumed = 0;
        block->emitted = 0;
    }

    used = block->consumed + block->emitted;
    available = capacity - used;
    if (count < available) {
        block->emitted += count;
    } else {
        count = available;
        block->emitted = capacity - block->consumed;
    }
    *emitted = count;
    return block->data + stride * used;
}
