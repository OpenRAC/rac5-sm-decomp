/* RAC5 role
 * Symbol: func_087DE0
 * Name: PackParticleGroup
 * Kind: descriptive
 * Subsystem: Particles / Unit blocks
 * Confidence: high
 * Behavior: Packs the unit blocks of one particle group. A group whose kind
 *   has bit 7 set only gets its data released when its first block is empty.
 *   For the others it walks the block list with the unit stride of the node:
 *   empty blocks are unlinked and freed, and a block whose units still fit
 *   behind those of the previous block is copied there and freed. The copy
 *   goes by quadwords through func_024620 when the stride is a multiple of 16,
 *   else word by word. A group left without blocks is unlinked from its
 *   neighbours unless it is the node's own head.
 * Evidence: Freed blocks go back to the free list D_0024E850 or through
 *   func_089218 and func_0893A0 by group kind, as in PAR_ClearGroup, and
 *   D_001C6810 gives the capacity of each kind. Its accepted caller runs it
 *   after each group's callback.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x087DE0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x087DE0 */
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

extern int D_001C6810[];
extern PAR_Block *D_0024E850;
extern Holder D_0024E85C;
extern Holder D_0024E870;
extern void func_088860(void *unit);
extern void func_089218(Holder *holder, PAR_Block *block);
extern void func_0893A0(Holder *holder, PAR_Block *block);
extern void func_024620(void *dest, const void *src, int quads);

static __inline__ void FreeBlock(int kind, PAR_Block *block)
{
    block->prev->next = block->next;
    block->next->prev = block->prev;
    switch (kind) {
    case 0:
        block->next = D_0024E850;
        D_0024E850 = block;
        break;
    case 1:
        func_089218(&D_0024E85C, block);
        break;
    case 2:
        func_0893A0(&D_0024E870, block);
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

void func_087DE0(PAR_Node *node, PAR_Group *group)
{
    int kind = group->kind;
    int remaining;
    int limit;
    int stride;
    PAR_Block *block;

    if (kind & 0x80) {
        if (group->next->count == 0)
            func_088860(group->next->data);
        return;
    }
    remaining = -1;
    stride = node->stride;
    limit = D_001C6810[kind];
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

                    func_024620(dest, src, size >> 4);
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
