/* USA LEVEL_01.REL at 0x16D078. Retained C candidate.
 * Pinned link: 316 of 356 bytes, 89 differing words, first at +0x0.
 * Reopen when this check is possible. Verify the callback and output record types before recovering the saved values.
 */
typedef struct Item Item;

typedef struct {
    char pad_00[0x1C];
    void (*update)(Item *item, float delta);
} ItemOps;

struct Item {
    char pad_00[0x30];
    float position[4];
    const ItemOps *ops;
    char pad_44[0x20];
    unsigned int flags;
};

typedef struct {
    Item *item;
    char pad_04[0xC];
    float primary;
    float alternate;
    unsigned char flags;
    unsigned char state;
    char pad_1A[2];
} Slot;

typedef struct {
    Slot slots[12];
    char pad_150[9];
    unsigned char current;
} Owner;

typedef struct {
    Slot *slot;
    float position[4];
    float weight;
    unsigned int flags;
    unsigned int index;
} Entry;

int func_16D078(Owner *owner, Entry *entries, float delta, unsigned char *current)
{
    unsigned char index;
    int count = 0;

    for (index = 0; index < 12; ++index) {
        Slot *slot = &owner->slots[index];
        Item *item = slot->item;
        Entry *entry = &entries[count];

        if (index == owner->current)
            *current = count;
        if (!item)
            continue;
        entry->position[0] = item->position[0];
        entry->position[1] = item->position[1];
        entry->position[2] = item->position[2];
        entry->position[3] = item->position[3];
        if (!(slot->flags & 8))
            item->ops->update(item, delta);
        if (item->flags & 0xE)
            continue;
        entry->slot = slot;
        entry->index = index;
        entry->flags = 0;
        slot->state = 0;
        entry->weight = (entry->slot->flags & 1) ? slot->primary : slot->alternate;
        ++count;
    }
    return count;
}
