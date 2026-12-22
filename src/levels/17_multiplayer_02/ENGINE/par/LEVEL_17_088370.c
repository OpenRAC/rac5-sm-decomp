/* RAC5 role
 * Symbol: func_088370
 * Name: PackParticleGroup
 * Kind: descriptive
 * Subsystem: Particles / Unit blocks
 * Confidence: high
 * Behavior: Packs the unit blocks of one particle group. A group whose kind
 *   has bit 7 set only gets its data released when its first block is empty.
 *   For the others it walks the block list with the unit stride of the node:
 *   empty blocks are unlinked and freed, and a block whose units still fit
 *   behind those of the previous block is copied there and freed. The copy
 *   goes by quadwords through func_0243F8 when the stride is a multiple of 16,
 *   else word by word. A group left without blocks is unlinked from its
 *   neighbours unless it is the node's own head.
 * Evidence: Freed blocks go back to the free list D_0023F9D0 or through
 *   func_0897A8 and func_089930 by group kind, as in PAR_ClearGroup, and
 *   D_001B8A90 gives the capacity of each kind. Its accepted caller runs it
 *   after each group's callback.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x088370; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x088370 */
typedef struct PAR_Block {
    struct PAR_Block *prev;
    struct PAR_Block *next;
    unsigned char *data;
    unsigned short first;
    unsigned short count;
} PAR_Block;

typedef struct PAR_Group {
    PAR_Block *prev;
    PAR_Block *next;
    struct PAR_Group *outer_next;
    struct PAR_Group *outer_previous;
    char pad10[2];
    unsigned char kind;
} PAR_Group;

typedef struct {
    char pad00[8];
    unsigned short stride;
    char pad0A[6];
    PAR_Group head;
} PAR_Node;

typedef struct Holder Holder;

extern int D_001B8A90[];
extern PAR_Block *D_0023F9D0;
extern Holder D_0023F9DC;
extern Holder D_0023F9F0;
extern void func_088DF0(void *unit);
extern void func_0897A8(Holder *holder, PAR_Block *block);
extern void func_089930(Holder *holder, PAR_Block *block);
extern void func_0243F8(void *dest, const void *src, int quads);

static __inline__ void FreeBlock(int kind, PAR_Block *block)
{
    block->prev->next = block->next;
    block->next->prev = block->prev;
    switch (kind) {
    case 0:
        block->next = D_0023F9D0;
        D_0023F9D0 = block;
        break;
    case 1:
        func_0897A8(&D_0023F9DC, block);
        break;
    case 2:
        func_089930(&D_0023F9F0, block);
        break;
    }
}

static __inline__ void CopyWords(void *dest, const void *src, int size)
{
    int *d = (int *)dest;
    const int *s = (const int *)src;
    int *end = (int *)((char *)dest + size);

    do {
        *d++ = *s++;
    } while (d != end);
}

void func_088370(PAR_Node *node, PAR_Group *group)
{
    int kind = group->kind;
    int remaining;
    int limit;
    int stride;
    PAR_Block *block;

    if (kind & 0x80) {
        if (group->next->count == 0)
            func_088DF0(group->next->data);
        return;
    }
    remaining = -1;
    stride = node->stride;
    limit = D_001B8A90[kind];
    block = group->next;
    if ((stride & 0xF) == 0) {
        while (block != (PAR_Block *)group) {
            PAR_Block *next = block->next;
            int count = block->count;

            if (count == 0) {
                FreeBlock(kind, block);
            } else {
                int size = count * stride;

                if (remaining >= size) {
                    PAR_Block *prev = block->prev;
                    unsigned char *src = block->data + block->first * stride;
                    unsigned char *dest = prev->data + (prev->first + prev->count) * stride;

                    func_0243F8(dest, src, size >> 4);
                    prev->count += count;
                    FreeBlock(kind, block);
                    remaining -= size;
                } else {
                    remaining = limit - (block->first * stride + size);
                }
            }
            block = next;
        }
    } else {
        while (block != (PAR_Block *)group) {
            PAR_Block *next = block->next;
            int count = block->count;

            if (count == 0) {
                FreeBlock(kind, block);
            } else {
                int size = count * stride;

                if (remaining >= size) {
                    PAR_Block *prev = block->prev;
                    unsigned char *src = block->data + block->first * stride;
                    unsigned char *dest = prev->data + (prev->first + prev->count) * stride;

                    CopyWords(dest, src, size);
                    prev->count += count;
                    FreeBlock(kind, block);
                    remaining -= size;
                } else {
                    remaining = limit - (block->first * stride + size);
                }
            }
            block = next;
        }
    }
    if (group->next == (PAR_Block *)group && group != &node->head) {
        group->outer_next->outer_previous = group->outer_previous;
        group->outer_previous->outer_next = group->outer_next;
        group->outer_next = group;
        group->outer_previous = group;
    }
}
