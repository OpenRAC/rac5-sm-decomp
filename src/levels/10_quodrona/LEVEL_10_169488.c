/* RAC5 role
 * Symbol: func_169488
 * Name: UpdateEliteSpawner
 * Kind: descriptive
 * Subsystem: Level object / Spawner
 * Confidence: high
 * Behavior: Per-frame update of an EliteSpawner. A timer counts down in
 *   modes 1 to 3: mode 1 raises the platform height until it switches to mode
 *   2, mode 2 waits, mode 3 lowers it and then returns to mode 0. The object
 *   is placed at its base position plus that height, its collision node is
 *   released and filed again in the pool chosen by its size, and the object
 *   matrix is copied to an attached matrix when there is one.
 * Evidence: The class callback table names EliteSpawner::update. func_169818
 *   receives the new mode, func_0823F0 returns the bounds of the node owner,
 *   and func_095BC8 and func_0955E0 remove and add a node by its handle. Which
 *   object owns the attached matrix is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x169488; one complete USA placement
 */

/* LEVEL_10.REL:0x169488 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Matrix {
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 position;
} Matrix;

typedef struct ModelEntry {
    char pad00[0xC];
    int option_0C;
    int option_10;
    int option_14;
    char pad18[0x1C];
} ModelEntry;

typedef struct Model {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x37];
    unsigned char mode;
} Model;

typedef struct Actor Actor;

typedef struct Proxy {
    unsigned short handle;
    char pad02;
    unsigned char pool;
    Actor *owner;
} Proxy;

typedef struct State {
    Proxy proxy;
    Matrix *attached;
    Vec3 base;
    float height;
    float rise;
    float fall;
} State;

struct Actor {
    Matrix matrix;
    Model *model;
    unsigned char model_index;
    unsigned char mode;
    char pad46[0x12];
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};

typedef struct Pool {
    char pad00[0x68];
} Pool;

extern Pool D_00238AF8[2];

extern void *memset(void *p, int c, unsigned int n);
extern void func_169818(Actor *actor, unsigned char mode);
extern int func_0823F0(Vec4 *low, Vec4 *high, Actor *actor);
extern void func_095BC8(Pool *pool, unsigned int handle);
extern void func_0955E0(Pool *pool, Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags);

static inline void Clear(Vec3 *v)
{
    memset(v, 0, sizeof(*v));
}

static inline void Add(Vec3 *out, const Vec3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void CopyMatrix(Matrix *out, const Matrix *in)
{
    out->front.x = in->front.x;
    out->front.y = in->front.y;
    out->front.z = in->front.z;
    out->front.w = in->front.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->position.x = in->position.x;
    out->position.y = in->position.y;
    out->position.z = in->position.z;
    out->position.w = in->position.w;
}

static inline unsigned int NodeFlags(Actor *actor)
{
    ModelEntry *entry = &actor->model->entries[actor->model_index];
    unsigned int base = actor->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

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

static inline int IsLarge(Vec4 *low, Vec4 *high)
{
    float dx = high->x - low->x;
    float dz = high->z - low->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static inline void Release(Pool *pool, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        func_095BC8(pool, *handle);
        *handle = 0xFFFF;
    }
}

static inline void Relink(Proxy *proxy, Vec4 *low, Vec4 *high, int large, unsigned int flags)
{
    Release(&D_00238AF8[proxy->pool], &proxy->handle);
    proxy->pool = large;
    func_0955E0(&D_00238AF8[large], proxy, low, high, flags);
}

static inline void Refresh(Proxy *proxy, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_0823F0(&low, &high, proxy->owner)) {
        Relink(proxy, &low, &high, IsLarge(&low, &high), flags);
    } else {
        Release(&D_00238AF8[proxy->pool], &proxy->handle);
    }
}

void func_169488(Actor *actor)
{
    State *state = actor->state;
    Vec3 position;

    switch (actor->mode) {
    case 0:
        break;
    case 1:
        actor->timer -= 1.0f;
        if (actor->timer <= 0.0f)
            func_169818(actor, 2);
        else
            state->height += state->rise;
        break;
    case 2:
        actor->timer -= 1.0f;
        if (actor->timer <= 0.0f)
            func_169818(actor, 3);
        break;
    case 3:
        actor->timer -= 1.0f;
        if (actor->timer <= 0.0f)
            func_169818(actor, 0);
        else
            state->height -= state->fall;
        break;
    }
    Clear(&position);
    position.y = state->height;
    Add(&position, &state->base);
    Copy((Vec3 *)&actor->matrix.position, &position);
    Refresh(&state->proxy, NodeFlags(actor) | 0x10);
    if (state->attached != 0)
        CopyMatrix(state->attached, &actor->matrix);
}
