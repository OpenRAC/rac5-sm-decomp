/* RAC5 role
 * Symbol: func_1B3650
 * Name: Pygmy::update
 * Kind: descriptive
 * Subsystem: Moby classes / Pygmy
 * Confidence: high
 * Behavior: Per-frame update of a pygmy. It lowers the timer by one, runs
 *   the handler of the current state and requests the next state with
 *   func_1B3F68 when a timer, an animation or a movement step is over. State 1
 *   follows a list of waypoints and registers the bounds of the owner again,
 *   and state 21 fades the object out with func_07A860.
 * Evidence: The class table names the method update of Pygmy. The state byte
 *   at 0x45 selects one of 21 cases, func_1B4470 returns the next behavior
 *   state and func_1B45D8, func_1B48F8 and func_1B4A28 to func_1B5228 are the
 *   handlers of single states. The original state names are unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1B3650; one complete USA placement
 */

/* LEVEL_02.REL:0x1B3650 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x0C];
    int solid;
    int second;
    int third;
    char pad_18[0x1C];
} Part;

typedef struct {
    char pad_00[4];
    Part *parts;
    char pad_08[0x37];
    unsigned char mode;
} Class;

typedef struct Object Object;

typedef struct {
    unsigned short id;
    char pad_02;
    unsigned char set;
    Object *owner;
    Vec3 low;
    Vec3 high;
    unsigned char next_set;
    char pad_21;
    unsigned short flags;
} Proxy;

typedef struct {
    char pad_00[0x1C];
    Proxy proxy;
    char pad_40[0x14];
    unsigned char node;
    char pad_55;
    unsigned char waypoint;
} State;

typedef struct {
    char pad_00[0x19];
    unsigned char alert;
    char pad_1A[2];
} Node;

typedef struct {
    char pad_00[0x58];
    Node *nodes;
} NodeTable;

typedef struct {
    char pad_00[8];
    float direction_x;
    float direction_z;
    char pad_10[0x20];
    NodeTable *table;
    void *path;
    char pad_38[4];
    Object *prey;
} Settings;

struct Object {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[4];
    Class *class_data;
    unsigned char part;
    unsigned char state;
    char pad_46[0xE];
    Settings *settings;
    State *data;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float timer;
};

typedef struct {
    char pad_00[0x68];
} Pool;

extern Pool D_00246BF8[];
extern char D_0023D570[];
extern char D_0023D5A0[];
extern char D_0023D5DC[];
extern int D_00224318;

extern int func_031C28(Settings *settings, Object *object, char *setup, void *path, unsigned char *waypoint, int flags);
extern int func_1B4470(Object *object);
extern void func_1B3F68(Object *object, unsigned char from, unsigned char to);
extern void func_09BF28(Pool *pool, unsigned int id);
extern void func_09B940(Pool *pool, Proxy *proxy, Vec3 *low, Vec3 *high, unsigned int flags);
extern int func_1B5728(Object *object);
extern void func_1B45D8(Object *object);
extern void func_1B48F8(Object *object);
extern float func_0136F0(Object *object, float *x, float *z, char *setup);
extern int func_0833A0(Object *object, int which);
extern void func_1B4A28(Object *object);
extern void func_1B4C18(Object *object);
extern void func_1B4DF8(Object *object);
extern void func_1B5040(Object *object);
extern void func_1B5228(Object *object);
extern int func_083710(Object *object);
extern int func_083760(Object *object);
extern void func_0835F8(Object *object, unsigned int animation, float blend, int a, int b, float start);
extern void func_013860(Object *object, float *x, float *z, State *state, char *setup);
extern void func_1B5350(Object *object);
extern void func_1B54B0(Object *object);
extern void func_07A860(Object *object, int amount);

static __inline__ void Release(Pool *pool, unsigned short *id)
{
    if (*id != 0xFFFF) {
        func_09BF28(pool, *id);
        *id = 0xFFFF;
    }
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Register(Proxy *proxy, Vec3 *low, Vec3 *high, int set, unsigned int flags)
{
    Release(&D_00246BF8[proxy->set], &proxy->id);
    proxy->set = set;
    func_09B940(&D_00246BF8[set], proxy, low, high, flags);
}

static __inline__ void Attach(Proxy *proxy)
{
    Object *owner;
    Part *part;
    Vec3 low;
    Vec3 high;
    unsigned int base;
    unsigned int flags;
    unsigned int plain;

    owner = proxy->owner;
    Add(&low, &proxy->low, &owner->position);
    Add(&high, &proxy->high, &owner->position);
    part = &owner->class_data->parts[owner->part];
    base = owner->flags & 0x1420;
    plain = base | 1;
    flags = base | 0x81;
    if (part->solid == 0)
        flags = plain;
    if (part->second != 0)
        flags |= 0x100;
    if (part->third != 0)
        flags |= 0x200;
    if (owner->class_data->mode == 1)
        flags |= 0x800;
    if (owner->flags >> 3 & 1)
        flags |= 0x400;
    Register(proxy, &low, &high, proxy->next_set, flags | proxy->flags);
}

static __inline__ Node *GetNode(Settings *settings, int index)
{
    return &settings->table->nodes[index];
}

static __inline__ int FollowPath(Object *object, Settings *settings, State *data)
{
    return func_031C28(settings, object, D_0023D5A0, settings->path, &data->waypoint, 0x40);
}

void func_1B3650(Object *object)
{
    Settings *settings = object->settings;
    State *data = object->data;
    int next;

    object->timer -= 1.0f;
    switch (object->state) {
    case 1:
        if (FollowPath(object, settings, data)) {
            next = func_1B4470(object);
            func_1B3F68(object, object->state, next);
        }
        Attach(&data->proxy);
        break;
    case 2:
        if (func_1B5728(object))
            func_1B3F68(object, object->state, 5);
        else if (GetNode(settings, data->node)->alert == 1)
            func_1B3F68(object, object->state, 4);
        else if (object->timer <= 0.0f && settings->prey == 0)
            func_1B3F68(object, object->state, 3);
        break;
    case 3:
        func_1B45D8(object);
        break;
    case 4:
        func_1B48F8(object);
        break;
    case 5:
        if (object->timer <= 0.0f)
            func_1B3F68(object, object->state, 6);
        break;
    case 6:
        if (func_0136F0(object, &settings->direction_x, &settings->direction_z, D_0023D5DC) >= 0.9f)
            func_1B3F68(object, object->state, 7);
        break;
    case 7:
    case 10:
    case 16:
        if (func_0833A0(object, 0)) {
            next = func_1B4470(object);
            func_1B3F68(object, object->state, next);
        }
        break;
    case 8:
        if (func_0833A0(object, 0))
            func_1B3F68(object, object->state, 9);
        break;
    case 9:
        func_1B4A28(object);
        break;
    case 11:
        func_1B4C18(object);
        break;
    case 12:
        func_1B4DF8(object);
        break;
    case 13:
        func_1B5040(object);
        break;
    case 14:
        func_1B5228(object);
        break;
    case 15:
        next = func_1B4470(object);
        if (next == 15) {
            if (func_083710(object) != 6 && func_083760(object) == 0)
                func_0835F8(object, 6, 0.25f, 0, 1, 0.0f);
        } else {
            func_1B3F68(object, object->state, next);
        }
        break;
    case 17:
        func_013860(object, &settings->direction_x, &settings->direction_z, data, D_0023D570);
        if (func_0833A0(object, 0)) {
            next = func_1B4470(object);
            func_1B3F68(object, object->state, next);
        }
        break;
    case 18:
        func_1B5350(object);
        break;
    case 19:
        func_1B54B0(object);
        break;
    case 20:
        if (func_0833A0(object, 0))
            func_1B3F68(object, object->state, 21);
        break;
    case 21:
        func_07A860(object, D_00224318);
        break;
    }
}
