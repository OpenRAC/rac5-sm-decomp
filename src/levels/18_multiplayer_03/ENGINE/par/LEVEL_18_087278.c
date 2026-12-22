/* RAC5 role
 * Symbol: func_087278
 * Name: PackParticleGroup
 * Kind: descriptive
 * Subsystem: Particles / Unit blocks
 * Confidence: high
 * Behavior: Packs the unit blocks of one particle group. A group whose kind
 *   has bit 7 set only gets its data released when its first block is empty.
 *   For the others it walks the block list with the unit stride of the node:
 *   empty blocks are unlinked and freed, and a block whose units still fit
 *   behind those of the previous block is copied there and freed. The copy
 *   goes by quadwords through func_024028 when the stride is a multiple of 16,
 *   else word by word. A group left without blocks is unlinked from its
 *   neighbours unless it is the node's own head.
 * Evidence: Freed blocks go back to the free list D_0024EA50 or through
 *   func_0886B0 and func_088838 by group kind, as in PAR_ClearGroup, and
 *   D_001C6B90 gives the capacity of each kind. Its accepted caller runs it
 *   after each group's callback.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x087278; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x087278 */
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

extern int D_001C6B90[];
extern PAR_Block *D_0024EA50;
extern Holder D_0024EA5C;
extern Holder D_0024EA70;
extern void func_087CF8(void *unit);
extern void func_0886B0(Holder *holder, PAR_Block *block);
extern void func_088838(Holder *holder, PAR_Block *block);
extern void func_024028(void *dest, const void *src, int quads);

static __inline__ void FreeBlock(int kind, PAR_Block *block)
{
    block->prev->next = block->next;
    block->next->prev = block->prev;
    switch (kind) {
    case 0:
        block->next = D_0024EA50;
        D_0024EA50 = block;
        break;
    case 1:
        func_0886B0(&D_0024EA5C, block);
        break;
    case 2:
        func_088838(&D_0024EA70, block);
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

void func_087278(PAR_Node *node, PAR_Group *group)
{
    int kind = group->kind;
    int remaining;
    int limit;
    int stride;
    PAR_Block *block;

    if (kind & 0x80) {
        if (group->next->count == 0)
            func_087CF8(group->next->data);
        return;
    }
    remaining = -1;
    stride = node->stride;
    limit = D_001C6B90[kind];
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

                    func_024028(dest, src, size >> 4);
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
