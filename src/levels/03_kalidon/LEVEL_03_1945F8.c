/* RAC5 role
 * Symbol: func_1945F8
 * Name: UpdateLvl3PlatformShrapnel
 * Kind: descriptive
 * Subsystem: Objects / Lvl3PlatformShrapnel
 * Confidence: high
 * Behavior: Moves one fragment of a broken platform with a fixed parameter
 *   record. While the fragment is still in state 1 it emits a particle trail
 *   at its position along its normalized velocity, unless it hardly moves. It
 *   then computes its bounds again and moves its node to the small or large
 *   collision pool, or takes the node out of its list when there are no
 *   bounds.
 * Evidence: It is the update callback of the Lvl3PlatformShrapnel class.
 *   func_1E06C0 is the shared fragment motion with the parameters D_0023DE48,
 *   func_0DFE18 emits the burst D_003B1E10 with an accumulator, func_081B70
 *   computes the bounds and func_0951A0 inserts the node into a pool of
 *   D_0024A578.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1945F8; one complete USA placement
 */

/* LEVEL_03.REL:0x1945F8 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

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

typedef struct Node {
    struct Node *next;
    char pad04[0xB];
    unsigned char pool;
    Actor *owner;
    struct Node *prev;
    Vec3 velocity;
    char pad24[0x18];
    float trail;
} Node;

struct Actor {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[4];
    Model *model;
    unsigned char modelIndex;
    char pad45[0x13];
    Node *node;
    char pad5C[8];
    unsigned int flags;
};

typedef struct Pool {
    char pad00[0x68];
} Pool;

typedef struct ShrapnelBurst ShrapnelBurst;

extern Pool D_0024A578[];
extern char D_0023DE48[];
extern ShrapnelBurst D_003B1E10;

extern float sqrtf(float x);
extern int func_1E06C0(void *object, void *state, const void *parameters, float scale);
extern void func_0DFE18(const Vec3 *position, const Vec3 *direction, const ShrapnelBurst *burst, float *accumulator);
extern int func_081B70(Vec4 *lo, Vec4 *hi, Actor *actor);
extern void func_0951A0(Pool *pool, Node *node, Vec4 *lo, Vec4 *hi, unsigned int flags);

static inline unsigned char Normalize(Vec3 *out, Vec3 *in)
{
    float len = in->x * in->x + in->y * in->y + in->z * in->z;
    float inv;

    if (len < 2.3841858e-07f)
        return 0;
    inv = 1.0f / sqrtf(len);
    out->x = inv * in->x;
    out->y = inv * in->y;
    out->z = inv * in->z;
    return 1;
}

static inline void Unlink(Node *node)
{
    if (node->prev != 0) {
        node->prev->next = node->next;
        if (node->next != 0)
            node->next->prev = node->prev;
        node->prev = 0;
    }
}

static inline int IsLarge(Vec4 *lo, Vec4 *hi)
{
    float dx = hi->x - lo->x;
    float dz = hi->z - lo->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static inline void Insert(Node *node, Vec4 *lo, Vec4 *hi, unsigned int flags, int pool)
{
    Unlink(node);
    node->pool = pool;
    func_0951A0(&D_0024A578[pool], node, lo, hi, flags);
}

static inline void Refresh(Actor *actor, Node *node)
{
    Vec4 lo;
    Vec4 hi;
    ModelEntry *entry = &actor->model->entries[actor->modelIndex];
    unsigned int flags = (actor->flags & 0x1420) | 1;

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
    if (func_081B70(&lo, &hi, node->owner))
        Insert(node, &lo, &hi, flags, IsLarge(&lo, &hi));
    else
        Unlink(node);
}

void func_1945F8(Actor *actor)
{
    Vec3 dir;
    Node *node = actor->node;

    func_1E06C0(actor, &node->velocity, D_0023DE48, 1.0f);
    if ((actor->flags & 7) == 1) {
        if (Normalize(&dir, &node->velocity))
            func_0DFE18(&actor->pos, &dir, &D_003B1E10, &node->trail);
        Refresh(actor, node);
    }
}
