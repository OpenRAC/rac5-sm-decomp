/* USA LEVEL_01.REL:0x039AC8 (76 bytes), representative placement.
 * Pinned compiler and GNU EE assembler, per-function trial with
 * -fno-schedule-insns: 76 linked bytes, five differing words, first
 * at +0x4. Reopen with the index, stride and table-base register
 * lifetimes before the local call. No matching credit.
 */

typedef struct {
    char pad00[0x20];
    void *items[0];
} ItemTable;

typedef struct {
    char pad00[4];
    ItemTable *table;
    char pad08[0x2C];
} Entry;

typedef struct {
    char pad00[4];
    Entry *entries;
} Sequence;

typedef struct {
    char pad00[0xC];
    int index;
    char pad10[0xD4];
    int handle;
} Actor;

typedef struct {
    char pad00[0x40];
    Sequence *sequence;
    unsigned char entry;
    char pad45[3];
    Actor *actor;
} Object;

extern void func_08B7F0(void *item, int handle, Actor *actor);

void func_039AC8(Object *obj)
{
    unsigned char index = obj->entry;
    Sequence *sequence = obj->sequence;
    Actor *actor = obj->actor;
    int item_index = actor->index;
    int handle = actor->handle;
    func_08B7F0((&sequence->entries[index])->table->items[item_index], handle, actor);
}
