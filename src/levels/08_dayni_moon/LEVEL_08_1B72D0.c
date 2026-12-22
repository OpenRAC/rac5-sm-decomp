/* RAC5 role
 * Symbol: func_1B72D0
 * Name: SpawnDriftParticle
 * Kind: inferred
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Creates one particle near a given position. The effect kind is
 *   taken at random from a table of three. The particle starts at the position
 *   plus a height offset and up to 1.5 units along a random upward direction;
 *   it gets a speed, a spin and a fade rate from random ranges and a random
 *   orthonormal orientation. When the effect record is missing or no particle
 *   is free it does nothing.
 * Evidence: func_0844E0 creates the particle from an effect record; the
 *   record id 0x458FD8EF is searched in the library of D_0024FC50; the ranges
 *   come from D_002704E0. The reading of the ranges as speed, spin and
 *   duration is inferred from the arithmetic only.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1B72D0; one complete USA placement
 */

/* LEVEL_08.REL:0x1B72D0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x24];
    int id;
    char pad_28[0x1C];
} Record;

typedef struct {
    char pad_00[0x34];
    Record *records;
    unsigned int count;
} Library;

typedef struct {
    Vec3 velocity;
    float fade_rate;
    Vec3 axis;
    float spin;
} ParticleData;

typedef struct {
    Vec3 right;
    float pad_0C;
    Vec3 up;
    float pad_1C;
    Vec3 forward;
    float pad_2C;
    Vec3 position;
    char pad_3C[0x1C];
    ParticleData *data;
    char pad_5C[0x14];
    float alpha;
} Particle;

typedef struct {
    float min;
    float max;
} Range;

typedef struct {
    Range speed;
    Range spin;
    Range duration;
} Settings;

extern int D_002704B8[];
extern const float D_002704C8;
extern Settings D_002704E0;
extern Library *D_0024FC50;
extern Vec3 D_00261B08;
extern Vec3 D_00261B18;

extern int rand(void);
extern float sqrtf(float x);
extern float cosf(float x);
extern Particle *func_0844E0(Record *record, int kind, int a, int b);

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

static __inline__ float RandomFloat(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    float span = high - low;

    return low + span * RandomFloat();
}

static __inline__ Record *FindRecord(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_0024FC50->count; i++) {
        if (D_0024FC50->records[i].id == id) {
            return &D_0024FC50->records[i];
        }
    }
    return 0;
}

static __inline__ void Copy(Vec3 *to, const Vec3 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

static __inline__ void AddScaled(Vec3 *to, const Vec3 *step, float scale)
{
    to->x = to->x + step->x * scale;
    to->y = to->y + step->y * scale;
    to->z = to->z + step->z * scale;
}

static __inline__ void Scale(Vec3 *v, float scale)
{
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void NormalizedCross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    float squared;

    Cross(out, a, b);
    squared = LengthSquared(out);
    if (!(squared < 2.384185791015625e-07f)) {
        float scale = 1.0f / Sqrt(squared);

        Scale(out, scale);
    }
}

static __inline__ float SineFromCosine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static __inline__ void RandomDirection(Vec3 *v)
{
    float angle;
    float cosine;
    float sine;
    float radius;

    v->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * (6.2831855f * 4.656612873077393e-10f) - 3.1415927f;
    cosine = cosf(angle);
    sine = SineFromCosine(angle, cosine);
    radius = Sqrt(1.0f - v->z * v->z);
    v->x = cosine * radius;
    v->y = sine * radius;
}

static __inline__ void RandomUpwardDirection(Vec3 *v)
{
    float height;
    float radius;
    float angle;
    float cosine;
    float sine;

    height = RandomRange(0.0f, 1.0f);
    v->y = height;
    radius = sqrtf(1.0f - height * height);
    angle = RandomRange(-3.1415927f, 3.1415927f);
    cosine = cosf(angle);
    sine = SineFromCosine(angle, cosine);
    v->x = radius * cosine;
    v->z = radius * sine;
}

void func_1B72D0(const Vec3 *position)
{
    int kind = D_002704B8[RandomInt(3)];
    Record *record = FindRecord(0x458FD8EF);
    Particle *particle;

    if (record == 0) {
        particle = 0;
    } else {
        particle = func_0844E0(record, kind, 0, 0xFF);
    }
    if (particle != 0) {
        ParticleData *data = particle->data;
        Settings *settings;
        float squared;
        float scale;

        particle->alpha = 1.0f;
        RandomUpwardDirection(&data->velocity);
        Copy(&particle->position, position);
        particle->position.y += D_002704C8;
        AddScaled(&particle->position, &data->velocity, RandomRange(0.0f, 1.5f));
        if (data->velocity.y < 0.95f) {
            NormalizedCross(&data->axis, &D_00261B08, &data->velocity);
        } else {
            NormalizedCross(&data->axis, &D_00261B18, &data->velocity);
        }
        settings = &D_002704E0;
        data->spin = RandomRange(settings->spin.min, settings->spin.max);
        Scale(&data->velocity, RandomRange(settings->speed.min, settings->speed.max));
        data->fade_rate = 1.0f / (RandomRange(settings->duration.min, settings->duration.max) * 30.0f);
        RandomDirection(&particle->forward);
        do {
            RandomDirection(&particle->up);
            Cross(&particle->right, &particle->up, &particle->forward);
            squared = LengthSquared(&particle->right);
        } while (squared < 0.010000001f);
        scale = 1.0f / Sqrt(squared);
        Scale(&particle->right, scale);
        Cross(&particle->up, &particle->forward, &particle->right);
    }
}
