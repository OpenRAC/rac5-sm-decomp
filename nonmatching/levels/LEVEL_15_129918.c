/* LEVEL_15:0x129918. Fills the emitted group particles using the float random sequence. */
typedef struct { float x, y, z; } Vec3;
typedef struct { float low, high; } Range;

typedef struct {
    char pad_00[8];
    Range intensity, lifetime, speed;
    char pad_20[0x48];
    unsigned int color[8];
} GroupConfig;

typedef struct Group {
    int state;
    struct Group *next, *head, *tail;
    unsigned short index, flags;
    GroupConfig *config;
} Group;

typedef struct {
    Vec3 origin;
    Range distance;
    Vec3 axis;
    Range spread;
} Emitter;

typedef struct {
    float life, decay;
    Vec3 position, velocity;
    float intensity;
    unsigned int color;
} Particle;

extern char *func_07B5E0(char *written, Group *group, int count);
extern void func_0E6C80(Vec3 *out, const Vec3 *axis, float spread, float azimuth);
extern int rand(void);
extern float fabsf(float);

static __inline__ float next_random(float seed)
{
    int quotient = (int)(seed * 7.826379260222893e-6f);
    return fabsf((seed - (float)quotient * 127773.0f) * 16807.0f - (float)quotient * 2836.0f);
}

void func_129918(Group *group, const Emitter *emitter, int count, float age, float step)
{
    GroupConfig *config = group->config;
    float unit = 4.656612873077393e-10f;
    float min_distance = emitter->distance.low;
    float distance_range = (emitter->distance.high - min_distance) * unit;
    float min_intensity = config->intensity.low;
    float intensity_range = (config->intensity.high - min_intensity) * unit;
    float min_lifetime = config->lifetime.low;
    float lifetime_range = (config->lifetime.high - min_lifetime) * unit;
    float min_speed = config->speed.low;
    float speed_range = (config->speed.high - min_speed) * unit;
    float min_spread = emitter->spread.low;
    float spread_range = (emitter->spread.high - min_spread) * unit;
    Vec3 origin = emitter->origin;
    float seed = (float)rand();

    do {
        int written;
        Particle *particle = (Particle *)func_07B5E0((char *)&written, group, count);
        Particle *end;
        if (written == 0)
            return;
        end = particle + written;
        for (; particle != end; ++particle) {
            float distance, intensity, lifetime, speed, spread, azimuth;
            Vec3 direction;

            distance = min_distance + distance_range * seed;
            seed = next_random(seed);
            intensity = min_intensity + intensity_range * seed;
            seed = next_random(seed);
            lifetime = min_lifetime + lifetime_range * seed;
            seed = next_random(seed);
            speed = min_speed + speed_range * seed;
            seed = next_random(seed);
            spread = min_spread + spread_range * seed;
            seed = next_random(seed);
            azimuth = seed * 2.925836239953128e-9f - 3.1415927f;
            seed = next_random(seed);
            func_0E6C80(&direction, &emitter->axis, spread, azimuth);

            particle->intensity = intensity;
            particle->decay = 1.0f / lifetime;
            particle->velocity.z = direction.z * speed;
            particle->velocity.x = direction.x * speed;
            particle->velocity.y = direction.y * speed;
            particle->position.x = origin.x + direction.x * distance + particle->velocity.x * age;
            particle->position.y = origin.y + direction.y * distance + particle->velocity.y * age;
            particle->position.z = origin.z + direction.z * distance + particle->velocity.z * age;
            particle->life = 1.0f - age * particle->decay;
            age += step;
            particle->color = config->color[(int)(seed * 7.450580596923828e-9f) & 7];
        }
        count -= written;
    } while (count > 0);
}

/* pinned, 2 linked USA placements. 1116/1140 bytes, 284 differing words, first difference +0x0.
 * Reopen when the following evidence is available.
 * Reconcile the vector pointer carried by 0E6C80 and recover the allocation loop register lifetimes.
 */
