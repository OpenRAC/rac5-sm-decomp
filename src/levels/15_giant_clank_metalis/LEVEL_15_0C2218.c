/* RAC5 role
 * Symbol: func_0C2218
 * Name: EmitParticleBurst
 * Kind: descriptive
 * Subsystem: Particles
 * Confidence: high
 * Behavior: Emits a burst of particles from a settings record until the
 *   wanted number is reached or no more can be allocated. Each particle gets a
 *   random direction, a start position up to the radius away, a speed, a
 *   lifetime stored as age step, a size, an orientation and scale stored as a
 *   rotated axis, and a spin of random sign stored as cosine and sine. Speed,
 *   gravity and spin are converted from seconds to frames of 1/30 second. The
 *   two float arguments, the time of the first emission and the interval, are
 *   not read.
 * Evidence: func_07B5A8 is the accepted particle emit function and returns
 *   the new records and their count. func_0E6620 is the accepted function that
 *   builds a unit direction from two random values. The settings hold minimum
 *   and maximum pairs from 0x10 to 0x38 that are read with one rand call each.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0C2218, LEVEL_21.REL + 0x0C2218; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0C2218 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 pos;
    float radius;
    float size_min;
    float size_max;
    float life_min;
    float life_max;
    float speed_min;
    float speed_max;
    float gravity;
    float scale_min;
    float scale_max;
    float spin_min;
    float spin_max;
    int color;
} BurstSettings;

typedef struct {
    float age;
    float age_step;
    Vec3 pos;
    Vec3 velocity;
    float gravity;
    int color;
    float size;
    float axis_x;
    float axis_y;
    float spin_cos;
    float spin_sin;
} Particle;

extern int rand(void);
extern float fabsf(float x);
extern float cosf(float x);
extern float sqrtf(float x);
extern void *func_07B5A8(int *count, int emitter, int wanted);
extern void func_0E6620(float *out, float a, float b);

static __inline__ float Random(void)
{
    return rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomRange(float lo, float hi)
{
    float range = hi - lo;

    return lo + range * Random();
}

static __inline__ float RandomSign(void)
{
    return 1 - (rand() & 2);
}

static __inline__ float NextRandom(float seed)
{
    float q = (int)(seed * 7.826379260222893e-06f);

    return fabsf((seed - q * 127773.0f) * 16807.0f - q * 2836.0f);
}

static __inline__ void RandomDirection(Vec3 *out)
{
    float seed = rand();

    func_0E6620(&out->x, seed, NextRandom(seed));
}

static __inline__ void Scale(Vec3 *out, float s, Vec3 *v)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void CosSin(float angle, float *c, float *s)
{
    float cosine = cosf(angle);
    float squared = 1.0f - cosine * cosine;
    float sine = sqrtf(squared);

    if (angle < 0.0f)
        sine = -sine;
    *s = sine;
    *c = cosine;
}

void func_0C2218(float start, int emitter, float interval, BurstSettings *settings, int count)
{
    while (count > 0) {
        int emitted;
        Particle *first = func_07B5A8(&emitted, emitter, count);
        Particle *end;
        Particle *p;

        if (emitted == 0)
            break;
        end = first + emitted;
        for (p = first; p != end; p++) {
            float speed = RandomRange(settings->speed_min, settings->speed_max);
            float life = RandomRange(settings->life_min, settings->life_max);
            float size = RandomRange(settings->size_min, settings->size_max);
            float distance = rand() * 4.6566123e-10f * settings->radius;
            float scale = RandomRange(settings->scale_min, settings->scale_max);
            float angle = RandomRange(-3.1415927f, 3.1415927f);
            float spin = RandomRange(settings->spin_min, settings->spin_max) * RandomSign();
            float cosine;
            float sine;
            Vec3 dir;

            RandomDirection(&dir);
            p->age = 0.0f;
            p->age_step = 1.0f / life;
            speed *= 1.0f / 30.0f;
            p->pos.x = settings->pos.x + dir.x * distance;
            p->pos.y = settings->pos.y + dir.y * distance;
            p->pos.z = settings->pos.z + dir.z * distance;
            Scale(&p->velocity, speed, &dir);
            p->gravity = settings->gravity * (1.0f / 30.0f) * (1.0f / 30.0f);
            p->color = settings->color;
            p->size = size;
            CosSin(angle, &cosine, &sine);
            p->axis_x = scale * cosine;
            p->axis_y = scale * sine;
            CosSin(spin * (1.0f / 30.0f), &p->spin_cos, &p->spin_sin);
        }
        count -= emitted;
    }
}
