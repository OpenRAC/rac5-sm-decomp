/* Free-list initializer with 1 reviewed USA placement.
 * Pinned GNU EE with -fno-schedule-insns links 88 bytes with
 * nine differing words, first at +0x0C. Retry the preheader's
 * header and stride register lifetimes.
 */

typedef struct {
    int first_offset;
    int stride;
} PoolLayout;

typedef struct {
    char unknown[0x14];
    PoolLayout *layout;
} PoolOwner;

typedef struct {
    int used;
    unsigned char *head;
} PoolHeader;

typedef struct {
    char unknown0[0xC];
    PoolHeader *header;
    char unknown10[4];
    int count;
} PoolBlock;

void func_203390(PoolOwner *owner, PoolBlock *block)
{
    PoolLayout *layout = owner->layout;
    int count = block->count - 1;
    int first_offset = layout->first_offset;
    PoolHeader *header = block->header;
    int stride = layout->stride;
    unsigned char *first = (unsigned char *)header + first_offset;
    unsigned char *last = first + stride * count;
    unsigned char *node = first;

    while (node != last) {
        unsigned char *next = node + stride;
        *(unsigned char **)(node + 0x48) = next;
        node = next;
    }
    *(unsigned char **)(node + 0x48) = 0;
    header->head = first;
    header->used = 0;
}
