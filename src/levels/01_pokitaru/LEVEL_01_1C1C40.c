/* RAC5 role
 * Symbol: func_1C1C40
 * Name: AttachObjectSlots
 * Kind: inferred
 * Subsystem: Objects / Collision slots
 * Confidence: medium
 * Behavior: Computes two points from stored offsets and the position of the
 *   owner, builds a flag word from the owner flags and its table record, and
 *   registers the slot of the object with both. When a list is attached it
 *   also claims an entry of that list, remembers its number and marks the
 *   entry when the object is in state 5.
 * Evidence: func_095270 takes a pool, a slot handle, two corner points and
 *   flags in the accepted callers. func_16CDE8 looks for the object in twelve
 *   list entries, fills a free one with the two values and returns its number.
 *   What the list is for is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1C1C40; one complete USA placement
 */

/* LEVEL_01.REL:0x1C1C40 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0xC];
    int blocks_0C;
    int option_10;
    int option_14;
    char pad_18[0x34 - 0x18];
} Rec;

typedef struct {
    char pad_00[4];
    Rec *records;
    char pad_08[0x37];
    unsigned char kind_3F;
} Table;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[4];
    Table *table;
    unsigned char index;
    char pad_45[0x1F];
    unsigned int flags;
} Owner;

typedef struct {
    unsigned short handle;
    char pad_02;
    unsigned char set;
    Owner *owner;
    Vec3 low;
    Vec3 high;
    unsigned char next_set;
    char pad_21;
    unsigned short extra_flags;
} Link;

typedef struct {
    char pad_00[0x10];
    Link link;
    char pad_34[0x50];
    unsigned char slot;
} State;

typedef struct {
    char pad_00[0x18];
    unsigned char flags;
    char pad_19[3];
} Slot;

typedef struct {
    char pad_00[0x58];
    Slot *slots;
} List;

typedef struct {
    char pad_00[0x30];
    List *list;
} Info;

typedef struct {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0xE];
    Info *info;
    State *record;
} Object;

typedef struct {
    char pad_00[0x68];
} Pool;

extern Pool D_0022F6F8[];
extern void func_095270(Pool *pool, unsigned short *handle, Vec3 *low, Vec3 *high, unsigned int flags);
extern int func_16CDE8(List *list, Object *object, Info *info, float a, float b);

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ unsigned int BuildFlags(Owner *owner)
{
    Rec *record = &owner->table->records[owner->index];
    unsigned int common = owner->flags & 0x1420;
    unsigned int plain = common | 1;
    unsigned int flags = common | 0x81;

    if (record->blocks_0C == 0)
        flags = plain;
    if (record->option_10 != 0)
        flags |= 0x100;
    if (record->option_14 != 0)
        flags |= 0x200;
    if (owner->table->kind_3F == 1)
        flags |= 0x800;
    if (owner->flags >> 3 & 1)
        flags |= 0x400;
    return flags;
}

void func_1C1C40(Object *object)
{
    State *state = object->record;
    Info *info = object->info;
    Link *link = &state->link;
    Owner *owner = link->owner;
    Vec3 low;
    Vec3 high;
    unsigned int flags;
    unsigned char set;

    Add(&low, &link->low, &owner->position);
    Add(&high, &link->high, &owner->position);
    flags = BuildFlags(owner);
    set = link->next_set;
    link->set = set;
    func_095270(&D_0022F6F8[set], &link->handle, &low, &high, flags | link->extra_flags);
    if (info->list != 0) {
        state->slot = func_16CDE8(info->list, object, info, 0.6f, 0.8f);
        if (object->state == 5) {
            Slot *slot = &info->list->slots[state->slot];

            slot->flags |= 4;
        }
    }
}
