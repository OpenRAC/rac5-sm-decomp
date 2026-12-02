/* USA LEVEL_15 / LEVEL_21, 0x0F54E8, 360-byte body.
 * Isolated SN link with pinned/gnu-ee-trial and -O2 -G0.
 * 356 linked bytes, 63 differing words, first difference +0x14.
 * Recover the table-search counter and the common object-advance edge.
 * Reconcile slot and handler field types with the accepted adjacent
 * routines.
 */
typedef struct Object Object;
typedef struct {
    int id;
    int type;
    Object *object;
} Slot;
struct Object {
    char pad00[0x5C];
    int id;
    char pad60[0x20];
};
typedef struct {
    unsigned int tag;
    void (*init)(int, void *);
    int (*index)(Object *);
} Handler;
typedef struct {
    char pad00[0xC];
    Object *objects;
    char pad10[0x14];
    unsigned int tag;
    char pad28[8];
    int object_count;
    char pad34[0x10];
} Entry;
typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} Assets;

extern Assets *D_0015B710;
extern Handler D_0016F368[];

static inline Entry *find_entry(Assets *assets, unsigned int tag)
{
    unsigned int count = assets->count;
    unsigned int i;
    for (i = 0; i < count; i++)
        if (assets->entries[i].tag == tag)
            return &assets->entries[i];
    return 0;
}

void func_0F54E8(Slot *slots, int type)
{
    Entry *entry = find_entry(D_0015B710, D_0016F368[type].tag);
    Object *object;
    Object *end;
    Slot *slot;

    if (entry == 0)
        return;
    object = entry->objects;
    end = object + entry->object_count;
    while (object != end) {
        int index = D_0016F368[type].index(object);
        if (index >= 2) {
            slot = &slots[index];
            if (slot->object == 0) {
                slot->object = object;
                slot->id = object->id;
            }
        } else {
            for (slot = slots; slot != slots + 0x400; slot++) {
                if (slot->id == object->id) {
                    if (slot->object == 0) {
                        slot->object = object;
                        slot->type = type;
                    }
                    break;
                }
            }
        }
        object++;
    }
}
