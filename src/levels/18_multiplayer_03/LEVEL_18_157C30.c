/* RAC5 role
 * Symbol: func_157C30
 * Name: ActivateLevelMP03Switcher
 * Kind: descriptive
 * Subsystem: Objects / LevelMP03Switcher
 * Confidence: high
 * Behavior: Prepares a switcher of the third multiplayer map. It returns -1
 *   when the game mode is not 0 and 0 when its partner object is missing.
 *   Otherwise it turns the partner offset into a pointer, clears the runtime
 *   state with no user, stores the facing axis, registers the bounds in the
 *   small or large collision pool, claims a network slot of kind 6, copies two
 *   values from the model data and returns 1. In cooperative play it also
 *   applies the first setting.
 * Evidence: It is the activate callback of the LevelMP03Switcher class.
 *   func_111BB8 returns the game mode, func_073F50 and func_0857A0 compute and
 *   register the bounds, func_11CB08 claims a slot and func_11CA18 sets its two
 *   values. func_111BF0 is true in cooperative play: it tests the word that
 *   func_016EC0 copies from 0x188 of the level globals, which is 0 when the
 *   match is not competitive. The meaning of func_158B60 is only inferred.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x157C30; one complete USA placement
 */

/* LEVEL_18.REL:0x157C30 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct ModelData {
    char pad000[0x478];
    float phase;
    char pad47C[4];
    float speed;
} ModelData;

typedef struct ModelFile {
    char pad00[0xC];
    ModelData *data;
} ModelFile;

typedef struct ModelEntry {
    char pad00[4];
    ModelFile *file;
    char pad08[4];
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
    Actor *partner;
} Params;

typedef struct Node {
    unsigned short id;
    unsigned char kind;
    unsigned char pool;
    Actor *owner;
} Node;

typedef struct Runtime {
    int pending;
    int latched;
    Node node;
    float w10;
    float w14;
    float w18;
    char pad1C[8];
    Vec3 axis;
    int slot;
    float phase;
    float speed;
    float amount;
    unsigned char user;
    char pad41;
    unsigned char b42;
    unsigned char b43;
} Runtime;

struct Actor {
    char pad00[0x20];
    Vec3 axis;
    char pad2C[0x14];
    Model *model;
    unsigned char modelIndex;
    char pad45[0x54 - 0x45];
    Params *params;
    Runtime *runtime;
    char pad5C[8];
    unsigned int flags;
};

typedef struct Pool {
    char pad00[0x68];
} Pool;

extern unsigned int D_001B5D24;
extern Pool D_001DE778[];

extern int func_111BB8(void);
extern unsigned int func_111BF0(void);
extern int func_073F50(float *lo, float *hi, Actor *actor);
extern void func_0857A0(Pool *pool, Node *node, float *lo, float *hi, unsigned int flags);
extern int func_11CB08(unsigned int color, unsigned int kind);
extern void func_11CA18(float a, float b, int slot);
extern void func_158B60(Actor *actor, int on);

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

static inline void Copy(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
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
    if (func_073F50(lo, hi, node->owner)) {
        int pool = IsLarge(lo, hi);

        node->pool = pool;
        func_0857A0(&D_001DE778[pool], node, lo, hi, flags);
    }
}

int func_157C30(Actor *actor)
{
    Runtime *rt;

    if (func_111BB8())
        return -1;
    if (!ResolveActor(&actor->params->partner))
        return 0;
    rt = actor->runtime;
    rt->amount = 0.0f;
    rt->user = 0xFF;
    rt->b42 = 0;
    rt->b43 = 0;
    rt->latched = 0;
    rt->pending = 0;
    rt->w18 = rt->w14 = rt->w10 = rt->amount;
    Copy(&rt->axis, &actor->axis);
    RegisterNode(&rt->node, actor, 0x10);
    rt->slot = func_11CB08(0xFFFFFFFF, 6);
    func_11CA18(2002.0f, 2.0f, rt->slot);
    rt->speed = actor->model->entries[actor->modelIndex].file->data->speed;
    rt->phase = actor->model->entries[actor->modelIndex].file->data->phase;
    actor->flags |= 0x20;
    if (func_111BF0())
        func_158B60(actor, 1);
    return 1;
}
