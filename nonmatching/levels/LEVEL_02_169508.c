/*
 * USA LEVEL_02.REL 169508 with GCC -O2 -G0. The isolated representative link
 * is 380/388 bytes with 86 word differences, first at +0x2C. Resolve the
 * entry and owner cursor aliases and the tail link types. Accepted 16AD60
 * forwards a live object argument despite its void(void) declaration.
 */

typedef struct Object Object;
typedef struct Link Link;

typedef struct {
    Object *object;
    char pad04[0x18];
} OwnerSlot;

typedef struct {
    OwnerSlot slots[8];
    Object *active[8];
} OwnerSlots;

typedef struct {
    Object *object;
    char pad04[0xC];
} GroupSlot;

typedef struct {
    GroupSlot slots[7];
} GroupSlots;

typedef struct {
    char pad00[0x54];
    void *state;
} Owner;

typedef struct {
    char pad00[0x10];
    Owner *owner;
    char pad14[4];
    Owner *group;
    Object *cached;
} State;

typedef struct {
    char pad00[0x40];
    unsigned short count;
} ClassRecord;

typedef struct {
    float x, y, z;
} Vec3;

struct Link {
    Link *next;
    char pad04[0xC];
    unsigned int in_list;
    Link **previous_link;
};

typedef struct {
    unsigned int header;
    Link link;
} ListState;

struct Object {
    Vec3 row0;
    float pad0C;
    Vec3 row1;
    float pad1C;
    Vec3 row2;
    char pad2C[0x40 - 0x2C];
    ClassRecord *class_record;
    unsigned char pad44;
    unsigned char mode;
    char pad46[0x54 - 0x46];
    State *state;
    ListState *list;
    char pad5C[8];
    int flags;
};

extern Vec3 D_0022CE28;
extern Vec3 D_0022CE08;
extern Vec3 D_0022CE18;
extern void func_1698B8(Object *object, int mode, int event);

static __inline__ void copy_row(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void func_169508(Object *object)
{
    State *state = object->state;
    OwnerSlots *owner = state->owner->state;
    GroupSlots *group;
    OwnerSlot *entry = owner->slots;
    Object **active = owner->active;
    GroupSlot *slot;
    Link *link;
    unsigned int i = 0;

    do {
        if (entry->object == object) {
            *active = 0;
            break;
        }
        ++entry;
        ++active;
    } while (++i < 8);

    group = state->group->state;
    i = 1;
    slot = &group->slots[i];
    do {
        if (slot->object == object) {
            slot->object = 0;
            break;
        }
        ++slot;
    } while (++i < 7);

    object->flags |= 0x30;
    if ((object->flags & 1) && object->class_record != 0)
        --object->class_record->count;
    object->flags &= ~1;
    state->cached = 0;
    copy_row(&object->row0, &D_0022CE28);
    copy_row(&object->row1, &D_0022CE08);
    copy_row(&object->row2, &D_0022CE18);
    func_1698B8(object, object->mode, 0);

    link = &object->list->link;
    if (link->previous_link != 0) {
        *link->previous_link = link->next;
        if (link->next != 0)
            link->next->previous_link = link->previous_link;
        link->previous_link = 0;
    }
    link->in_list = 0;
}
