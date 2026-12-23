/* RAC5 role
 * Symbol: func_169508
 * Name: DetachFromGroup
 * Kind: descriptive
 * Subsystem: Moby classes / ClankBot
 * Confidence: medium
 * Behavior: Takes an object out of the group of its owner. Clears the entry
 *   that belongs to the object in the slot table and in the place table, sets
 *   the flags 0x30 and clears the visible flag with its class counter, clears
 *   a field of the owner, copies three constant axes into the object, sets
 *   state 0 and unlinks its collision proxy.
 * Evidence: A state function of the ClankBot class calls only this body.
 *   func_1698B8 changes the state of a group enemy from its first to its
 *   second value, and the proxy layout with next, owner and link fields is the
 *   one of the other collision proxies. What the two tables of the owner stand
 *   for is inferred from the searches.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x169508; one complete USA placement
 */

/* LEVEL_02.REL:0x169508 */
typedef struct Object Object;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Slot {
    Object *object;
    char pad_04[0x18];
} Slot;

typedef struct SlotTable {
    Slot slots[8];
    void *users[8];
} SlotTable;

typedef struct Place {
    Object *object;
    char pad_04[0xC];
} Place;

typedef struct Holder {
    char pad_00[0x54];
    void *table;
} Holder;

typedef struct Owner {
    char pad_00[0x10];
    Holder *slots;
    char pad_14[4];
    Holder *places;
    int active;
} Owner;

typedef struct Class {
    char pad_00[0x40];
    unsigned short visible_count;
} Class;

typedef struct Proxy {
    struct Proxy *next;
    char pad_04[0xC];
    void *owner;
    struct Proxy **link;
} Proxy;

typedef struct State {
    char pad_00[4];
    Proxy proxy;
} State;

struct Object {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Class *cls;
    char pad_44;
    unsigned char state;
    char pad_46[0xE];
    Owner *owner;
    State *data;
    char pad_5C[8];
    int flags;
};

extern Vec3 D_0022CE28;
extern Vec3 D_0022CE08;
extern Vec3 D_0022CE18;
extern void func_1698B8(Object *object, int state, int mode);

static inline void Copy(Vec4 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void ReleaseSlot(SlotTable *table, Object *object)
{
    unsigned int i;

    for (i = 0; i < 8; i++) {
        if (table->slots[i].object == object) {
            table->users[i] = 0;
            return;
        }
    }
}

static inline void ReleasePlace(Place *places, Object *object)
{
    unsigned int i;

    for (i = 1; i < 7; i++) {
        if (places[i].object == object) {
            places[i].object = 0;
            return;
        }
    }
}

static inline void Hide(Object *object)
{
    if (object->flags & 1) {
        if (object->cls)
            object->cls->visible_count--;
    }
    object->flags &= ~1;
}

static inline void Unlink(Proxy *proxy)
{
    if (proxy->link) {
        *proxy->link = proxy->next;
        if (proxy->next)
            proxy->next->link = proxy->link;
        proxy->link = 0;
    }
}

void func_169508(Object *object)
{
    Owner *owner = object->owner;
    State *data;

    ReleaseSlot(owner->slots->table, object);
    ReleasePlace(owner->places->table, object);
    object->flags |= 0x30;
    Hide(object);
    owner->active = 0;
    Copy(&object->right, &D_0022CE28);
    Copy(&object->up, &D_0022CE08);
    Copy(&object->forward, &D_0022CE18);
    func_1698B8(object, object->state, 0);
    data = object->data;
    Unlink(&data->proxy);
    data->proxy.owner = 0;
}
