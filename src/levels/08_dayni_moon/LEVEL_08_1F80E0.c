/* RAC5 role
 * Symbol: func_1F80E0
 * Name: TriggeredDoor_Activate
 * Kind: descriptive
 * Subsystem: Doors / Triggers
 * Confidence: high
 * Behavior: Activates a door worked by a trigger. It searches the five door
 *   kinds for the key of the object's model part and returns 0 when none
 *   matches. Otherwise it stores the kind, turns the three stored references
 *   of the settings into pointers (the two object references become zero when
 *   the object has no class), resets the door's state and its collision proxy,
 *   builds the flag word of the part and, when the object has bounds,
 *   registers the proxy with the near or the far pool depending on whether the
 *   bounds exceed 8 units. Returns 1.
 * Evidence: The class callback table names this slot
 *   TriggeredDoor::activate, and the accepted TriggeredDoor::update, the body
 *   at LEVEL_01:0x1C4D60, uses the same kind table D_00252798, state and
 *   settings. func_09D490 is the accepted grid insertion routine and
 *   func_089D30 returns the two corners of an object's bounds.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1F80E0; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1F80E0 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    int key;
    char pad04[0x1C];
} DoorKind;

typedef struct {
    char pad00[0xC];
    int first;
    int second;
    int third;
    char pad18[8];
    int key;
    char pad24[0x10];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
    char pad08[0x37];
    unsigned char mode;
} Class;

typedef struct Object Object;

typedef struct Proxy {
    struct Proxy *next;
    char pad04[0xA];
    unsigned char kind;
    unsigned char far;
    Object *owner;
    struct Proxy *previous;
} Proxy;

typedef struct {
    Proxy proxy;
    float offset;
    float speed;
    float acceleration;
    unsigned char started;
} State;

typedef struct {
    char *volume;
    Object *watched;
    Object *condition;
} Settings;

struct Object {
    char pad00[0x40];
    Class *class_data;
    unsigned char part;
    unsigned char mode;
    unsigned char kind;
    char pad47[0x0D];
    Settings *settings;
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[0x0F];
    unsigned char distance;
};

typedef struct {
    char pad00[0x68];
} Pool;

extern DoorKind D_00252798[];
extern char *D_0024FC54;
extern Pool D_0027E978[];
extern int func_089D30(Vec4 *low, Vec4 *high, Object *object);
extern void func_09D490(Pool *pool, Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags);

static __inline__ void Resolve(Object **reference)
{
    if (*reference != 0) {
        Object *object = (Object *)(D_0024FC54 + (int)*reference);

        if (object->class_data == 0)
            *reference = 0;
        else
            *reference = object;
    }
}

static __inline__ int IsFar(const Vec4 *low, const Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Register(Object *object, Proxy *proxy)
{
    Vec4 low;
    Vec4 high;
    Part *part = &object->class_data->parts[object->part];
    unsigned int base = object->flags & 0x1420;
    unsigned int flags = base | 1;

    if (part->first != 0)
        flags = base | 0x81;
    if (part->second != 0)
        flags |= 0x100;
    if (part->third != 0)
        flags |= 0x200;
    if (object->class_data->mode == 1)
        flags |= 0x800;
    if (object->flags >> 3 & 1)
        flags |= 0x400;
    if (func_089D30(&low, &high, object)) {
        int far = IsFar(&low, &high);

        proxy->far = far;
        func_09D490(&D_0027E978[far], proxy, &low, &high, flags);
    }
}

int func_1F80E0(Object *object)
{
    Settings *settings = object->settings;
    State *state = object->state;
    unsigned int i;
    int key;

    key = object->class_data->parts[object->part].key;
    object->kind = 0xFF;
    for (i = 0; i < 5; i++) {
        if (D_00252798[i].key == key) {
            object->kind = i;
            break;
        }
    }
    if (object->kind == 0xFF)
        return 0;

    if (settings->volume != 0)
        settings->volume = D_0024FC54 + (int)settings->volume;
    Resolve(&settings->watched);
    Resolve(&settings->condition);
    object->mode = 0;
    object->distance = 0x3C;
    state->started = 1;
    state->proxy.kind = 2;
    state->offset = 0.0f;
    state->speed = 0.0f;
    state->acceleration = 0.0f;
    state->proxy.owner = object;
    state->proxy.previous = 0;
    state->proxy.next = 0;
    Register(object, &state->proxy);
    return 1;
}
