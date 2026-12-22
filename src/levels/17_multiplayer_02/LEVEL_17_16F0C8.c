/* RAC5 role
 * Symbol: func_16F0C8
 * Name: UpdateCreatureWalk
 * Kind: descriptive
 * Subsystem: Multiplayer / Creature AI
 * Confidence: high
 * Behavior: Per-frame walk state of a multiplayer creature. It keeps or
 *   replaces the current target (a decoy object within 10 units, an old target
 *   that is still valid, or the nearest player within 25 units) and changes to
 *   state 5 when there is one. Otherwise it changes state when the delay is
 *   over or the path node is of kind 1, else it moves along the path,
 *   registers its collision proxy again and starts animation 11 if it is not
 *   playing.
 * Evidence: func_16E838 receives the old and new state, func_111F10 returns
 *   the nearest player with a squared distance compared with 625, and
 *   func_02D7F8 moves the object along its config. func_086E80 and func_086898
 *   remove and add the proxy in a pool. The names of the states are not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x16F0C8; one complete USA placement
 */

/* LEVEL_17.REL:0x16F0C8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Object Object;
typedef struct Volume Volume;

typedef struct {
    char pad00[0xC];
    int field_0C;
    int field_10;
    int field_14;
    char pad18[0x1C];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
    char pad08[0x1C];
    unsigned int id;
    char pad28[0x17];
    unsigned char kind;
} Class;

typedef struct {
    char pad00[0x19];
    unsigned char kind;
    char pad1A[2];
} Node;

typedef struct {
    char pad00[0x58];
    Node *nodes;
} Path;

typedef struct {
    char pad00[0x2C];
    Volume *volume;
    Path *path;
} Config;

typedef struct {
    unsigned short id;
    unsigned char pad02;
    unsigned char pool;
    Object *target;
    Vec3 low;
    Vec3 high;
    unsigned char next_pool;
    char pad21;
    unsigned short flags;
} Proxy;

typedef struct {
    char *health;
    char pad04[0x18];
    Proxy proxy;
    char pad40[0x10];
    Object *target;
    unsigned char node;
} State;

struct Object {
    char pad00[0x30];
    Vec4 position;
    Class *type;
    unsigned char part;
    unsigned char mode;
    char pad46[0xE];
    Config *config;
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float delay;
    char pad74[0xC];
};

typedef struct {
    char pad000[0x30];
    Vec4 position;
    char pad040[0x55C];
    Object *object;
} Player;

typedef struct {
    char pad00[0xC];
    Object *objects;
    char pad10[0x20];
    int count;
} Level;

typedef struct {
    char pad00[0x68];
} Pool;

typedef struct {
    unsigned char on;
} Flag;

extern Level *D_001B1894;
extern float D_001B5CA0;
extern float D_001C9FE8[];
extern Pool D_001CF6F8[];

extern int func_037C08(char *health);
extern int func_076C28(Volume *volume, float *point);
extern Player *func_111F10(float *position, float *distance2);
extern int func_02D7F8(float amount, Config *config, Object *object, float *other, unsigned int flags);
extern void func_086E80(Pool *pool, unsigned int id);
extern void func_086898(Pool *pool, Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_16E838(Object *object, int mode, int next);
extern int func_0704F0(Object *object);
extern void func_0703D8(Object *object, unsigned int index, float blend, int a, int b, float time);

static __inline__ Flag IsDecoy(Object *object)
{
    Flag result;

    result.on = 0;
    if (object != 0)
        result.on = object->type->id == 0xC9B607EE;
    return result;
}

static __inline__ void Copy3(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Copy4(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ float Distance2XZ(const Vec4 *a, const Vec4 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ float Distance2(const Vec4 *a, const Vec4 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ Object *FindDecoy(Object *self)
{
    float bestDistance = 100.0f;
    Object *object = D_001B1894->objects;
    Object *end = object + D_001B1894->count;
    Object *best = 0;

    for (; object != end; object++) {
        if ((object->flags & 1) && object->mode == 3) {
            float distance = Distance2XZ(&object->position, &self->position);

            if (distance < bestDistance) {
                bestDistance = distance;
                best = object;
            }
        }
    }
    return best;
}

static __inline__ Flag FindTarget(Object *object, State *state, Config *config)
{
    Object *found;
    Player *player;
    Vec4 position;
    float distance;
    Flag result;

    result.on = 1;
    if (IsDecoy(state->target).on) {
        if (state->target->mode != 3)
            state->target = 0;
        if (state->target != 0)
            return result;
    }
    found = FindDecoy(object);
    if (found != 0) {
        state->target = found;
        return result;
    }
    if (state->target != 0) {
        if (func_037C08(state->target->state->health))
            state->target = 0;
        else if (!func_076C28(config->volume, &state->target->position.x))
            state->target = 0;
        else if (Distance2(&object->position, &state->target->position) > 625.0f)
            state->target = 0;
        if (state->target != 0)
            return result;
    }
    player = func_111F10(&object->position.x, &distance);
    if (player != 0) {
        Copy3(&position, &player->position);
        if (func_076C28(config->volume, &position.x) && distance <= 625.0f) {
            state->target = player->object;
            return result;
        }
    }
    result.on = 0;
    return result;
}

static __inline__ int Walk(Object *object, Config *config)
{
    Vec4 position;

    Copy4(&position, &object->position);
    return func_02D7F8(D_001B5CA0, config, object, D_001C9FE8, 0);
}

static __inline__ void AddOffset(Vec4 *out, const Vec3 *offset, const Vec4 *position)
{
    out->x = offset->x + position->x;
    out->y = offset->y + position->y;
    out->z = offset->z + position->z;
}

static __inline__ Node *GetNode(Path *path, unsigned char index)
{
    Node *node = path->nodes;

    node += index;
    return node;
}

static __inline__ void RefreshProxy(State *state)
{
    Proxy *proxy;
    Object *target;
    Part *part;
    Pool *old;
    Vec4 low;
    Vec4 high;
    int base;
    int alt;
    int flags;
    unsigned int pool;
    unsigned int bits;
    Vec4 *corner;

    proxy = &state->proxy;
    target = proxy->target;
    AddOffset(&low, &state->proxy.low, &target->position);
    AddOffset(&high, &state->proxy.high, &target->position);
    base = target->flags & 0x1420;
    part = target->type->parts + target->part;
    old = (Pool *)(proxy->pool * 0x68);
    old = (Pool *)((char *)D_001CF6F8 + (int)old);
    alt = base | 1;
    flags = base | 0x81;
    if (part->field_0C == 0)
        flags = alt;
    if (part->field_10 != 0)
        flags |= 0x100;
    if (part->field_14 != 0)
        flags |= 0x200;
    if (target->type->kind == 1)
        flags |= 0x800;
    if ((target->flags >> 3) & 1)
        flags |= 0x400;
    corner = &low;
    pool = proxy->next_pool;
    bits = flags | proxy->flags;
    if (state->proxy.id != 0xFFFF) {
        func_086E80(old, state->proxy.id);
        state->proxy.id = 0xFFFF;
    }
    proxy->pool = pool;
    func_086898(&D_001CF6F8[pool], proxy, corner, &high, bits);
}

void func_16F0C8(Object *object)
{
    State *state = object->state;
    Config *config = object->config;
    int moved;

    if (FindTarget(object, state, config).on) {
        func_16E838(object, object->mode, 5);
        return;
    }
    if (object->delay <= 0.0f) {
        func_16E838(object, object->mode, 2);
        return;
    }
    if (GetNode(config->path, state->node)->kind == 1) {
        func_16E838(object, object->mode, 4);
        return;
    }
    moved = Walk(object, config);
    RefreshProxy(state);
    if (moved != 1) {
        func_16E838(object, object->mode, 2);
        return;
    }
    if (func_0704F0(object) != 11)
        func_0703D8(object, 11, 0.25f, 0, 1, 0.0f);
}
