/* RAC5 role
 * Symbol: func_1B3F68
 * Name: SetPygmyState
 * Kind: descriptive
 * Subsystem: Moby classes / Pygmy
 * Confidence: high
 * Behavior: Moves a pygmy from one state to another and does nothing when
 *   both are equal. Leaving state 1 clears a bit of its path node and leaving
 *   state 14 sets a random timer. It then clears the movement vector and
 *   direction, starts the animation of the new state, sets a random timer or a
 *   random target point where the state needs one, and stores the state. In
 *   the states 9 to 15 the object counts as busy, and the group table is told
 *   when that differs from the bit stored for its node.
 * Evidence: The update method of the class calls this function with its
 *   state byte and the wanted state. func_0835F8 and func_0834F8 start
 *   animations, func_08B820 picks a point inside an emitter shape, func_09BF28
 *   removes the object from a collision pool, and func_180C50 marks a group
 *   member. func_180E88 is taken as its opposite from its use here. The
 *   original state names are unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1B3F68; one complete USA placement
 */

/* LEVEL_02.REL:0x1B3F68 */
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
    char pad_00[8];
    float speed;
} Motion;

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
    unsigned char step;
    unsigned char waypoint;
} State;

typedef struct {
    char pad_00[0x18];
    unsigned char active : 1;
    unsigned char unk_18_1 : 1;
    unsigned char walking : 1;
    unsigned char unk_18_3 : 5;
    unsigned char alert;
    char pad_1A[2];
} Node;

typedef struct {
    char pad_00[0x58];
    Node *nodes;
} NodeTable;

typedef struct {
    float target_x;
    float target_z;
    float direction_x;
    float direction_z;
    char pad_10[0xC];
    Vec3 velocity;
    char pad_28[4];
    Object *home;
    NodeTable *table;
    void *path;
    char pad_38[4];
    Object *prey;
    Object *target;
} Settings;

struct Object {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[4];
    Class *class_data;
    unsigned char part;
    unsigned char state;
    unsigned char count;
    char pad_47;
    Motion *motion;
    char pad_4C[8];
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

extern int rand(void);
extern float func_0276B0(void);
extern void func_031CC0(Settings *settings, Object *object, void *path, unsigned char *waypoint);
extern void func_07A800(Object *object);
extern float func_0834F8(Object *object, unsigned int animation);
extern void func_0835F8(Object *object, unsigned int animation, float blend, int a, int b, float start);
extern int func_083710(Object *object);
extern int func_083760(Object *object);
extern void func_08B820(Object *object, Vec3 *position);
extern void func_09BF28(Pool *pool, unsigned int id);
extern void func_180C50(NodeTable *table, unsigned int index);
extern void func_180E88(NodeTable *table, unsigned int index);

static __inline__ void Release(Pool *pool, unsigned short *id)
{
    if (*id != 0xFFFF) {
        func_09BF28(pool, *id);
        *id = 0xFFFF;
    }
}

static __inline__ void Detach(Object *object, Proxy *proxy)
{
    object->flags |= 8;
    Release(&D_00246BF8[proxy->set], &proxy->id);
}

static __inline__ Node *GetNode(Settings *settings, int index)
{
    return &settings->table->nodes[index];
}

static __inline__ int RandomInt(int range)
{
    return rand() % range;
}

static __inline__ float RandomRange(float low, float high)
{
    return rand() * 4.656612873077393e-10f * (high - low) + low;
}

static __inline__ void Play(Object *object, int animation)
{
    func_0835F8(object, animation, 0.25f, 0, 1, 0.0f);
}

void func_1B3F68(Object *object, unsigned char from, unsigned char to)
{
    Settings *settings;
    State *data;
    int alarmed;

    if (from == to)
        return;
    settings = object->settings;
    data = object->data;
    switch (from) {
    case 14:
        object->timer = func_0276B0() * 15.0f;
        break;
    case 1:
        GetNode(settings, data->node)->walking = 0;
        break;
    }
    alarmed = 0;
    settings->velocity.x = 0.0f;
    settings->velocity.z = 0.0f;
    settings->velocity.y = 0.0f;
    settings->direction_x = 0.0f;
    settings->direction_z = 0.0f;
    switch (to) {
    case 0:
        func_0834F8(object, 6);
        object->timer = RandomInt(60) + 90;
        to = 2;
        break;
    case 1:
        func_031CC0(settings, object, settings->path, &data->waypoint);
        func_0834F8(object, 8);
        break;
    case 2:
        Play(object, 6);
        object->timer = RandomInt(60) + 90;
        break;
    case 3: {
        Vec3 position;

        if (settings->target)
            func_08B820(settings->target, &position);
        else
            func_08B820(settings->home, &position);
        settings->target_x = position.x;
        settings->target_z = position.z;
        object->timer = RandomInt(60) + 90;
        break;
    }
    case 4:
        object->timer = RandomInt(45) + 45;
        if (func_083710(object) != 11)
            Play(object, 11);
        break;
    case 5:
        object->timer = RandomInt(9);
        if (object->timer > 0.0f)
            break;
        to = 6;
    case 6:
        Play(object, 11);
        break;
    case 7:
        Play(object, 7);
        object->motion->speed = RandomRange(0.5f, 1.5f);
        break;
    case 8:
        Play(object, 9);
        break;
    case 9:
        alarmed = 1;
        Play(object, 8);
        break;
    case 10:
        alarmed = 1;
        Play(object, 10);
        break;
    case 11:
        alarmed = 1;
        if (func_083710(object) != 11)
            Play(object, 11);
        break;
    case 12:
        alarmed = 1;
        Play(object, 10);
        break;
    case 13:
        alarmed = 1;
        if (func_083710(object) != 11)
            Play(object, 11);
        break;
    case 14:
        alarmed = 1;
        Play(object, 0);
        break;
    case 15:
        alarmed = 1;
        if (func_083760(object) == 0)
            Play(object, 6);
        break;
    case 16:
        Play(object, 10);
        break;
    case 17:
        Play(object, 5);
        break;
    case 18:
        data->step = 0;
        Play(object, 4);
        Detach(object, &data->proxy);
        break;
    case 19:
        object->count = 0;
        Play(object, 1);
        Detach(object, &data->proxy);
        break;
    case 20:
        Play(object, 3);
        break;
    case 21:
        func_07A800(object);
        break;
    }
    object->state = to;
    if (data->node != 0xFF) {
        if (GetNode(settings, data->node)->active) {
            if (!alarmed)
                func_180E88(settings->table, data->node);
        } else {
            if (alarmed)
                func_180C50(settings->table, data->node);
        }
    }
}
