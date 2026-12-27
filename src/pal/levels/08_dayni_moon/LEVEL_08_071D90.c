/* RAC5 role
 * Symbol: func_071D90
 * Name: EmitRibbonSparks
 * Kind: descriptive
 * Subsystem: Effects / Ribbon
 * Confidence: high
 * Behavior: Throws sparks off a ribbon effect. For each recorded point it
 *   takes two random places between neighbouring points, moves them to a
 *   random spot on the rim of the ribbon and lets a spark fly on within a
 *   narrow cone around the direction of the ribbon. Two more sparks start just
 *   ahead of the source point.
 * Evidence: The byte at 0x206 is the number of recorded points and the byte
 *   at 0x204 the newest one, as in the caller of this function, which updates
 *   the ribbon first. func_0EFC18 adds one line particle; D_00288508 and
 *   D_0028850C are its two fade settings.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x071F18
 */

/* LEVEL_08.REL:0x071F18 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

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

typedef struct Basis {
    Vec4 side;
    Vec4 up;
    Vec4 forward;
    Vec4 origin;
} Basis;

typedef struct RibbonPoint {
    Vec3 position;
    Vec3 velocity;
    char pad_18[8];
    float width;
} RibbonPoint;

typedef struct Ribbon {
    RibbonPoint points[12];
    char pad_1B0[0xC];
    Vec3 source_velocity;
    char pad_1C8[0x3C];
    unsigned char newest;
    unsigned char first;
    unsigned char count;
} Ribbon;

typedef union Work {
    struct {
        Vec4 position;
        Vec4 velocity;
        Basis basis;
    } rim;
    struct {
        Vec4 velocity;
        Basis basis;
        Vec4 position;
    } tip;
} Work;

extern Vec3 D_00261B08;
extern const float D_00288508;
extern const float D_0028850C;

extern float cosf(float x);
extern int rand(void);
extern float sinf(float x);
extern float sqrtf(float x);
extern void func_0EFC18(int blend, const Vec4 *position, const Vec4 *velocity, float size, float growth, float life, float fade, float roll, float spin, unsigned int color, float alpha, int layer, int kind, float drag, int a, int b, int c, unsigned int tint);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float RandomUnit(void)
{
    return (float)rand() * 4.6566129e-10f;
}

static inline float RandomUpTo(float limit)
{
    return RandomUnit() * limit;
}

static inline float RandomRange(float low, float high)
{
    float width = high - low;

    return RandomUnit() * width + low;
}

static inline int Random(int count)
{
    int value = rand();

    return value % count;
}

static inline float Length(const Vec4 *v)
{
    return Sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.3841858e-07f)) {
        float scale = 1.0f / Sqrt(square);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static inline void Cross(Vec4 *d, const Vec3 *a, const Vec4 *b)
{
    float x = a->y * b->z - a->z * b->y;
    float y = a->z * b->x - a->x * b->z;
    float z = a->x * b->y - a->y * b->x;

    d->x = x;
    d->y = y;
    d->z = z;
}

static inline void Scale(Vec4 *d, const Vec3 *s, float scale)
{
    d->x = scale * s->x;
    d->y = scale * s->y;
    d->z = scale * s->z;
}

static inline void AddScaled(Vec4 *d, const Vec4 *s, float scale)
{
    d->x += s->x * scale;
    d->y += s->y * scale;
    d->z += s->z * scale;
}

static inline void AddScaledTo(Vec4 *d, const Vec3 *a, const Vec4 *b, float scale)
{
    d->x = a->x + b->x * scale;
    d->y = a->y + b->y * scale;
    d->z = a->z + b->z * scale;
}

static inline void Lerp(Vec4 *d, const Vec3 *a, const Vec3 *b, float t)
{
    d->x = (b->x - a->x) * t + a->x;
    d->y = (b->y - a->y) * t + a->y;
    d->z = (b->z - a->z) * t + a->z;
}

static inline int Wrap(int index, int size)
{
    return index % size;
}

static inline void SpawnSpark(const Vec4 *position, const Vec4 *velocity, unsigned int tint, float size, float growth, float life, float spin, float alpha)
{
    func_0EFC18(0, position, velocity, size, growth, life, 1.0f, 0.0f, spin, 0x70FFFFFF, alpha, 1, 0x26, 0.0f, 1, 0, 0, tint);
}

static inline void CompleteBasis(Basis *basis, const Vec3 *up)
{
    float w = 0.0f;

    Cross(&basis->side, up, &basis->forward);
    basis->side.w = w;
    Normalize(&basis->side);
    Cross(&basis->up, (Vec3 *)&basis->forward, &basis->side);
    basis->up.w = w;
}

void func_071D90(Ribbon *ribbon, const Vec3 *source)
{
    Work work;
    Vec4 *tip;
    float speed;
    float size;
    float growth;
    float spin;
    unsigned int i;
    unsigned int j;

    if (ribbon->count < 2)
        return;
    for (i = 0; i < ribbon->count * 2; i++) {
        float place = (float)rand() * 4.6566123e-10f * (float)(ribbon->count - 1);
        unsigned char step = place;
        float t = place - step;
        unsigned char from = Wrap(ribbon->newest + 12 - step, 12);
        RibbonPoint *a = &ribbon->points[from];
        RibbonPoint *b = &ribbon->points[Wrap(from + 11, 12)];
        Vec4 spread;
        float width;
        float angle;
        float cone;
        unsigned int tint;

        Lerp(&work.rim.position, &a->position, &b->position, t);
        work.rim.velocity.x = (b->velocity.x - a->velocity.x) * t + a->velocity.x;
        work.rim.velocity.y = (b->velocity.y - a->velocity.y) * t + a->velocity.y;
        work.rim.velocity.z = (b->velocity.z - a->velocity.z) * t + a->velocity.z;
        width = (b->width - a->width) * t + a->width;

        angle = RandomUpTo(6.2831855f);
        speed = Length(&work.rim.velocity);
        Scale(&work.rim.basis.forward, (Vec3 *)&work.rim.velocity, 1.0f / speed);
        CompleteBasis(&work.rim.basis, &D_00261B08);
        Scale(&spread, (Vec3 *)&work.rim.basis.up, sinf(angle));
        AddScaled(&spread, &work.rim.basis.side, cosf(angle));
        AddScaled(&work.rim.position, &spread, width);

        cone = RandomUpTo(0.52359879f);
        Scale(&work.rim.velocity, (Vec3 *)&work.rim.basis.forward, speed * cosf(cone));
        AddScaled(&work.rim.velocity, &spread, speed * sinf(cone));

        size = RandomRange(0.1f, 0.2f);
        tint = 0xFFFFFFFF;
        SpawnSpark(&work.rim.position, &work.rim.velocity, tint, size, (0.06666667f * STEP * STEP), (float)(Random(2) + 2), 0.0f, D_00288508);
    }

    Scale(&work.tip.velocity, &ribbon->source_velocity, 0.5f);
    speed = Length(&work.tip.velocity);
    Scale(&work.tip.basis.forward, (Vec3 *)&work.tip.velocity, 1.0f / speed);
    AddScaledTo(&work.tip.position, source, &work.tip.basis.forward, 0.1f);
    CompleteBasis(&work.tip.basis, &D_00261B08);
    size = 0.2f;
    growth = 0.0f;
    spin = 0.012f;
    tip = &work.tip.position;
    for (j = 0; j < 2; j++) {
        Vec4 spread;
        float angle;
        float cone;

        angle = RandomUpTo(6.2831855f);
        Scale(&spread, (Vec3 *)&work.tip.basis.up, sinf(angle));
        AddScaled(&spread, &work.tip.basis.side, cosf(angle));

        cone = RandomUpTo(0.52359879f);
        Scale(&work.tip.velocity, (Vec3 *)&work.tip.basis.forward, speed * cosf(cone));
        AddScaled(&work.tip.velocity, &spread, speed * sinf(cone));

        SpawnSpark(tip, &work.tip.velocity, 0xFFFFFFFF, size, growth, (float)(Random(2) + 2), spin, D_0028850C);
    }
}
