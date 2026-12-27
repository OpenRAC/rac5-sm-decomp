/* RAC5 role
 * Symbol: func_1665C0
 * Name: UpdateStreakParticle
 * Kind: descriptive
 * Subsystem: Effects / Trails
 * Confidence: high
 * Behavior: Waits for a delay, then moves a streak particle between two
 *   points that can follow an anchor. It can leave a glow on the way and it
 *   blends its colour between two values. At the end it stays in place or is
 *   released, as its record says.
 * Evidence: func_0E6170 makes the glow, func_124248 blends the colour, and
 *   the release uses D_0020A698 and func_099820. The time step is 1/25 of a
 *   second. Which weapon makes the streak is not established.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x1678F0
 */

/* LEVEL_07.REL:0x1678F0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 start;
    float progress;
    Vec3 end;
    unsigned int color_from;
    unsigned int color_to;
    float delay;
    float rate;
    const Vec3 *anchor;
    unsigned char glows;
    unsigned char start_follows;
    unsigned char stays;
} Path;

typedef struct {
    char pad_00[5];
    unsigned char waiting;
    char pad_06[2];
    unsigned int color;
    Vec3 position;
    float size;
    unsigned int base_color;
    Vec3 tail;
    char pad_2C[4];
    Path path;
} Particle;

struct ActiveParticle {
    Particle *record;
};

extern struct ActiveParticle D_0020A698;
extern unsigned int D_0021B9E0;
extern Vec3 D_0022CB78;

extern int rand(void);
extern void func_099820(Particle *particle);
extern void func_0E6170(int blend, const Vec3 *position, const Vec3 *velocity, float size, float growth, float life,
                        float fade, float turn, float spin, unsigned int color, float alpha, int layer, int texture,
                        float drag, int a, int b, int c, unsigned int tint);
extern unsigned int func_124248(unsigned int from, unsigned int to, float blend);

static __inline__ void Release(Particle *particle)
{
    if (particle != 0) {
        if (particle == D_0020A698.record)
            D_0020A698.record = 0;
        else
            func_099820(particle);
    }
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.656613e-10f);
}

static __inline__ void SetX(Vec3 *v, float x)
{
    v->x = x;
}

static __inline__ void SetY(Vec3 *v, float y)
{
    v->y = y;
}

static __inline__ void SetZ(Vec3 *v, float z)
{
    v->z = z;
}

static __inline__ void SpawnGlow(int blend, const Vec3 *position, const Vec3 *velocity, float size, float growth,
                                 float life, float fade, float turn, float spin, unsigned int color, float alpha,
                                 int layer, int texture, unsigned int tint)
{
    func_0E6170(blend, position, velocity, size, growth, life, fade, turn, spin, color, alpha, layer, texture, 0.0f,
                0, 0, 0, tint);
}

void func_1665C0(Particle *particle)
{
    Path *path = &particle->path;
    Vec3 start;
    float t;

    if (particle->waiting) {
        path->progress += (1.0f / 25.0f);
        if (path->progress < path->delay)
            return;
        particle->waiting = 0;
        path->progress = 0.0f;
    } else {
        path->progress += path->rate;
    }
    if (path->progress > 1.0f) {
        if (path->stays) {
            path->progress = 1.0f;
        } else {
            Release(particle);
            return;
        }
    }
    Add(&particle->tail, &path->end, path->anchor);
    if (path->start_follows)
        Add(&start, &path->start, path->anchor);
    else
        Copy(&start, &path->start);
    t = path->progress;
    SetX(&particle->position, Lerp(particle->tail.x, start.x, t));
    SetY(&particle->position, Lerp(particle->tail.y, start.y, t));
    SetZ(&particle->position, Lerp(particle->tail.z, start.z, t));
    if (path->glows) {
        float life = (1.0f - path->progress) * 0.75f * 25.0f + 1.5f;

        SpawnGlow(0, &particle->position, &D_0022CB78, particle->size * 10.0f, 0.0f, life, life * 0.25f,
                  RandomFloat(0.0f, 0.7853982f) * (1.0f / 25.0f) * 60.0f, -(0.10000001f * STEP), D_0021B9E0, 1.0f, 1, 14,
                  0xFFFFFFFF);
    }
    particle->color = particle->base_color = func_124248(path->color_from, path->color_to, path->progress);
}
