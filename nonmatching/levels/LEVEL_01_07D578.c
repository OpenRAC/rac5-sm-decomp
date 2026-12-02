/* USA LEVEL_01.REL:0x07D578, 408-byte body.
 * gnu-ee-trial emits 404 bytes with the first difference at +0x3C.
 * Verify the callback's contract with func_088F98 and its downstream
 * helper before revisiting the register lifetimes across the item loop.
 */
typedef struct Entry Entry;
typedef struct Item Item;
typedef struct Node Node;
typedef struct Effect Effect;

typedef void (*ItemCallback)(Effect *, Item *);

struct Item {
    unsigned char reserved00[0x48];
    Node *node;
    unsigned char reserved4C[0x18];
    unsigned int flags;
    unsigned char reserved68[0x18];
};

typedef struct {
    unsigned char reserved00[0x3C];
    unsigned int flags;
    unsigned char reserved40[0x0C];
    void (*before_update)(Entry *);
} EntryControl;

struct Entry {
    unsigned char reserved00[0x0C];
    Item *items;
    EntryControl *control;
    unsigned char reserved14[0x1C];
    int item_count;
    unsigned char reserved34[0x0B];
    unsigned char group;
    unsigned short update_limit;
    unsigned char reserved42[2];
};

typedef struct {
    unsigned char reserved00[0x34];
    Entry *entries;
    int entry_count;
} Manager;

extern Manager *D_00206D90;
extern unsigned char D_001F616D;
extern void func_07D710(Effect *, Item *);
extern void func_088F98(Node *, void *, void *, float);

void func_07D578(float dt)
{
    Manager *manager = D_00206D90;
    Entry *entry;
    Entry *end;

    if (!manager)
        return;

    entry = manager->entries;
    end = entry + manager->entry_count;
    for (; entry != end; ++entry) {
        EntryControl *control = entry->control;
        ItemCallback callback;
        float step;
        Item *item;
        Item *item_end;
        int remaining;
        unsigned int excluded_group;

        if (control->before_update)
            control->before_update(entry);
        if (control->flags & 0x100)
            continue;

        excluded_group = D_001F616D ? 0 : (1u << (entry->group & 31)) & 0x242u;
        if (excluded_group) {
            callback = 0;
            step = 0.0f;
        } else {
            callback = func_07D710;
            step = dt;
        }

        item = entry->items;
        item_end = item + entry->item_count;
        remaining = entry->update_limit;
        for (; item != item_end && remaining != 0; ++item) {
            unsigned int flags = item->flags;
            Node *node;

            if (!(flags & 1u))
                continue;
            node = item->node;
            /* An active item consumes a slot even if its node is null. */
            --remaining;
            if (!node)
                continue;
            if (flags & 0x800u)
                continue;
            if ((flags & 0x40020u) != 0x20u)
                func_088F98(node, (void *)callback, item, step);
        }
    }
}
