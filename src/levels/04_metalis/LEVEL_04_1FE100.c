/* RAC5 role
 * Symbol: func_1FE100
 * Name: EmitDiscParticles
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Emits the requested number of particles on a disc around a
 *   moving point, in batches when the allocator grants fewer. Each particle
 *   draws its life, size, extra upward speed and its color between the two
 *   colors of the settings, starts at a random radius and angle of the disc
 *   and is shifted along the given velocity by its age in the batch. The
 *   remaining life is one minus the age times the rate, and the batch time
 *   grows by a fixed step for every particle.
 * Evidence: func_09A760 grants particle records of one system. The constants
 *   16807, 127773 and 2836 are a minimal standard random generator seeded by
 *   rand. The square root of the radius sample spreads the points evenly over
 *   the disc. One random value of each particle is drawn and not used, and the
 *   skipped settings words are unknown.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1FE100; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1FE100 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float life;
    float pad04;
    float size;
    char pad0C[8];
    unsigned int colorMin;
    unsigned int colorMax;
    float rise;
    float pad20;
    float lifeRange;
    float sizeRange;
    char pad2C[8];
    float riseRange;
} Settings;

typedef struct {
    Vec3 position;
    float radius;
    float pad10;
    float radiusRange;
} Disc;

typedef struct {
    float life;
    Vec3 position;
    Settings *settings;
    float rate;
    Vec3 velocity;
    unsigned int color;
    float size;
} Particle;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern Particle *func_09A760(int *granted, int system, int count);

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

static __inline__ unsigned int Pack(int red, int green, int blue, int alpha)
{
    return (alpha << 24) | (blue << 16) | (green << 8) | red;
}

void func_1FE100(int system, Settings *settings, Disc *disc, Vec3 *velocity, int count, float age, float step)
{
    float lifeMin = settings->life;
    float lifeRange = settings->lifeRange;
    float sizeMin = settings->size;
    float sizeRange = settings->sizeRange;
    float redMin = settings->colorMin & 0xFF;
    float greenMin = (settings->colorMin >> 8) & 0xFF;
    float blueMin = (settings->colorMin >> 16) & 0xFF;
    float alphaMin = (settings->colorMin >> 24) & 0xFF;
    float redMax = settings->colorMax & 0xFF;
    float greenMax = (settings->colorMax >> 8) & 0xFF;
    float blueMax = (settings->colorMax >> 16) & 0xFF;
    float alphaMax = (settings->colorMax >> 24) & 0xFF;
    float redRange = (redMax - redMin) * 4.656613e-10f;
    float greenRange = (greenMax - greenMin) * 4.656613e-10f;
    float blueRange = (blueMax - blueMin) * 4.656613e-10f;
    float alphaRange = (alphaMax - alphaMin) * 4.656613e-10f;
    float rise = settings->rise;
    float riseRange = settings->riseRange;
    float radiusMin = disc->radius;
    float radiusRange = disc->radiusRange;
    float x = disc->position.x;
    float y = disc->position.y;
    float z = disc->position.z;
    float time = age;
    float seed = rand();
    int granted;
    Particle *first;
    Particle *p;
    Particle *last;

    while (count > 0) {
        first = func_09A760(&granted, system, count);
        if (granted == 0)
            break;
        last = first + granted;
        for (p = first; p != last; p++) {
            float past;
            float rate;
            float size;
            float radius;
            float angle;
            float cosine;
            float sine;
            float vx;
            float vy;
            float vz;
            float px;
            float py;
            float pz;
            int red;
            int green;
            int blue;
            int alpha;

            seed = NextRandom(seed);
            past = 1.0f - time;
            rate = 1.0f / (lifeMin + lifeRange * seed);
            p->rate = rate;
            vx = velocity->x;
            vy = velocity->y;
            vz = velocity->z;
            px = x + vx * past;
            py = y + vy * past;
            pz = z + vz * past;
            seed = NextRandom(seed);
            size = sizeMin + sizeRange * seed;
            seed = NextRandom(seed);
            radius = Sqrt(radiusMin + radiusRange * seed);
            seed = NextRandom(seed);
            seed = NextRandom(seed);
            angle = seed * 2.9258362e-9f + -3.1415927f;
            cosine = cosf(angle);
            sine = SineFromCosine(angle, cosine);
            px += cosine * radius;
            pz += sine * radius;
            seed = NextRandom(seed);
            vy += rise + riseRange * seed;
            p->size = size;
            p->life = 1.0f - past * rate;
            p->position.x = px;
            p->position.y = py;
            p->position.z = pz;
            p->settings = settings;
            SetVec(&p->velocity, vx, vy, vz);
            seed = NextRandom(seed);
            red = (int)(redMin + seed * redRange);
            seed = NextRandom(seed);
            green = (int)(greenMin + seed * greenRange);
            seed = NextRandom(seed);
            blue = (int)(blueMin + seed * blueRange);
            seed = NextRandom(seed);
            alpha = (int)(alphaMin + seed * alphaRange);
            p->color = Pack(red, green, blue, alpha);
            time += step;
        }
        count -= granted;
    }
}
