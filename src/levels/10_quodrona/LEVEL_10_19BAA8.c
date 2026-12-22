/* RAC5 role
 * Symbol: func_19BAA8
 * Name: StepActorAlongViewPath
 * Kind: inferred
 * Subsystem: Scripted actors / Path movement
 * Confidence: medium
 * Behavior: Per-frame step of a scripted actor. When the player is inside
 *   the script volume it sets a flag on the linked object and switches the
 *   actor to state 6, and it does the same switch when the walk along the
 *   first path has ended. It advances the index on the second path when the
 *   actor passes the current point, eases a stored flat direction toward the
 *   direction of the current segment and makes it a unit vector, updates the
 *   view and files the collision node of the actor again.
 * Evidence: func_084D08 tests a point against a volume, func_1D3D58 is the
 *   path walk that returns 1 at the end, func_19BF68 updates the view record,
 *   and func_0823F0 with func_0958E0 insert the node in one of the pools at
 *   D_00238AF8. The class of the actor and the meaning of state 6 are not
 *   established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x19BAA8; one complete USA placement
 */

/* LEVEL_10.REL:0x19BAA8 */
typedef unsigned int u32;

typedef struct { float x, z; } Vec2;
typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;

typedef struct {
    char pad00[0x0C];
    int option_0C;
    int option_10;
    int option_14;
    char pad18[0x34 - 0x18];
} ModelEntry;

typedef struct {
    char pad00[0x04];
    ModelEntry *entries;
    char pad08[0x3F - 0x08];
    unsigned char mode;
} Model;

typedef struct Actor Actor;
typedef struct Node Node;

struct Node {
    Node *next;
    char pad04[0x0F - 0x04];
    unsigned char pool;
    Actor *owner;
    Node *prev;
};

typedef struct {
    char pad00[0x04];
    Vec4 *points;
    char pad08[0x14 - 0x08];
    unsigned short count;
} Path;

typedef struct {
    char pad00[0x64];
    u32 flags;
} Object;

typedef struct {
    Path *walk;
    Path *view;
    void *volume;
    Object *gate;
} Script;

typedef struct {
    char pad000[0x9C];
    char walk[0xA8 - 0x9C];
    Node node;
    char pad0C0[0xFC - 0xC0];
    u32 index;
    Vec2 direction;
    Vec2 speed;
} State;

struct Actor {
    char pad00[0x20];
    Vec4 forward;
    Vec4 position;
    Model *model;
    unsigned char entry;
    char pad45[0x54 - 0x45];
    Script *script;
    State *state;
    char pad5C[0x64 - 0x5C];
    u32 flags;
};

typedef struct {
    float stiffness;
    float damping;
    float limit;
} Spring;

typedef struct { char pad00[0x30]; Vec4 position; } Player;
typedef struct { char pad00[0x68]; } Pool;

extern float D_001F829C;
extern Spring D_0022E0E0;
extern Player D_0023E540;
extern char D_002117F8[];
extern Pool D_00238AF8[];

extern float sqrtf(float);
extern int func_084D08(const void *, const Vec4 *);
extern void func_19B4E0(Actor *, int);
extern int func_1D3D58(void *, Actor *, Path *, float, void *);
extern void func_19BF68(Actor *, int);
extern int func_0823F0(Vec3 *, Vec3 *, Actor *);
extern void func_0958E0(Pool *, Node *, Vec3 *, Vec3 *, u32);

static inline Vec4 *Position(Player *player)
{
    return &player->position;
}

static inline float DotFlat(const Vec2 *a, const Vec4 *b)
{
    return a->x * b->x + a->z * b->z;
}

static inline void SubFlat(Vec2 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static inline const int *MinRef(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static inline int MinInt(int a, int b)
{
    return *MinRef(&a, &b);
}

static inline void Approach(float *value, float target, float *speed, const Spring *spring)
{
    float stiffness = spring->stiffness;
    float damping = spring->damping;
    float limit = spring->limit;
    int steps = MinInt((int)(D_001F829C * 59.998802f), 2);
    int i;

    for (i = 0; i < steps; i++) {
        float next = (target - *value) * stiffness - *speed * damping;

        *speed = next;
        if (next > limit)
            *speed = limit;
        else if (next < -limit)
            *speed = -limit;
        *value += *speed;
    }
}

static inline void ApproachFlat(Vec2 *value, Vec2 *speed, const Vec2 *target, const Spring *spring)
{
    Approach(&value->x, target->x, &speed->x, spring);
    Approach(&value->z, target->z, &speed->z, spring);
}

static inline void NormalizeFlat(Vec2 *v)
{
    float d = v->x * v->x + v->z * v->z;
    float one = 1.0f;
    float length;

    if (d < 2.3841858e-07f)
        return;
    length = sqrtf(d);
    d = one / length;
    v->x = d * v->x;
    v->z = d * v->z;
}

static inline u32 NodeFlags(Actor *actor)
{
    ModelEntry *entry = &actor->model->entries[actor->entry];
    u32 base = actor->flags & 0x1420;
    u32 plain = base | 1;
    u32 flags = base | 0x81;

    if (entry->option_0C == 0)
        flags = plain;
    if (entry->option_10 != 0)
        flags |= 0x100;
    if (entry->option_14 != 0)
        flags |= 0x200;
    if (actor->model->mode == 1)
        flags |= 0x800;
    if ((actor->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static inline int IsLarge(Vec3 *low, Vec3 *high)
{
    float dx = high->x - low->x;
    float dz = high->z - low->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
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

static inline void Relink(Node *node, Vec3 *low, Vec3 *high, int large, u32 flags)
{
    Unlink(node);
    node->pool = large;
    func_0958E0(&D_00238AF8[large], node, low, high, flags);
}

static inline void Refresh(Node *node, u32 flags)
{
    Vec3 low;
    Vec3 high;

    if (func_0823F0(&low, &high, node->owner))
        Relink(node, &low, &high, IsLarge(&low, &high), flags);
    else
        Unlink(node);
}

void func_19BAA8(Actor *actor)
{
    Script *script = actor->script;
    State *state = actor->state;
    Vec2 delta;

    if (func_084D08(script->volume, Position(&D_0023E540))) {
        if (script->gate)
            script->gate->flags |= 0x200000;
        func_19B4E0(actor, 6);
    }
    if (func_1D3D58(state->walk, actor, script->walk, 10.0f, D_002117F8))
        func_19B4E0(actor, 6);
    SubFlat(&delta, &script->view->points[state->index], &actor->position);
    if (DotFlat(&delta, &actor->forward) <= 1.0f && state->index < (u32)(script->view->count - 1))
        state->index++;
    if (state->index) {
        SubFlat(&delta, &script->view->points[state->index], &script->view->points[state->index - 1]);
        ApproachFlat(&state->direction, &state->speed, &delta, &D_0022E0E0);
        NormalizeFlat(&state->direction);
    }
    func_19BF68(actor, 0);
    Refresh(&state->node, NodeFlags(actor) | 0x10);
}
