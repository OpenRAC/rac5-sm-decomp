/* RAC5 role
 * Symbol: func_144860
 * Name: EmitSphereBurst
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Emits a requested number of particles around a point, in as many
 *   blocks as the particle engine grants. Each particle is filled from the
 *   settings, gets a random direction whose height lies in a band clamped to
 *   -1 and 1, and is placed on that direction at a random radius. When a
 *   jitter is set, the direction is disturbed and made unit length again. The
 *   velocity keeps its length and takes the direction.
 * Evidence: func_088318 is the engine's emit function and returns a block
 *   with its count, and func_144120 fills one particle from random ranges. The
 *   accepted caller LEVEL_22:0x110C60 starts 120 particles with radius 0 to 3,
 *   full height spread and jitter 0.2.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x144860; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x144860 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct ParticleSettings ParticleSettings;

typedef struct {
    Vec3 position;
    float radius_low;
    float radius_high;
    float height;
    float height_spread;
    float jitter;
    ParticleSettings *settings;
} Burst;

typedef struct {
    Vec3 position;
    Vec3 velocity;
    char pad18[0x28];
} Particle;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern Particle *func_088318(int *granted, int stream, int count);
extern void func_144120(Particle *particle, ParticleSettings *settings);

static __inline__ float Random(void)
{
    return rand() * 4.6566129e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * (rand() * 4.6566129e-10f);
}

static __inline__ float RandomSpread(float spread)
{
    return RandomRange(-spread, spread);
}

static __inline__ const float *Pick(const float *value, const float *low, const float *high)
{
    return *value < *low ? low : (*high < *value ? high : value);
}

static __inline__ float Clamp(const float *value, float low, float high)
{
    return *Pick(value, &low, &high);
}

static __inline__ void SetPlanarLength(Vec3 *v, float length)
{
    float scale = v->x * v->x + v->z * v->z;

    if (scale < 2.3841858e-07f)
        return;
    scale = length / sqrtf(scale);
    v->x = scale * v->x;
    v->z = scale * v->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.3841858e-07f)) {
        float inverse = 1.0f / sqrtf(square);
        v->x *= inverse;
        v->y *= inverse;
        v->z *= inverse;
    }
}

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

void func_144860(int stream, Burst *burst, int count)
{
    Particle *first;
    int granted;

    while (count > 0 && (first = func_088318(&granted, stream, count), granted != 0)) {
        Particle *particle = first;
        Particle *end = first + granted;

        for (; particle != end; particle++) {
            Vec3 direction;
            float angle;

            func_144120(particle, burst->settings);
            angle = Random() * 2.0f * 3.1415927f;
            direction.x = cosf(angle);
            direction.z = sinf(angle);
            direction.y = burst->height + RandomSpread(burst->height_spread);
            direction.y = Clamp(&direction.y, -1.0f, 1.0f);
            SetPlanarLength(&direction, sqrtf(1.0f - direction.y * direction.y));
            AddScaled(&particle->position, &burst->position, &direction, RandomRange(burst->radius_low, burst->radius_high));
            if (burst->jitter > 0.0f) {
                direction.x += RandomSpread(burst->jitter);
                direction.y += RandomSpread(burst->jitter);
                direction.z += RandomSpread(burst->jitter);
                Normalize(&direction);
            }
            Scale(&particle->velocity, &direction, Length(&particle->velocity));
        }
        count -= granted;
    }
}
