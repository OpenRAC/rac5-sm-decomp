/* USA LEVEL_08.REL at 0x20FC98, 244 bytes through the return delay slot.
 * The packed call at 0x202D68 identifies the entry. An alignment word
 * follows the body. The LEVEL_15 and LEVEL_21 copies use different globals.
 * Pinned GCC and gnu-ee-trial link 244 bytes. LEVEL_08 differs in 42 words,
 * beginning at +0x04. Reopen with a source shape that keeps the first
 * loaded group count live across the admission test and shares the same
 * address and branch schedule, then verify the local data bindings.
 * No matching credit.
 */

typedef struct {
    unsigned char data[0x90];
} PoolItem;

typedef struct Group Group;

typedef struct GroupAllocation {
    Group *owner;
    PoolItem *start;
    PoolItem *cursor;
} GroupAllocation;

struct Group {
    unsigned char pad[0x114];
    int count;
    Group *next;
    GroupAllocation *allocation;
};

typedef struct {
    unsigned char pad[0x1A9C];
    PoolItem *cursor;
    PoolItem *limit;
} ItemPool;

extern ItemPool D_00282388;
extern GroupAllocation *D_003EB474;

GroupAllocation *func_20FC98(int *allocated, Group **groups)
{
    PoolItem *cursor = D_00282388.cursor;
    PoolItem *limit = D_00282388.limit;
    GroupAllocation *base = D_003EB474;
    GroupAllocation *entry = base;
    Group *group = *groups;

    limit = cursor + (limit - cursor);
    while (group != 0) {
        int count = group->count;

        if (cursor + count > limit)
            break;
        group->allocation = entry;
        entry->start = cursor;
        entry->cursor = cursor;
        entry->owner = group;
        cursor += count;
        group = group->next;
        entry++;
    }

    D_00282388.cursor = D_00282388.cursor + (cursor - D_00282388.cursor);
    *allocated = entry - base;
    return base;
}
