/* LEVEL_15:0x12C008. Emits particles in all directions. */
typedef struct { float x, y, z; } Vec3;
typedef struct { float min, max; } Range;

typedef struct {
    Range intensity, lifetime, speed, shade;
    unsigned int unknown_20;
    unsigned int color;
} ParticleConfig;

typedef struct {
    float life, decay;
    Vec3 position, velocity;
    unsigned int color;
    float intensity;
    const ParticleConfig *config;
} Particle;

extern void *func_07B5A8(char *written, int group_index, int count);
extern int rand(void);
extern float fabsf(float);

static __inline__ float next_random(float seed)
{
    int quotient = (int)(seed * 7.826379260222893e-6f);
    return fabsf((seed - (float)quotient * 127773.0f) * 16807.0f - (float)quotient * 2836.0f);
}

typedef struct {
    Vec3 origin;
    Range distance;
    const ParticleConfig *config;
} Emitter;

extern float cosf(float);
extern float sqrtf(float);

void func_12C008(int group_index, const Emitter *emitter, int count, float age, float step)
{
    const float unit = 4.656612873077393e-10f;
    const ParticleConfig *config = emitter->config;
    float distance_min = emitter->distance.min;
    float intensity_min = config->intensity.min;
    float lifetime_min = config->lifetime.min;
    float speed_min = config->speed.min;
    float shade_min = config->shade.min;
    float distance_range = (emitter->distance.max - distance_min) * unit;
    float intensity_range = (config->intensity.max - intensity_min) * unit;
    float lifetime_range = (config->lifetime.max - lifetime_min) * unit;
    float speed_range = (config->speed.max - speed_min) * unit;
    float shade_range = (config->shade.max - shade_min) * unit;
    unsigned int color = config->color;
    float red = (float)(color & 255);
    float green = (float)((color >> 8) & 255);
    float blue = (float)((color >> 16) & 255);
    Vec3 origin = emitter->origin;
    float seed = (float)rand();

    do {
        int written;
        Particle *particle = func_07B5A8((char *)&written, group_index, count);
        Particle *end;

        if (written == 0)
            return;

        end = particle + written;
        for (; particle != end; ++particle) {
            float distance, intensity, lifetime, speed, shade, azimuth;
            float decay;
            Vec3 direction;
            float radial;

            distance = distance_min + distance_range * seed;
            seed = next_random(seed);
            intensity = intensity_min + intensity_range * seed;
            seed = next_random(seed);
            lifetime = lifetime_min + lifetime_range * seed;
            seed = next_random(seed);
            speed = speed_min + speed_range * seed;
            seed = next_random(seed);
            shade = shade_min + shade_range * seed;
            seed = next_random(seed);
            direction.z = seed * 9.313225746154785e-10f - 1.0f;
            seed = next_random(seed);
            azimuth = seed * 2.925836239953128e-9f - 3.1415927f;
            direction.x = cosf(azimuth);
            direction.y = sqrtf(1.0f - direction.x * direction.x);
            if (azimuth < 0.0f)
                direction.y = -direction.y;
            radial = sqrtf(1.0f - direction.z * direction.z);
            direction.x *= radial;
            direction.y *= radial;

            decay = 1.0f / lifetime;
            particle->intensity = intensity;
            particle->config = config;
            particle->decay = decay;
            particle->velocity.x = direction.x * speed;
            particle->velocity.y = direction.y * speed;
            particle->velocity.z = direction.z * speed;
            particle->position.x = origin.x + direction.x * distance;
            particle->position.y = origin.y + direction.y * distance;
            particle->position.z = origin.z + direction.z * distance;
            particle->life = 1.0f - age * decay;
            age += step;
            particle->color = (color & 0xff000000u)
                              | ((unsigned int)(int)(shade * blue) << 16)
                              | ((unsigned int)(int)(shade * green) << 8)
                              | (unsigned int)(int)(shade * red);
        }
        count -= written;
    } while (count > 0);
}

/* gnu-ee-trial-divpad, 2 linked USA placements. 1528/1540 bytes, 378 differing words, first difference +0x0.
 * Reopen when the following evidence is available.
 * Recover the emitter configuration producers that explain the color-field displacement and verify the allocator binding for each related placement.
 */
