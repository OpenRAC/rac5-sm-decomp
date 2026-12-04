/* LEVEL_18:0x143DE8, ElectroSoldierMP teardown registered in the class table.
 * The 192-byte USA body links exactly with pinned / gnu-ee-trial (-O2 -G0).
 * The dispatcher passes the actor pointer. Dreamtime's ElectroSoldier02 uses
 * a different counter field at 0x158 instead of 0x408 in the owner table.
 * Revisit for promotion when the complete USA level gate verifies this body.
 */
typedef struct Node {
    float position[2];
    unsigned short pad08;
    unsigned short entry_index;
    unsigned short *next;
} Node;

typedef struct Entry {
    unsigned short fields[4];
} Entry;

typedef struct Pool {
    char pad00[0x60];
    Entry *entries;
    Node *nodes;
} Pool;

typedef struct SlotEntry {
    char pad00[0x18];
    unsigned char flags;
    char pad19[3];
} SlotEntry;

typedef struct SlotTable {
    SlotEntry entries[36];
    char pad3F0[0x18];
    unsigned char live_count;
} SlotTable;

typedef struct Owner {
    char pad00[0x58];
    SlotTable *table;
} Owner;

typedef struct Link {
    char pad00[0x2C];
    Owner *owner;
} Link;

typedef struct Slot {
    unsigned short handle;
    char pad02;
    unsigned char pool_index;
    char pad04[0x40];
    unsigned char entry_index;
} Slot;

typedef struct Obj Obj;

typedef struct ElectroSoldierActorView {
    char pad00[0x54];
    Link *link;
    Slot *slot;
} ElectroSoldierActorView;

extern Pool D_001DE778[];
extern void *memset(void *, int, unsigned int);
extern void func_085D88(Pool *, unsigned int);
struct P19338;
extern void func_016D98(struct P19338 *);

static __inline__ void release_handle(Pool *pool, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        func_085D88(pool, *handle);
        *handle = 0xFFFF;
    }
}

void func_143DE8(Obj *o)
{
    ElectroSoldierActorView *actor = (ElectroSoldierActorView *)o;
    Link *link = actor->link;
    Slot *slot = actor->slot;

    if (slot->entry_index != 0xFF) {
        SlotTable *table = link->owner->table;
        SlotEntry *entry = &table->entries[slot->entry_index];

        if (entry->flags & 1) {
            table->live_count--;
        }
        memset(entry, 0, sizeof(*entry));
        slot->entry_index = 0xFF;
    }
    release_handle(&D_001DE778[slot->pool_index], &slot->handle);
    func_016D98((struct P19338 *)o);
}
