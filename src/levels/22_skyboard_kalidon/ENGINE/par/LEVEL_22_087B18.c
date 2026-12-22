/* RAC5 role
 * Symbol: func_087B18
 * Name: PackParticleGroup
 * Kind: descriptive
 * Subsystem: Particles / Unit blocks
 * Confidence: high
 * Behavior: Packs the unit blocks of one particle group. A group whose kind
 *   has bit 7 set only gets its data released when its first block is empty.
 *   For the others it walks the block list with the unit stride of the node:
 *   empty blocks are unlinked and freed, and a block whose units still fit
 *   behind those of the previous block is copied there and freed. The copy
 *   goes by quadwords through func_021970 when the stride is a multiple of 16,
 *   else word by word. A group left without blocks is unlinked from its
 *   neighbours unless it is the node's own head.
 * Evidence: Freed blocks go back to the free list D_001EDE50 or through
 *   func_088EB8 and func_089040 by group kind, as in PAR_ClearGroup, and
 *   D_0016DD60 gives the capacity of each kind. Its accepted caller runs it
 *   after each group's callback.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x087B18; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x087B18 */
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

extern int D_0016DD60[];
extern PAR_Block *D_001EDE50;
extern Holder D_001EDE5C;
extern Holder D_001EDE70;
extern void func_088500(void *unit);
extern void func_088EB8(Holder *holder, PAR_Block *block);
extern void func_089040(Holder *holder, PAR_Block *block);
extern void func_021970(void *dest, const void *src, int quads);

static __inline__ void FreeBlock(int kind, PAR_Block *block)
{
    block->prev->next = block->next;
    block->next->prev = block->prev;
    switch (kind) {
    case 0:
        block->next = D_001EDE50;
        D_001EDE50 = block;
        break;
    case 1:
        func_088EB8(&D_001EDE5C, block);
        break;
    case 2:
        func_089040(&D_001EDE70, block);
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

void func_087B18(PAR_Node *node, PAR_Group *group)
{
    int kind = group->kind;
    int remaining;
    int limit;
    int stride;
    PAR_Block *block;

    if (kind & 0x80) {
        if (group->next->count == 0)
            func_088500(group->next->data);
        return;
    }
    remaining = -1;
    stride = node->stride;
    limit = D_0016DD60[kind];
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

                    func_021970(dest, src, size >> 4);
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
