/* RAC5 role
 * Symbol: func_0EA910
 * Name: UpdateDriftingParticle
 * Kind: descriptive
 * Subsystem: Particles / Update callback
 * Confidence: high
 * Behavior: Update function of a particle. When the particle time has
 *   reached 1 it releases the particle. Otherwise it moves it by a damped
 *   velocity and a flat drift, blends the size and the color from start to end
 *   by the time, adds a sine offset to the height when an amplitude or a
 *   frequency is set, and advances the time.
 * Evidence: func_099820 destroys a particle and D_0020A698 holds the
 *   particle being updated, as in the neighbouring particle updates.
 *   func_124248 blends two packed colors. Which emitter creates it is not
 *   known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0EA910; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0EA910 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, z;
} Vec2;

typedef struct {
    float start, end;
} Range;

typedef struct {
    Vec3 velocity;
    Vec2 drift;
    float time;
    float timeStep;
    float speed;
    float driftSpeed;
    float damping;
    Range scale;
    unsigned int startColor;
    unsigned int endColor;
    float amplitude;
    float frequency;
} Motion;

typedef struct {
    char pad00[8];
    unsigned int color;
    Vec3 position;
    float scale;
    char pad1C[0x24 - 0x1C];
    Motion motion;
} Particle;

struct ActiveParticle {
    void *record;
};

extern "C" {
extern struct ActiveParticle D_0020A698;
extern void func_099820(void *particle);
extern unsigned int func_124248(unsigned int a, unsigned int b, float t);
extern float sinf(float x);

static __inline__ void AddScaled(Vec3 *d, const Vec3 *s, float scale)
{
    d->x += s->x * scale;
    d->y += s->y * scale;
    d->z += s->z * scale;
}

static __inline__ void AddFlat(Vec3 *d, const Vec2 *s, float scale)
{
    d->x += s->x * scale;
    d->z += s->z * scale;
}

static __inline__ float Blend(const Range *range, float t)
{
    return (range->end - range->start) * t + range->start;
}

static inline bool IsZero(float x)
{
    return __builtin_fabsf(x) <= 0.00001f;
}

static __inline__ void Destroy(void *particle)
{
    /* The particle of the running update is only forgotten. */
    if (particle != D_0020A698.record) {
        func_099820(particle);
        return;
    }
    D_0020A698.record = 0;

}

/* Releases a particle when there is one. */
#define RELEASE(particle) do { if ((particle) != 0) Destroy(particle); } while (0) /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 41 of 106 words differ */

void func_0EA910(Particle *particle)
{
    Motion *motion = &particle->motion;

    if (motion->time >= 1.0f) {
        RELEASE(particle);
        return;
    }
    AddScaled(&particle->position, &motion->velocity, motion->speed);
    AddFlat(&particle->position, &motion->drift, motion->driftSpeed);
    motion->speed *= motion->damping;
    particle->scale = Blend(&motion->scale, motion->time);
    particle->color = func_124248(motion->startColor, motion->endColor, motion->time);
    if (!IsZero(motion->amplitude) || !IsZero(motion->frequency)) {
        particle->position.y += motion->amplitude * sinf(motion->time * motion->frequency);
    }
    motion->time += motion->timeStep;
}
}
