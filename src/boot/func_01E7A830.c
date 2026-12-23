/* RAC5 role
 * Symbol: func_01E7A830
 * Name: PackParticleGroup
 * Kind: descriptive
 * Subsystem: Particles / Unit blocks
 * Confidence: high
 * Behavior: Packs the unit blocks of one particle group. A group whose kind
 *   has bit 7 set only gets its data released when its first block is empty.
 *   For the others it walks the block list: empty blocks are unlinked and
 *   freed, and a block whose units still fit behind those of the previous
 *   block is copied there and freed. A group left without blocks is unlinked
 *   from its neighbours unless it is the own head of the system.
 * Evidence: PAR_UpdateAndTesselate__F10DRAW_LayerT0Uib runs it after the
 *   update of each group. Freed blocks go to the list D_01F695A8 or through
 *   PAR_FreePool1 and PAR_FreePool2 by kind, as in
 *   PAR_ClearGroup__FP9PAR_Group, FastMemCopy__FPvPCvUi copies whole quadwords
 *   and D_01F1E958 gives the size of each kind.
 * Scope: SCUS_976.15, BOOT 0x01E7A830, one placement
 */

/* USA boot 0x01E7A830, 1096 bytes. */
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

extern int D_01F1E958[];
extern PAR_Block *D_01F695A8;
extern Holder gParPool1;
extern Holder gParPool2;
extern void PAR_UnitDestroy__FPv(void *unit);
extern void PAR_FreePool1(Holder *holder, PAR_Block *block);
extern void PAR_FreePool2(Holder *holder, PAR_Block *block);
extern void FastMemCopy__FPvPCvUi(void *dest, const void *src, unsigned int quads);

static __inline__ void FreeBlock(int kind, PAR_Block *block)
{
    block->prev->next = block->next;
    block->next->prev = block->prev;
    switch (kind) {
    case 0:
        block->next = D_01F695A8;
        D_01F695A8 = block;
        break;
    case 1:
        PAR_FreePool1(&gParPool1, block);
        break;
    case 2:
        PAR_FreePool2(&gParPool2, block);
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

void func_01E7A830(PAR_Node *node, PAR_Group *group)
{
    int kind = group->kind;
    int remaining;
    int limit;
    int stride;
    PAR_Block *block;

    if (kind & 0x80) {
        if (group->next->count == 0)
            PAR_UnitDestroy__FPv(group->next->data);
        return;
    }
    remaining = -1;
    stride = node->stride;
    limit = D_01F1E958[kind];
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

                    FastMemCopy__FPvPCvUi(dest, src, size >> 4);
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
