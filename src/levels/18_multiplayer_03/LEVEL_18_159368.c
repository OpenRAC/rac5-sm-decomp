/* RAC5 role
 * Symbol: func_159368
 * Name: ActivateMegaCannon
 * Kind: descriptive
 * Subsystem: Objects / MegaCannon
 * Confidence: high
 * Behavior: Prepares a mega cannon when it is activated. It turns the
 *   offsets of two part objects, a target object and three linked objects into
 *   pointers and returns 0 when one is missing. In game mode 2 both parts are
 *   removed and -1 is returned. Otherwise it clears the runtime block,
 *   registers the bounds of the cannon in the small or large collision pool,
 *   creates a sound handle, sets the start state 3 with no user and returns 1.
 * Evidence: It is the activate callback of the MegaCannon class. func_111BB8
 *   returns the game mode, func_075998 is called on both parts in mode 2,
 *   func_073F50 computes bounds and func_0857A0 adds the node to a pool of
 *   D_001DE778. The names of the two parts are not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x159368; one complete USA placement
 */

/* LEVEL_18.REL:0x159368 */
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
    Actor *links[3];
    int firstPart;
    int secondPart;
    Actor *target;
    unsigned char kind;
} Params;

typedef struct Node {
    unsigned short id;
    unsigned char kind;
    unsigned char pool;
    Actor *owner;
} Node;

typedef struct Runtime {
    char pad000[0x160];
    Node node;
    char pad168[0x188 - 0x168];
    signed char state;
    signed char user;
    char pad18A[0x194 - 0x18A];
    float scale;
    char pad198[4];
    int sound;
    char pad1A0[4];
    unsigned char b1A4;
    char pad1A5[0x1E8 - 0x1A5];
    unsigned char b1E8;
    char pad1E9[3];
    int w1EC;
    char pad1F0[0x10];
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
    char pad68[4];
    unsigned int w6C;
    char pad70[4];
    unsigned short h74;
};

typedef struct Pool {
    char pad00[0x68];
} Pool;

extern unsigned int D_001B5D24;
extern Pool D_001DE778[];

extern void *memset(void *p, int c, unsigned int n);
extern int func_111BB8(void);
extern void func_075998(int object);
extern unsigned int func_1140D8(unsigned int index);
extern int func_073F50(float *lo, float *hi, Actor *actor);
extern void func_0857A0(Pool *pool, Node *node, float *lo, float *hi, unsigned int flags);
extern int func_106CB8(unsigned int kind, int count);

static inline int ResolveOffset(int *slot)
{
    if (*slot == 0)
        return 0;
    *slot = D_001B5D24 + *slot;
    return 1;
}

static inline int ResolveActor(Actor **slot)
{
    Actor *actor;

    if (*slot == 0)
        return 0;
    actor = (Actor *)(D_001B5D24 + (unsigned int)*slot);
    if (actor->model == 0) {
        *slot = 0;
        return 0;
    }
    *slot = actor;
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

static inline void RegisterNode(Node *node, Actor *actor)
{
    float lo[4];
    float hi[4];
    ModelEntry *entry;
    unsigned int flags;

    node->owner = actor;
    node->kind = 2;
    node->id = 0xFFFF;
    entry = &actor->model->entries[actor->modelIndex];
    flags = (actor->flags & 0x1420) | 1;
    if (entry->solid != 0)
        flags |= 0x80;
    if (entry->mask1 != 0)
        flags |= 0x100;
    if (entry->mask2 != 0)
        flags |= 0x200;
    if (actor->model->mode == 1)
        flags |= 0x800;
    if ((actor->flags >> 3) & 1)
        flags |= 0x400;
    if (func_073F50(lo, hi, node->owner)) {
        int pool = IsLarge(lo, hi);

        node->pool = pool;
        func_0857A0(&D_001DE778[pool], node, lo, hi, flags);
    }
}

int func_159368(Actor *actor)
{
    Params *params = actor->params;
    Runtime *rt = actor->runtime;
    unsigned int i;

    if (!ResolveOffset(&params->firstPart))
        return 0;
    if (!ResolveOffset(&params->secondPart))
        return 0;
    if (func_111BB8() == 2) {
        func_075998(params->firstPart);
        func_075998(params->secondPart);
        return -1;
    }
    if (!ResolveActor(&params->target))
        return 0;
    for (i = 0; i < 3; i++) {
        if (!ResolveActor(&params->links[i]))
            return 0;
    }
    memset(rt, 0, sizeof(Runtime));
    actor->w6C = func_1140D8(params->kind);
    RegisterNode(&rt->node, actor);
    rt->scale = 1.0f;
    rt->sound = func_106CB8(0x39, 8);
    rt->state = 3;
    rt->user = -1;
    rt->b1A4 = 0;
    rt->b1E8 = 0;
    rt->w1EC = 0;
    actor->h74 = 0xFFFE;
    return 1;
}
