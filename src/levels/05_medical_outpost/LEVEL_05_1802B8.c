/* RAC5 role
 * Symbol: func_1802B8
 * Name: PickWanderTarget
 * Kind: descriptive
 * Subsystem: Movement / Wandering
 * Confidence: high
 * Behavior: Chooses a new target position for the object. With a goal volume
 *   it takes the point returned by func_082848 and, when that point is far,
 *   replaces it by a point at a random distance up to the configured range on
 *   the way there. Without a goal it uses the object's position plus a random
 *   unit vector. The state's second vector is reset to D_00206D78.
 * Evidence: rand, cosf and sqrtf build a uniform direction, and the length
 *   test compares the distance with the square of the range at 0x18 of the
 *   configuration. The object position is at 0x30 and the target at 0x18 of
 *   the state. The use of the second vector is unknown.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1802B8; one complete USA placement
 */

/* LEVEL_05.REL:0x1802B8 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Config {
    char pad_00[0x14];
    int goal;
    float range;
} Config;

typedef struct State {
    char pad_00[0x18];
    Vec3 target;
    Vec3 up;
} State;

typedef struct Obj {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[0x18];
    Config *config;
    State *state;
} Obj;

extern Vec3 D_00206D78;
extern int rand(void);
extern float sqrtf(float x);
extern float cosf(float x);
extern void func_082848(int goal, Vec3 *out);

static __inline__ void Copy3(Vec3 *out, const Vec3 *src)
{
    out->x = src->x;
    out->y = src->y;
    out->z = src->z;
}

static __inline__ void Add3(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub3(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScale3(Vec3 *out, const Vec3 *a, const Vec3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ float Length3(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ float RandRange(float lo, float hi)
{
    float span = hi - lo;

    return span * ((float)rand() * 4.656612873077393e-10f) + lo;
}

static __inline__ void RandUnitSphere(Vec3 *out)
{
    float rest;
    float phi;
    float c;
    float s;
    float t;

    out->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    phi = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
    c = cosf(phi);
    rest = 1.0f - c * c;
    s = sqrtf(rest);
    if (phi < 0.0f)
        s = -s;
    rest = 1.0f - out->z * out->z;
    t = sqrtf(rest);
    out->x = c * t;
    out->y = s * t;
}

void func_1802B8(Obj *o)
{
    Config *cfg = o->config;
    State *st = o->state;
    Vec3 goal;
    Vec3 delta;
    float len;

    if (cfg->goal) {
        func_082848(cfg->goal, &goal);
        Sub3(&delta, &goal, &o->pos);
        len = Length3(&delta);
        if (len > cfg->range * cfg->range)
            AddScale3(&goal, &o->pos, &delta, RandRange(0.0f, cfg->range) / len);
        Copy3(&st->target, &goal);
    } else {
        RandUnitSphere(&st->target);
        Add3(&st->target, &o->pos, &st->target);
    }
    Copy3(&st->up, &D_00206D78);
}
