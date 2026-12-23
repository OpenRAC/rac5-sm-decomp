/* RAC5 role
 * Symbol: func_0E8B80
 * Name: EmitBurstParticles
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Emits the requested number of particles from a shell around a
 *   point, in batches when the allocator grants fewer. Each particle draws its
 *   distance from the point, size, life, speed and a further end value from
 *   the ranges of the emitter and of its settings record, and leaves the point
 *   in a random direction whose vertical part is limited by the emitter. The
 *   remaining life is one minus the age times the rate, and the age grows by a
 *   fixed step for every particle.
 * Evidence: func_088678 grants particle records of one system. The constants
 *   16807, 127773 and 2836 are a minimal standard random generator seeded by
 *   rand. The purpose of the end value and of the two words copied unchanged
 *   from the settings is inferred only from their position in the record.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0E8B80; 7 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0E8B80 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float sizeMin;
    float sizeMax;
    float lifeMin;
    float lifeMax;
    float speedMin;
    float speedMax;
    float drag;
    float endMin;
    float endMax;
    int color;
} Settings;

typedef struct {
    Vec3 position;
    float distanceMin;
    float distanceMax;
    float pad14;
    float height;
    float floor;
    Settings *settings;
} Emitter;

typedef struct {
    float life;
    float rate;
    Vec3 position;
    Vec3 velocity;
    int color;
    float size;
    float drag;
    float end;
    float floor;
} Particle;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern Particle *func_088678(int *granted, int system, int count);

static __inline__ float NextRandom(float seed)
{
    float quotient = (int)(seed * 7.826379e-6f);

    return __builtin_fabsf((seed - quotient * 127773.0f) * 16807.0f - quotient * 2836.0f);
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float SineFromCosine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ void SetVec(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

void func_0E8B80(int system, Emitter *emitter, int count, float age, float step)
{
    Settings *s = emitter->settings;
    float distanceMin = emitter->distanceMin;
    float distanceScale = (emitter->distanceMax - distanceMin) * 4.656613e-10f;
    float sizeMin = s->sizeMin;
    float sizeScale = (s->sizeMax - sizeMin) * 4.656613e-10f;
    float lifeMin = s->lifeMin;
    float lifeScale = (s->lifeMax - lifeMin) * 4.656613e-10f;
    float speedMin = s->speedMin;
    float speedScale = (s->speedMax - speedMin) * 4.656613e-10f;
    float heightMin = -emitter->height;
    float heightScale = (emitter->height + emitter->height) * 4.656613e-10f;
    float endMin = s->endMin;
    float endScale = (s->endMax - endMin) * 4.656613e-10f;
    float drag = s->drag;
    int color = s->color;
    float x = emitter->position.x;
    float y = emitter->position.y;
    float z = emitter->position.z;
    float time = age;
    float seed = rand();
    int granted;
    Particle *first;
    Particle *p;
    Particle *last;

    while (count > 0) {
        first = func_088678(&granted, system, count);
        if (granted == 0)
            break;
        last = first + granted;
        for (p = first; p != last; p++) {
            float distanceSeed;
            float sizeSeed;
            float lifeSeed;
            float speedSeed;
            float heightSeed;
            float angleSeed;
            float distance;
            float size;
            float life;
            float speed;
            float height;
            float angle;
            float end;
            float cosine;
            float sine;
            float level;
            float rate;
            float dx;
            float dz;

            distanceSeed = NextRandom(seed);
            distance = distanceMin + distanceScale * distanceSeed;
            sizeSeed = NextRandom(distanceSeed);
            size = sizeMin + sizeScale * sizeSeed;
            lifeSeed = NextRandom(sizeSeed);
            life = lifeMin + lifeScale * lifeSeed;
            speedSeed = NextRandom(lifeSeed);
            speed = speedMin + speedScale * speedSeed;
            heightSeed = NextRandom(speedSeed);
            height = heightMin + heightScale * heightSeed;
            angleSeed = NextRandom(heightSeed);
            angle = angleSeed * 2.9258362e-9f + -3.1415927f;
            seed = NextRandom(angleSeed);
            end = endMin + endScale * seed;
            cosine = cosf(angle);
            sine = SineFromCosine(angle, cosine);
            level = Sqrt(1.0f - height * height);
            dx = cosine * level;
            dz = sine * level;
            rate = 1.0f / life;
            SetVec(&p->position, x + dx * distance, y + height * distance, z + dz * distance);
            SetVec(&p->velocity, dx * speed, height * speed, dz * speed);
            p->life = 1.0f - time * rate;
            p->rate = rate;
            p->size = size;
            p->drag = drag;
            p->color = color;
            p->end = end;
            p->floor = emitter->floor;
            time += step;
        }
        count -= granted;
    }
}
