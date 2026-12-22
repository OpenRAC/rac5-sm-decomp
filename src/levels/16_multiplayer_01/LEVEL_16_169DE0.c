/* RAC5 role
 * Symbol: func_169DE0
 * Name: ActivatePowerCellSpawner
 * Kind: descriptive
 * Subsystem: Objects / PowerCellSpawner
 * Confidence: high
 * Behavior: Activates a power cell spawner. It clears its counters and
 *   returns -1 while func_112E00 reports a value. It turns two stored actor
 *   references into pointers and returns 0 when one is empty or has no model.
 *   If the configuration asks for it, an effect record with scale 1.3 is
 *   written for each of the two player groups. The motion fields are cleared,
 *   the proxy is prepared and the bounds are registered in the near or far
 *   collision pool; 1 is returned.
 * Evidence: This is the activate callback of the class PowerCellSpawner.
 *   func_115308 yields the group numbers 0 and 1, func_159930 stores the
 *   object, position, scale and the predicate func_16A660, and func_085E58
 *   inserts the proxy into a pool of D_001DE3F8. The role of the first
 *   reference is not known here.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x169DE0; one complete USA placement
 */

/* LEVEL_16.REL:0x169DE0 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    unsigned char reserved_00[0xC];
    int solid;
    int mask1;
    int mask2;
    unsigned char reserved_18[0x1C];
} ModelPart;

typedef struct {
    unsigned char reserved_00[4];
    ModelPart *parts;
    unsigned char reserved_08[0x37];
    unsigned char type;
} Model;

typedef struct Actor Actor;

typedef struct {
    unsigned short handle;
    unsigned char kind;
    unsigned char pool;
    Actor *owner;
} Proxy;

typedef struct {
    int count;
    Proxy proxy;
    int timer;
    float speed[3];
    int busy;
} State;

typedef struct EffectRecordQueue EffectRecordQueue;

typedef struct {
    int first;
    EffectRecordQueue *queue;
    unsigned int slot;
    unsigned char spawn;
} Config;

struct Actor {
    unsigned char reserved_00[0x30];
    float position[4];
    Model *model;
    unsigned char part;
    unsigned char reserved_45[0xF];
    Config *config;
    State *state;
    unsigned char reserved_5C[8];
    unsigned int flags;
    unsigned char reserved_68[0xF];
    unsigned char distance;
};

typedef struct {
    unsigned char data[0x68];
} Pool;

typedef int (*EffectPredicate)(void *object, int player);

extern int D_001B48A4;
extern Pool D_001DE3F8[];

extern int func_112E00(void);
extern void func_115308(int *ids, unsigned int *count);
extern void func_159930(EffectRecordQueue *queue, unsigned int group, void *object, const float *position, float scale, unsigned int control, EffectPredicate callback, unsigned int slot);
extern int func_0748A0(Vec4 *first, Vec4 *second, Actor *actor);
extern void func_085E58(Pool *pool, Proxy *proxy, Vec4 *first, Vec4 *second, unsigned int flags);
extern int func_16A660(void *unused, int id);

static __inline__ int ResolveActor(int *slot)
{
    Actor *linked;

    if (*slot == 0)
        return 0;
    linked = (Actor *)(D_001B48A4 + *slot);
    if (linked->model == 0) {
        *slot = 0;
        return 0;
    }
    *slot = (int)linked;
    return 1;
}

static __inline__ int IsFar(Vec4 *first, Vec4 *second)
{
    float dx = second->x - first->x;
    float dz = second->z - first->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void InitProxy(Proxy *proxy, Actor *actor)
{
    proxy->kind = 2;
    proxy->owner = actor;
    proxy->handle = 0xFFFF;
}

static __inline__ void Register(Proxy *proxy, Actor *actor)
{
    Vec4 first;
    Vec4 second;
    ModelPart *part;
    unsigned int flags;

    part = &actor->model->parts[actor->part];
    flags = (actor->flags & 0x1420) | 1;
    if (part->solid)
        flags |= 0x80;
    if (part->mask1)
        flags |= 0x100;
    if (part->mask2)
        flags |= 0x200;
    if (actor->model->type == 1)
        flags |= 0x800;
    if ((actor->flags >> 3) & 1)
        flags |= 0x400;
    if (func_0748A0(&first, &second, proxy->owner)) {
        int far = IsFar(&first, &second);

        proxy->pool = far;
        func_085E58(&D_001DE3F8[far], proxy, &first, &second, flags);
    }
}

int func_169DE0(Actor *actor)
{
    Config *config = actor->config;
    State *state = actor->state;

    state->timer = 0;
    state->count = 0;
    state->busy = 0;
    if (func_112E00())
        return -1;
    if (!ResolveActor(&config->first))
        return 0;
    if (!ResolveActor((int *)&config->queue))
        return 0;
    if (config->spawn) {
        int ids[4];
        unsigned int count;
        unsigned int i;

        func_115308(ids, &count);
        for (i = 0; i < count; i++)
            func_159930(config->queue, ids[i], actor, actor->position, 1.3f, 0x4F, func_16A660, config->slot);
    }
    state->speed[0] = 0.0f;
    state->speed[1] = 0.0f;
    state->speed[2] = 0.0f;
    actor->distance = 0x20;
    InitProxy(&state->proxy, actor);
    Register(&state->proxy, actor);
    return 1;
}
