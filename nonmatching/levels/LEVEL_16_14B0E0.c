/* USA LEVEL_16.REL at 0x14B0E0. Moves one entry into the pending table and updates its reference counters and flags.
 * Measured with pinned / gnu-ee-trial and the default compiler flags.
 * Isolated link produces 264 of 288 bytes with 67 differing words. First difference at +0x10.
 * Recover the original slot accessors and the points where the aliased pending entry is reloaded.
 */

typedef struct {
    unsigned char pad[0x40];
    unsigned short active;
    unsigned short pending;
} Link;

typedef struct {
    unsigned char pad[0x40];
    Link *link;
    unsigned char pad44[0x20];
    unsigned int flags;
} Entry;

typedef struct {
    Entry *entry;
    unsigned char pad04[0x18];
} Slot;

typedef struct {
    Entry *entry;
    float timer;
    int active;
    unsigned char pad0c[8];
} Pending;

typedef struct {
    Slot slots[12];
    unsigned char pad150[0x30];
    Pending pending[12];
} Table;

typedef struct {
    unsigned char pad[0x58];
    Table *table;
} Owner;

extern float D_001BD9F8;
extern void func_016CE8(void *entry);
extern void func_14AD70(Owner *owner, int index);

void func_14B0E0(Owner *owner, int index)
{
    Table *table = owner->table;
    Entry *entry = table->slots[index].entry;
    Pending *pending = &table->pending[index];

    pending->entry = entry;
    if ((entry->flags & 1) && entry->link)
        --entry->link->active;
    entry->flags &= ~1u;

    entry = pending->entry;
    if ((entry->flags & 6) && entry->link)
        --entry->link->pending;
    entry->flags &= ~6u;

    pending->entry->flags |= 0x20;
    pending->active = 1;
    pending->timer = D_001BD9F8;
    func_016CE8(pending->entry);
    func_14AD70(owner, index);
}
