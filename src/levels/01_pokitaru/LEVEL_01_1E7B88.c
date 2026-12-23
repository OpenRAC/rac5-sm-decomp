/* RAC5 role
 * Symbol: func_1E7B88
 * Name: EmitPaletteParticles
 * Kind: descriptive
 * Subsystem: Particles / Emitters
 * Confidence: high
 * Behavior: Emits a number of particles at a point. Every particle gets a
 *   random life time, a random size and a random color of the settings'
 *   palette, and is moved ahead along the settings' velocity so that a series
 *   of calls is spread evenly over the frame. The function stops when the
 *   request is met or no particle is free.
 * Evidence: func_097658 is the shared particle allocator PAR_Emit. The
 *   random steps use the constants 127773, 16807 and 2836 of the Park and
 *   Miller generator with rand as the seed. The mask on the color index
 *   assumes a palette whose size is a power of two.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1E7B88; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1E7B88 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float lifeMin;
    char pad04[4];
    float sizeMin;
    char pad0C[0x20 - 0x0C];
    Vec3 velocity;
    float lifeScale;
    float sizeScale;
    char pad34[0x44 - 0x34];
    unsigned int colors[4];
    int colorCount;
} Settings;

typedef struct {
    float age;
    Vec3 position;
    const Settings *settings;
    float rate;
    float size;
    unsigned int color;
} Particle;

extern int rand(void);
extern float fabsf(float value);
extern Particle *func_097658(int *count, int emitter, int wanted);

static inline float NextSeed(float seed)
{
    float k = (float)(int)(seed * 7.826379260222893e-06f);

    return fabsf((seed - k * 127773.0f) * 16807.0f - k * 2836.0f);
}

static inline void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

void func_1E7B88(int emitter, const Settings *settings, const Vec3 *position, int wanted, float start, float step)
{
    float lifeMin = settings->lifeMin;
    float lifeScale = settings->lifeScale;
    float sizeMin = settings->sizeMin;
    float sizeScale = settings->sizeScale;
    float colorScale = settings->colorCount * 4.656612873077393e-10f;
    int colorMask = settings->colorCount - 1;
    float x = position->x;
    float y = position->y;
    float z = position->z;
    float phase = start;
    float seed = rand();
    int granted;
    Particle *particles;
    Particle *particle;
    Particle *end;

    while (wanted > 0) {
        particles = func_097658(&granted, emitter, wanted);
        if (granted == 0)
            break;
        end = particles + granted;
        for (particle = particles; particle != end; particle++) {
            float time;
            float px;
            float py;
            float pz;

            seed = NextSeed(seed);
            particle->rate = 1.0f / (lifeMin + lifeScale * seed);
            time = 1.0f - phase;
            phase += step;
            px = x + settings->velocity.x * time;
            py = y + settings->velocity.y * time;
            pz = z + settings->velocity.z * time;
            particle->age = 1.0f - time * particle->rate;
            Set(&particle->position, px, py, pz);
            particle->settings = settings;
            seed = NextSeed(seed);
            particle->size = sizeMin + sizeScale * seed;
            seed = NextSeed(seed);
            particle->color = settings->colors[(int)(colorScale * seed) & colorMask];
        }
        wanted -= granted;
    }
}
