/* RAC5 role
 * Symbol: func_1BDD48
 * Name: UpdateRazorback
 * Kind: descriptive
 * Subsystem: Enemies / Razorback
 * Confidence: high
 * Behavior: Per-frame update of the Razorback enemy. Counts up the state
 *   timer, turns the head offset back to zero in every state except the aiming
 *   one, and then runs one of 23 states: waiting for its leader or area,
 *   walking a waypoint path, guarding, falling to a landing point, chasing the
 *   hero, backing away, aiming the head at the hero, and dying. Most states
 *   end by asking func_1BEE60 for another state, often the one chosen by
 *   func_1BF9A8.
 * Evidence: The body is the update callback of the class named Razorback.
 *   func_01AC80 and func_01ACB0 give the hero position, func_031C28 walks a
 *   waypoint list, func_1BF9A8 classifies the distance and facing to the hero,
 *   and func_09BF28 and func_09B940 move the bounds in the pools at
 *   D_00246BF8. The meaning of some state numbers is inferred from the calls
 *   only.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x1BF220
 */

/* LEVEL_02.REL:0x1BF220 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y;
} Vec2;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float stiffness;
    float damping;
    float limit;
} Spring;

typedef struct {
    Spring speed;
    Spring turn;
    float target;
    float reserved[5];
} Tuning;

typedef struct {
    char pad00[4];
    Vec4 *points;
} Path;

typedef struct {
    char pad00[0x18];
    unsigned char flags;
    unsigned char kind;
    char pad1A[2];
} Node;

typedef struct {
    char pad00[0x58];
    Node *nodes;
} Route;

typedef struct {
    char pad00[0xC];
    int option0C;
    int option10;
    int option14;
    char pad18[0x1C];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
    char pad08[0x37];
    unsigned char kind;
} Model;

struct Moby;

typedef struct {
    float x;
    float z;
    float turnX;
    float turnZ;
    char pad10[0x20];
    Path *path;
    Route *route;
    int group;
    Moby *leader;
    void *area;
} Walk;

typedef struct {
    unsigned short handle;
    char pad02;
    unsigned char active_pool;
    Moby *owner;
    Vec3 low;
    Vec3 high;
    unsigned char pool;
    char pad21;
    unsigned short extra_flags;
} Bounds;

typedef struct {
    char pad00[0x44];
    Bounds bounds;
    Vec4 target;
    Vec3 velocity;
    char pad84[4];
    unsigned int timer;
    float aim;
    unsigned char node;
    unsigned char placed;
} Data;

struct Moby {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec3 position;
    float pad3C;
    Model *model;
    unsigned char part;
    unsigned char state;
    unsigned char previous;
    char pad47[0xD];
    Walk *walk;
    Data *data;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};

typedef struct {
    char pad00[0x68];
} Pool;

extern "C" {
extern float D_002227C0;
extern int D_00224318;
extern Spring D_0023E608;
extern Tuning D_0023E648;
extern Tuning D_0023E678;
extern Pool D_00246BF8[];

extern int rand(void);
extern float sqrtf(float x);
extern float acosf(float x);
extern float func_0136F0(Moby *moby, float *x, float *z, Spring *spring);
extern void func_013860(Moby *moby, float *x, float *z, Vec4 *target, Spring *spring);
extern int func_014AA0(Vec3 *position, float *height, int mode, float reach);
extern void func_01AC80(Vec4 *out);
extern Vec3 *func_01ACB0(void);
extern int func_030820(float amount, Walk *walk, Moby *moby, Tuning *tuning, unsigned int flags);
extern int func_030EF8(Walk *walk, Moby *moby, Tuning *tuning, Vec3 *direction, int flags);
extern int func_031C28(Walk *walk, Moby *moby, Tuning *tuning, Path *path, unsigned char *placed, int flags);
extern void func_07A860(Moby *moby, int amount);
extern int func_0833A0(Moby *moby, int blend);
extern void func_09B940(Pool *pool, Bounds *bounds, Vec3 *low, Vec3 *high, unsigned int flags);
extern void func_09BF28(Pool *pool, unsigned int index);
extern void func_1BEE60(Moby *moby, int from, int to);
extern void func_1BF658(Moby *moby);
extern void func_1BF908(Moby *moby);
extern int func_1BF9A8(Moby *moby);
extern void func_1C0038(Moby *moby);
extern int func_1C0DD0(Moby *moby);
extern void func_1BDD48(Moby *moby);
}

static inline void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void Accumulate(Vec3 *v, const Vec3 *amount)
{
    v->x += amount->x;
    v->y += amount->y;
    v->z += amount->z;
}

static inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Negate(Vec3 *out, const Vec3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static inline const float *Min(const float *a, const float *b)
{
    if (*a < *b)
        return a;
    return b;
}

static inline const float *Max(const float *a, const float *b)
{
    if (*b < *a)
        return a;
    return b;
}

static inline const float *Clamp(const float *value, const float *low, const float *high)
{
    if (*value < *low)
        return low;
    if (*high < *value)
        return high;
    return value;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Release(Pool *pool, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        func_09BF28(pool, *handle);
        *handle = 0xFFFF;
    }
}

static inline unsigned int GetFlags(Moby *moby)
{
    Part *part = &moby->model->parts[moby->part];
    unsigned int base = moby->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

    if (part->option0C == 0)
        flags = plain;
    if (part->option10 != 0)
        flags |= 0x100;
    if (part->option14 != 0)
        flags |= 0x200;
    if (moby->model->kind == 1)
        flags |= 0x800;
    if ((moby->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static inline void Insert(Bounds *bounds, unsigned int pool, Vec3 *low, Vec3 *high, unsigned int flags)
{
    Release(&D_00246BF8[bounds->active_pool], &bounds->handle);
    bounds->active_pool = pool;
    func_09B940(&D_00246BF8[pool], bounds, low, high, flags);
}

static inline void UpdateBounds(Bounds *bounds)
{
    Moby *owner = bounds->owner;
    Vec3 low;
    Vec3 high;

    Add(&low, &bounds->low, &owner->position);
    Add(&high, &bounds->high, &owner->position);
    Insert(bounds, bounds->pool, &low, &high, GetFlags(owner) | bounds->extra_flags);
}

static inline void SetState(Moby *moby, int state)
{
    func_1BEE60(moby, moby->state, state);
}

static inline void NormalizeOr(Vec2 *v, const Vec4 *fallback)
{
    float square = v->x * v->x + v->y * v->y;

    if (square < 2.384185791015625e-07f) {
        v->x = fallback->x;
        v->y = fallback->z;
    } else {
        float scale;

        scale = 1.0f / Sqrt(square);
        v->x = scale * v->x;
        v->y = scale * v->y;
    }
}

static inline float SetLength(Vec2 *v, float size)
{
    float scale;
    float length;

    scale = v->x * v->x + v->y * v->y;
    if (scale < 2.384185791015625e-07f)
        return 0.0f;
    length = sqrtf(scale);
    scale = size / length;
    v->x = scale * v->x;
    v->y = scale * v->y;
    return length;
}

static inline float DotFlat(const Vec4 *a, const Vec2 *b)
{
    return a->x * b->x + a->z * b->y;
}

static inline float CrossFlat(const Vec4 *a, const Vec2 *b)
{
    return a->z * b->x - a->x * b->y;
}

static inline void ToHero(Vec2 *out, Moby *moby)
{
    Vec3 *hero = func_01ACB0();

    out->x = hero->x - moby->position.x;
    out->y = hero->z - moby->position.z;
}

#define AIM_STEP (0.20943953f * STEP)

static inline void Relax(Data *data)
{
    if (data->aim > 0.0f) {
        data->aim -= AIM_STEP;
        if (data->aim < 0.0f)
            data->aim = 0.0f;
    } else if (data->aim < 0.0f) {
        data->aim += AIM_STEP;
        if (data->aim > 0.0f)
            data->aim = 0.0f;
    }
}

static inline bool IsLeaping(Moby *moby)
{
    return moby->state == 3;
}

void func_1BDD48(Moby *moby)
{
    Walk *walk = moby->walk;
    Data *data = moby->data;

    moby->timer += 1.0f;
    if (moby->state != 18)
        Relax(data);
    switch (moby->state) {
    case 1:
        if (func_1C0DD0(moby))
            SetState(moby, 9);
        break;
    case 3:
        if (IsLeaping(walk->leader))
            SetState(moby, 9);
        break;
    case 4:
        if (func_031C28(walk, moby, &D_0023E648, walk->path, &data->placed, 0x40))
            SetState(moby, func_1BF9A8(moby));
        UpdateBounds(&data->bounds);
        break;
    case 5:
        if (func_1C0DD0(moby)) {
            SetState(moby, 11);
            break;
        }
        if (walk->route) {
            Node *node = &walk->route->nodes[data->node];

            if (node->kind == 1) {
                SetState(moby, 8);
                break;
            }
        }
        if (--data->timer == 0) {
            if (rand() >> 30)
                SetState(moby, 7);
            else
                SetState(moby, 6);
        }
        break;
    case 6:
        if (func_1C0DD0(moby))
            SetState(moby, 11);
        else if (func_0833A0(moby, 0))
            SetState(moby, 5);
        break;
    case 7:
        func_1BF658(moby);
        break;
    case 8:
        func_1BF908(moby);
        break;
    case 9:
        Accumulate(&moby->position, &data->velocity);
        if (moby->position.y <= walk->path->points[1].y) {
            Copy(&moby->position, (Vec3 *)&walk->path->points[1]);
            func_014AA0(&moby->position, 0, 1, 0.2f);
            SetState(moby, 10);
        } else {
            data->velocity.y += -(1.0f / 25.0f);
        }
        UpdateBounds(&data->bounds);
        break;
    case 11:
        if (func_0136F0(moby, &walk->turnX, &walk->turnZ, &D_0023E648.turn) >= 0.9f)
            SetState(moby, 12);
        break;
    case 10:
    case 12:
    case 16:
        if (func_0833A0(moby, 0))
            SetState(moby, func_1BF9A8(moby));
        break;
    case 13:
    case 19: {
        Vec4 hero;

        func_01AC80(&hero);
        walk->x = hero.x;
        walk->z = hero.z;
        func_030820(D_002227C0, walk, moby, &D_0023E648, 0);
        UpdateBounds(&data->bounds);
        SetState(moby, func_1BF9A8(moby));
        break;
    }
    case 14:
        func_1C0038(moby);
        break;
    case 15:
        if (func_0833A0(moby, 0))
            SetState(moby, 16);
        break;
    case 17: {
        Vec3 back;

        func_0136F0(moby, &walk->turnX, &walk->turnZ, &D_0023E678.turn);
        Negate(&back, (Vec3 *)&moby->forward);
        func_030EF8(walk, moby, &D_0023E678, &back, 0);
        UpdateBounds(&data->bounds);
        if (++data->timer >= 37)
            SetState(moby, func_1BF9A8(moby));
        break;
    }
    case 18: {
        Vec2 direction;
        float dot;
        float low;
        float high;
        float angle;
        float aim;

        ToHero(&direction, moby);
        NormalizeOr(&direction, &moby->forward);
        dot = DotFlat(&moby->forward, &direction);
        low = -1.0f;
        high = 1.0f;
        angle = acosf(*Clamp(&dot, &low, &high));
        if (angle > 1.5707964f)
            angle = 1.5707964f;
        if (CrossFlat(&moby->forward, &direction) < 0.0f)
            angle = -angle;
        aim = data->aim;
        if (aim < angle) {
            float next = aim + AIM_STEP;

            data->aim = *Min(&next, &angle);
        } else if (aim > angle) {
            float next = aim - AIM_STEP;

            data->aim = *Max(&next, &angle);
        }
        if (func_0833A0(moby, 0))
            SetState(moby, 17);
        break;
    }
    case 20:
        func_013860(moby, &walk->turnX, &walk->turnZ, &data->target, &D_0023E608);
        if (func_0833A0(moby, 0)) {
            Vec2 direction;
            float length;
            float dot;

            ToHero(&direction, moby);
            length = SetLength(&direction, 1.0f);
            dot = direction.x * moby->forward.x + direction.y * moby->forward.z;
            if (length <= 2.0f && dot >= 0.7f)
                SetState(moby, 18);
            else
                SetState(moby, func_1BF9A8(moby));
        }
        break;
    case 21:
        if (func_0833A0(moby, 0)) {
            if ((moby->previous == 1 && func_1C0DD0(moby)) || (moby->previous == 3 && IsLeaping(walk->leader)))
                SetState(moby, 9);
            else
                SetState(moby, moby->previous);
        }
        break;
    case 22:
        func_013860(moby, &walk->turnX, &walk->turnZ, &data->target, &D_0023E608);
        if (func_0833A0(moby, 0))
            SetState(moby, 24);
        break;
    case 23:
        if (func_0833A0(moby, 0))
            SetState(moby, 24);
        break;
    case 24:
        func_07A860(moby, D_00224318);
        break;
    }
}
