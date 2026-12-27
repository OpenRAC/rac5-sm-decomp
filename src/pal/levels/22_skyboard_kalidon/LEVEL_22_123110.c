/* RAC5 role
 * Symbol: func_123110
 * Name: SpawnShotEffects
 * Kind: inferred
 * Subsystem: Weapons / Effects
 * Confidence: medium
 * Behavior: Spawns the effects of a shot from one object toward another. It
 *   emits a burst of sparks and a burst of smoke a short distance in front of
 *   the first object, with sizes and colors from the row of its state and
 *   smaller counts when the owner test passes. When the row asks for it, it
 *   also creates one glow particle with a random start angle and a fade rate
 *   from its color.
 * Evidence: func_0D17B8 emits particles from an emitter record, func_088318
 *   is the particle allocator, and the row table is D_00179970 with a stride
 *   of 0x48. The caller LEVEL_01:0x14DD38 calls it when bit 0 of the owner
 *   flags is set. The names of the sizes and counts are inferred from their
 *   use.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x124380
 */

/* LEVEL_22.REL:0x124380 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef unsigned int u32;

typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;

typedef struct { char pad00[0xF8]; int kind; } Owner;

typedef struct {
    Owner *owner;
    char pad04[0x1C - 0x04];
    int row;
    char pad20[4];
    unsigned char owned;
} State;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    char pad40[0x58 - 0x40];
    State *state;
} Object;

typedef struct {
    float size_min;
    float size_max;
    char pad08[0x24 - 0x08];
    u32 color;
} Style;

typedef struct {
    Vec3 center;
    float radius_min;
    float radius_max;
    Vec3 axis;
    float spread;
    Style *style;
} Emitter;

typedef struct {
    char pad00[0x28];
    float spark_size;
    u32 spark_color;
    float smoke_size;
    u32 smoke_color;
    u32 glow_color;
    float glow_start;
    float glow_end;
    int glow;
} Row;

typedef struct {
    Vec3 position;
    Vec3 velocity;
    float size;
    float age;
    float rate;
    float life;
    float fade;
    float turn_cos;
    float turn_sin;
    float step_sin;
    float step_cos;
    float end_size;
    u32 color;
    float f44;
    float f48;
    int f4C;
} Particle;

extern Style D_00166560;
extern Style D_00166588;
extern int D_00166528;
extern int D_0016652C;
extern const Row D_00179970[];
extern Vec3 D_001752F8;

extern int rand(void);
extern float cosf(float);
extern float sqrtf(float);
extern int func_01FAD0(int, int, int);
extern void func_0D17B8(int, Emitter *, int, float, float);
extern Particle *func_088318(int *, int, int);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Length(const Vec3 *v)
{
    return Sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline void Sub(Vec3 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Add(Vec3 *out, const Vec4 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Scaled(Vec3 *out, const Vec3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static inline void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return (float)rand() * 4.656612873077393e-10f * range + low;
}

static inline void CosSin(float angle, float *c, float *s)
{
    float x = cosf(angle);
    float y = Sqrt(1.0f - x * x);

    if (angle < 0.0f)
        y = -y;
    *s = y;
    *c = x;
}

static inline void InitGlow(Particle *p, const Vec3 *position, const Vec3 *velocity, float size, float end_size, u32 color)
{

    Copy(&p->position, position);
    Copy(&p->velocity, velocity);
    p->size = size;
    p->age = 0.0f;
    p->rate = (5.0000996589660645f / STEP);
    p->life = (2.5000498294830322f / STEP);
    p->end_size = end_size;
    p->color = color;
    p->f44 = 0.0f;
    p->f48 = 0.0f;
    p->f4C = 0;
    p->fade = (float)(color >> 24) / p->life;
}

void func_123110(Object *object, Object *target)
{
    State *state = object->state;
    Emitter emitter;
    Vec3 direction;
    Vec3 offset;
    Vec3 center;
    float scale;
    int count;
    int emitted;
    Particle *particle;

    Sub(&direction, &target->position, &object->position);
    Scaled(&offset, &direction, 0.1f / Length(&direction));
    Add(&center, &object->position, &offset);
    direction.y += 0.5f;
    scale = 1.0f / Length(&direction);
    Copy(&emitter.center, &center);
    Scaled(&emitter.axis, &direction, scale);
    emitter.radius_min = 0.2f;
    emitter.radius_max = 1.0f;
    emitter.spread = 0.0f;
    D_00166560.size_max = D_00179970[state->row].spark_size;
    D_00166560.color = D_00179970[state->row].spark_color;
    emitter.style = &D_00166560;
    if (state->owned && func_01FAD0(2, 1, object->state->owner->kind))
        count = 12;
    else
        count = 20;
    func_0D17B8(D_00166528, &emitter, count, 0.0f, 0.0f);

    emitter.radius_min = 0.1f;
    emitter.spread = 0.0f;
    emitter.radius_max = 0.4f;
    D_00166588.size_max = D_00179970[state->row].smoke_size;
    D_00166588.color = D_00179970[state->row].smoke_color;
    emitter.style = &D_00166588;
    if (state->owned && func_01FAD0(2, 1, object->state->owner->kind))
        count = 5;
    else
        count = 7;
    func_0D17B8(D_00166528, &emitter, count, 0.0f, 0.0f);

    if (D_00179970[state->row].glow == 0)
        return;
    particle = func_088318(&emitted, D_0016652C, 1);
    if (particle == 0)
        return;
    Scaled(&offset, &direction, 0.25f);
    Add(&center, &object->position, &offset);
    InitGlow(particle, &center, &D_001752F8, D_00179970[state->row].glow_start * 1.33f, D_00179970[state->row].glow_end * 1.33f, D_00179970[state->row].glow_color);
    CosSin(RandomRange(-3.1415927410125732f, 3.1415927410125732f), &particle->turn_cos, &particle->turn_sin);
    CosSin((0.10000000894069672f * STEP), &particle->step_cos, &particle->step_sin);
}
