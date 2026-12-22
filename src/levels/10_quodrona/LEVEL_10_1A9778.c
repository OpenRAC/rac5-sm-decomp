/* RAC5 role
 * Symbol: func_1A9778
 * Name: UpdateCirclingState
 * Kind: descriptive
 * Subsystem: Enemies / Movement
 * Confidence: medium
 * Behavior: Per-frame update of an enemy that circles the hero. It turns
 *   toward the hero and, while its circling time lasts, sets its walk goal to
 *   a point on the ten-unit circle around the hero that lies one step to the
 *   left or right of the enemy, keeps the goal inside the allowed volume and
 *   walks there; then it moves its collision proxy with its owner and updates
 *   the walk animation. When the time is over or the walk step fails, it
 *   requests the state chosen by the state selector.
 * Evidence: func_019968 returns the hero block, the goal is the intersection
 *   of two circles built from the walk speed in D_0022F478, func_030D70 clamps
 *   the goal and func_0305C0 walks; func_1A93C0 chooses the next state passed
 *   to func_1A8E40. The meaning of state 0x11 is known only from func_1A93C0,
 *   which returns it for a new move goal.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1A9778; one complete USA placement
 */

/* LEVEL_10.REL:0x1A9778 */
typedef struct {
    float x, z;
} Vec2;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0xC];
    int option_0C;
    int option_10;
    int option_14;
    char pad18[0x1C];
} ModelEntry;

typedef struct {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x37];
    unsigned char kind;
} Model;

typedef struct Actor Actor;

typedef struct {
    unsigned short handle;
    char pad02;
    unsigned char pool;
    Actor *owner;
    Vec3 low;
    Vec3 high;
    unsigned char next_pool;
    char pad21;
    unsigned short flags;
} Proxy;

typedef struct {
    char pad00[4];
    Proxy proxy;
    char pad28[0x48];
    Vec2 heading;
    char pad78[4];
    unsigned char circling;
    unsigned char left;
} Brain;

typedef struct {
    Vec2 position;
    float turn;
    float turn_rate;
} Walker;

typedef struct {
    float stiffness;
    float damping;
    float limit;
    float turn[3];
    float speed;
} Tuning;

struct Actor {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Model *model;
    unsigned char model_index;
    char pad45[0xF];
    Walker *walker;
    Brain *brain;
    char pad5C[8];
    unsigned int flags;
};

typedef struct {
    char pad00[0x68];
} Pool;

extern Tuning D_0022F478;
extern Pool D_00238AF8[];

extern void *memset(void *out, int value, unsigned int size);
extern float sqrtf(float x);
extern Actor *func_003200(void);
extern float func_0134B0(Actor *actor, float *turn, float *turn_rate, float *tuning);
extern Vec4 *func_019968(void);
extern int func_0305C0(Walker *walker, Vec4 *position, Vec2 *heading, Tuning *tuning, unsigned int flags);
extern int func_030D70(Walker *walker, Vec4 *position, int flag);
extern void func_0955E0(Pool *pool, Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_095BC8(Pool *pool, unsigned int handle);
extern void func_1A8E40(Actor *actor, int state);
extern int func_1A9270(Actor *actor);
extern int func_1A93C0(Actor *actor);
extern void func_1AA218(Actor *actor);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float SetLength(Vec2 *v, float want)
{
    float scale = v->x * v->x + v->z * v->z;
    float length;

    if (scale < 2.384185791015625e-07f)
        return 0.0f;
    length = Sqrt(scale);
    scale = want / length;
    v->x = scale * v->x;
    v->z = scale * v->z;
    return length;
}

static __inline__ float Direction(Vec2 *out, Vec4 *from)
{
    Vec4 *to = func_019968();

    out->x = to->x - from->x;
    out->z = to->z - from->z;
    return SetLength(out, 1.0f);
}

static __inline__ void PointAlong(Vec2 *out, Vec4 *from, Vec2 *direction, float distance)
{
    out->x = from->x + direction->x * distance;
    out->z = from->z + direction->z * distance;
}

static __inline__ void AddScaled(Vec2 *out, Vec2 *direction, float distance)
{
    out->x += direction->x * distance;
    out->z += direction->z * distance;
}

static __inline__ float *Min(float *a, float *b)
{
    return *a < *b ? a : b;
}

static __inline__ void Clear(Vec2 *v)
{
    memset(v, 0, sizeof(*v));
}

static __inline__ float Dot(Vec2 *a, Vec4 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ void Add(Vec4 *out, const Vec3 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ unsigned int NodeFlags(Actor *actor)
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
    if (actor->model->kind == 1)
        flags |= 0x800;
    if ((actor->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static __inline__ void Release(Pool *pool, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        func_095BC8(pool, *handle);
        *handle = 0xFFFF;
    }
}

static __inline__ void Relink(Proxy *proxy, Vec4 *low, Vec4 *high, int next, unsigned int flags)
{
    Release(&D_00238AF8[proxy->pool], &proxy->handle);
    proxy->pool = next;
    func_0955E0(&D_00238AF8[next], proxy, low, high, flags);
}

static __inline__ void MoveProxy(Proxy *proxy)
{
    Actor *owner = proxy->owner;
    Vec4 low;
    Vec4 high;

    Add(&low, &proxy->low, &owner->position);
    Add(&high, &proxy->high, &owner->position);
    Relink(proxy, &low, &high, proxy->next_pool, NodeFlags(owner) | proxy->flags);
}

void func_1A9778(Actor *actor)
{
    Walker *walker = actor->walker;
    Brain *brain = actor->brain;
    Vec2 direction;
    Vec2 side;
    Vec2 turned;
    Vec2 across;
    Vec4 point;
    float distance;
    float radius;

    if (func_1A9270(actor)) {
        func_1A8E40(actor, 0x11);
        return;
    }
    if (brain->circling) {
        func_0134B0(actor, &walker->turn, &walker->turn_rate, D_0022F478.turn);
        distance = Direction(&direction, &actor->position);
        radius = (float)brain->circling * D_0022F478.speed;
        if (__builtin_fabsf(distance - 10.0f) >= radius) {
            PointAlong(&walker->position, func_019968(), &direction, -10.0f);
        } else {
            float cosine;
            float along;
            float one;
            float also;
            float *first;
            float *second;
            float half;
            int right;

            cosine = (distance * distance + 100.0f - radius * radius) / ((distance + distance) * 10.0f);
            along = cosine * 10.0f;
            PointAlong(&walker->position, func_019968(), &direction, -along);
            one = 1.0f;
            first = Min(&cosine, &one);
            also = 1.0f;
            second = Min(&cosine, &also);
            half = sqrtf(1.0f - *first * *second) * 10.0f;
            Clear(&across);
            across.x = -direction.z;
            across.z = direction.x;
            turned = across;
            side = turned;
            right = Dot(&side, &func_003200()->right) > 0.0f;
            if ((right && !brain->left) || (!right && brain->left))
                half = -half;
            AddScaled(&walker->position, &side, half);
        }
        point.x = walker->position.x;
        point.z = walker->position.z;
        point.y = 0.0f;
        point.w = 1.0f;
        func_030D70(walker, &point, 0);
        walker->position.x = point.x;
        walker->position.z = point.z;
        if (func_0305C0(walker, &actor->position, &brain->heading, &D_0022F478, 0) == 0) {
            brain->circling = 0;
            func_1A8E40(actor, func_1A93C0(actor));
            return;
        }
    } else {
        func_1A8E40(actor, func_1A93C0(actor));
        return;
    }
    MoveProxy(&brain->proxy);
    func_1AA218(actor);
}
