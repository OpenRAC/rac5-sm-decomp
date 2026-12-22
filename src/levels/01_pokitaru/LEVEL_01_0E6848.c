/* RAC5 role
 * Symbol: func_0E6848
 * Name: EmitConeParticles
 * Kind: descriptive
 * Subsystem: Particles
 * Confidence: high
 * Behavior: Emits the requested number of particles from a point source, in
 *   as many record blocks as the particle pool grants. Each particle gets a
 *   random start radius, size, life, speed and shade between the limits of the
 *   source and its settings, and a random direction around the axis of the
 *   source. It stores the position reached at the end of the life, the way
 *   back to the start, the gravity term, the inverse life, an age that begins
 *   a little later for each particle, and the shaded color. It stops early
 *   when the pool grants none. Returns nothing.
 * Evidence: One random seed is advanced for each value with the constants
 *   127773, 16807 and 2836 and scaled by 1/2^31 to the range of two limits.
 *   func_121A28 is the helper that turns an axis, a cosine and an angle into a
 *   direction, and func_097658 is the allocation call. The exact meaning of
 *   the end position and return vector fields is inferred from the arithmetic.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0E6848; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0E6848 */
extern int rand(void);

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
    float lightMin;
    float lightMax;
    float gravity;
    unsigned int color;
} Style;

typedef struct {
    Vec3 center;
    float radiusMin;
    float radiusMax;
    Vec3 axis;
    float spread;
    Style *style;
} Emitter;

typedef struct {
    float age;
    float rate;
    Vec3 pos;
    Vec3 vel;
    unsigned int color;
    float size;
    float drop;
} Particle;

extern Particle *func_097658(int *count, int handle, int wanted);
extern void func_121A28(Vec3 *out, Vec3 *axis, float t, float angle);

static __inline__ float NextRandom(float seed)
{
    float high;

    high = (float)(int)(seed * 7.826379e-06f);
    return __builtin_fabsf((seed - high * 127773.0f) * 16807.0f - high * 2836.0f);
}

static __inline__ void Set3(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

void func_0E6848(int handle, Emitter *e, int count, float start, float step)
{
    Style *style = e->style;
    float radiusMin = e->radiusMin;
    float radiusRange = (e->radiusMax - radiusMin) * 4.6566129e-10f;
    float sizeMin = style->sizeMin;
    float sizeRange = (style->sizeMax - sizeMin) * 4.6566129e-10f;
    float lifeMin = style->lifeMin;
    float lifeRange = (style->lifeMax - lifeMin) * 4.6566129e-10f;
    float speedMin = style->speedMin;
    float speedRange = (style->speedMax - speedMin) * 4.6566129e-10f;
    float lightMin = style->lightMin;
    float lightRange = (style->lightMax - lightMin) * 4.6566129e-10f;
    float spreadMin = e->spread;
    float spreadRange = (1.0f - spreadMin) * 4.6566129e-10f;
    float red = style->color & 0xFF;
    float green = (style->color >> 8) & 0xFF;
    float blue = (style->color >> 16) & 0xFF;
    unsigned int alpha = style->color >> 24;
    float phase = start;
    float gravity = e->style->gravity;
    float x = e->center.x;
    float y = e->center.y;
    float z = e->center.z;
    float seed = rand();
    int granted;
    Particle *particle;
    Particle *last;

    do {
        particle = func_097658(&granted, handle, count);
        if (granted == 0) {
            return;
        }
        last = particle + granted;
        for (; particle != last; particle++) {
            float radius = radiusMin + radiusRange * seed;
            float sizeSeed = NextRandom(seed);
            float size = sizeMin + sizeRange * sizeSeed;
            float lifeSeed = NextRandom(sizeSeed);
            float life = lifeMin + lifeRange * lifeSeed;
            float speedSeed = NextRandom(lifeSeed);
            float speed = speedMin + speedRange * speedSeed;
            float lightSeed = NextRandom(speedSeed);
            float light = lightMin + lightRange * lightSeed;
            float spreadSeed = NextRandom(lightSeed);
            float spread = spreadMin + spreadRange * spreadSeed;
            float angleSeed = NextRandom(spreadSeed);
            float angle = angleSeed * 2.9258362e-09f + -3.1415927f;
            Vec3 dir;
            float px;
            float py;
            float pz;
            float vx;
            float vy;
            float vz;
            float rate;
            float drop;

            seed = angleSeed;
            func_121A28(&dir, &e->axis, spread, angle);
            px = x + dir.x * radius;
            py = y + dir.y * radius;
            pz = z + dir.z * radius;
            vx = dir.x * speed;
            vy = dir.y * speed;
            vz = dir.z * speed;
            rate = 1.0f / life;
            drop = gravity * -0.5f * life * life;
            Set3(&particle->pos, px + vx * life, py + vy * life + drop, pz + vz * life);
            Set3(&particle->vel, -vx * life, -vy * life - (drop + drop), -vz * life);
            particle->age = 1.0f - phase * rate;
            particle->rate = rate;
            particle->size = size;
            particle->drop = drop;
            particle->color = (alpha << 24) | ((int)(light * blue) << 16) | ((int)(light * green) << 8) | (int)(light * red);
            phase += step;
        }
        count -= granted;
    } while (count > 0);
}
