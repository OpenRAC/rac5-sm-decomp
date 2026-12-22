/* RAC5 role
 * Symbol: func_1886E8
 * Name: ActivateHutDoor
 * Kind: descriptive
 * Subsystem: Objects / HutDoor
 * Confidence: high
 * Behavior: Prepares a hut door when it is activated. It clears the runtime
 *   state and turns up to ten watched-object offsets into pointers, stopping
 *   at the first missing one, then resolves the partner, script and volume
 *   references. It returns 0 when the door has nothing to react to or no
 *   volume. Otherwise it places the door center from the style table,
 *   registers the bounds in the small or large collision pool and returns 1.
 * Evidence: It is the activate callback of the HutDoor class. The style
 *   index points into D_0021C2C0, whose heights the accepted body at 0x17C830
 *   uses for the same record, func_128D48 transforms the style offset by the
 *   object matrix, func_083F28 computes bounds and func_0970F8 inserts the
 *   node into a pool of D_00244FF8. The names of the three single references
 *   are not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1886E8; 6 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1886E8 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct ModelEntry {
    char pad00[0xC];
    int solid;
    int mask1;
    int mask2;
    char pad18[0x34 - 0x18];
} ModelEntry;

typedef struct Model {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x37];
    unsigned char mode;
} Model;

typedef struct Actor Actor;

typedef struct Params {
    Actor *watched[10];
    int volume;
    int script;
    Actor *partner;
    float range;
} Params;

typedef struct Node {
    unsigned short id;
    unsigned char kind;
    unsigned char pool;
    Actor *owner;
} Node;

typedef struct Runtime {
    Node node;
    Vec3 center;
    int w14;
    int w18;
    int w1C;
    unsigned char watchedCount;
    unsigned char style;
} Runtime;

struct Actor {
    char pad00[0x40];
    Model *model;
    unsigned char modelIndex;
    char pad45[0x54 - 0x45];
    Params *params;
    Runtime *runtime;
    char pad5C[8];
    unsigned int flags;
    char pad68[0x77 - 0x68];
    unsigned char alpha;
};

typedef struct Style {
    int w00;
    Vec3 offset;
    char pad10[0x10];
} Style;

typedef struct Pool {
    char pad00[0x68];
} Pool;

extern unsigned int D_0021B094;
extern Style D_0021C2C0[];
extern Pool D_00244FF8[];

extern float fabsf(float x);
extern void func_128D48(Vec3 *out, Actor *actor, Vec3 *offset);
extern int func_083F28(float *lo, float *hi, Actor *actor);
extern void func_0970F8(Pool *pool, Node *node, float *lo, float *hi, unsigned int flags);

static inline int ResolveOffset(int *slot)
{
    if (*slot == 0)
        return 0;
    *slot = D_0021B094 + *slot;
    return 1;
}

static inline int ResolveActor(Actor **slot)
{
    Actor *actor;

    if (*slot == 0)
        return 0;
    actor = (Actor *)(D_0021B094 + (unsigned int)*slot);
    if (actor->model == 0) {
        *slot = 0;
        return 0;
    }
    *slot = actor;
    return 1;
}

static inline unsigned char IsNearZero(float x)
{
    if (!(fabsf(x) <= 0.00001f))
        return 0;
    return 1;
}

static inline int IsLarge(float *lo, float *hi)
{
    float dx = hi[0] - lo[0];
    float dz = hi[2] - lo[2];

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static inline unsigned int NodeFlags(Actor *actor)
{
    ModelEntry *entry = &actor->model->entries[actor->modelIndex];
    unsigned int flags;

    flags = (actor->flags & 0x1420) | 1 | (entry->solid ? 0x80 : 0);
    if (entry->mask1 != 0)
        flags |= 0x100;
    if (entry->mask2 != 0)
        flags |= 0x200;
    if (actor->model->mode == 1)
        flags |= 0x800;
    if ((actor->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static inline void RegisterNode(Node *node, Actor *actor, unsigned int extra)
{
    float lo[4];
    float hi[4];
    unsigned int flags;

    node->owner = actor;
    node->kind = 2;
    node->id = 0xFFFF;
    flags = NodeFlags(actor) | extra;
    if (func_083F28(lo, hi, actor)) {
        int pool = IsLarge(lo, hi);

        node->pool = pool;
        func_0970F8(&D_00244FF8[pool], node, lo, hi, flags);
    }
}

int func_1886E8(Actor *actor)
{
    Runtime *rt = actor->runtime;
    Params *params = actor->params;
    Style *style;

    rt->w14 = 0;
    rt->w18 = 0;
    rt->w1C = 0;
    rt->watchedCount = 0;
    do {
        if (!ResolveActor(&params->watched[rt->watchedCount]))
            break;
        rt->watchedCount++;
    } while (rt->watchedCount < 10);
    ResolveActor(&params->partner);
    ResolveOffset(&params->script);
    if (rt->watchedCount == 0 && params->partner == 0 && IsNearZero(params->range))
        return 0;
    if (!ResolveOffset(&params->volume))
        return 0;
    if (rt->style == 11)
        rt->style = 0;
    actor->alpha = 0x40;
    style = &D_0021C2C0[rt->style];
    func_128D48(&rt->center, actor, &style->offset);
    RegisterNode(&rt->node, actor, 0x2000);
    return 1;
}
