/* USA FRONTEND.REL:0x012848, retained C.
 * Representative link under pinned/gnu-ee-trial -O2 -G0, 272/412 bytes, 103 differing words, first difference +0x0.
 * Isolated links reproduced the complete body at 0/21 placements.
 * Reopen: Recover the original 0x30-byte subrecord initialization and the quadword-save route. Recheck the accepted caller's status declaration.
 * No matching credit.
 */
typedef struct {
    unsigned int field00;
    unsigned int field04;
    unsigned int field08;
    unsigned char flag0c;
    unsigned char pad0d[3];
    int field10;
    unsigned int field14;
    unsigned char pad18[0xc];
    unsigned char state;
    unsigned char pad25[3];
    int field28;
    unsigned int field2c;
} RenderPart;

typedef struct {
    RenderPart root;
    RenderPart parts[3];
    float colorC0;
    float colorC4;
    unsigned int fieldC8;
    unsigned char flagCC;
    unsigned char flagCD;
    unsigned char padCE[2];
    unsigned int fieldD0;
    int fieldD4;
    int fieldD8;
    int fieldDC;
    unsigned char padE0[4];
} RenderEntry;

typedef struct {
    unsigned char pad00[0x28];
    unsigned char *end;
    unsigned char *cursor;
    int active;
    unsigned int count;
    unsigned char pad38[4];
    unsigned int field3c;
    float color40;
    float color44;
    unsigned char pad48[4];
    unsigned char flag4c;
    unsigned char flag4d;
    unsigned char pad4e[0x1e];
    unsigned int field6c;
    unsigned int field70;
} RenderQueue;

int func_012848(RenderQueue *queue, unsigned int field00, unsigned int fieldD0,
                 int fieldD4, int fieldD8, int fieldDC, int flag0c,
                 int field28, int field10, unsigned int field2c)
{
    RenderEntry *entry;
    RenderPart *part;

    if (queue->active != 0)
        return 0;
    entry = (RenderEntry *)queue->cursor;
    if (queue->cursor > queue->end - sizeof(*entry))
        return 0;

    entry->flagCC = queue->flag4c;
    entry->flagCD = queue->flag4d;
    entry->colorC0 = queue->color40;
    entry->fieldC8 = 0xffffffff;
    entry->colorC4 = queue->color44;
    entry->fieldD0 = fieldD0;
    entry->fieldD4 = fieldD4;
    entry->fieldD8 = fieldD8;
    entry->fieldDC = fieldDC;
    entry->root.field08 = queue->field70;
    entry->root.field10 = field10;
    entry->root.field14 = queue->field6c;
    entry->root.flag0c = flag0c;
    entry->root.field00 = field00;
    entry->root.state = 0;
    entry->root.field04 = queue->field3c;
    entry->root.field2c = field2c;
    entry->root.field28 = field28;

    part = entry->parts;
    do {
        part->field08 = 0xffffffff;
        part->field14 = 0xffffffff;
        part->field10 = 0;
        part->flag0c = 0;
        part->field00 = 0;
        part->field04 = 0xffffffff;
        *(unsigned int *)((unsigned char *)part + 0x18) = 0xffffffff;
        part->state = 0;
        part->field2c = field2c;
        part->field28 = field28;
        ++part;
    } while (part != entry->parts + 3);

    ++queue->count;
    queue->cursor += sizeof(*entry);
    if (queue->cursor <= queue->end)
        return 1;
    queue->cursor = queue->end;
    return 0;
}
