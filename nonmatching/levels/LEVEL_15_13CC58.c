/* USA LEVEL_15.REL:0x13CC58 and LEVEL_21.REL:0x13CC58.
 * Pinned GNU EE links 1104 of 1132 bytes at both sites. First difference
 * at byte zero. The named rand relocation is at byte 432 instead of 460.
 * Recover the scalar interpolation state and its stack lifetimes before
 * retrying the allocator loop. */

typedef struct {
    float x, y, z;
} ParticlePoint;

typedef struct {
    float first_x, last_x;
    float first_y, last_y;
    float first_z, last_z;
    unsigned int color;
    float lifetime;
} ParticlePreset;

typedef struct {
    ParticlePoint first;
    ParticlePoint last;
    float *transform;
    const ParticlePreset *preset;
} ParticleBounds;

typedef struct {
    float lifetime;
    float position[3];
    unsigned int color;
    float variation;
    float combined_variation;
    const ParticlePreset *preset;
} Particle;

extern int rand(void);
extern void func_0EABF0(float *out, float *transform, float *point);
extern void *func_07B5A8(char *count, int emitter, int requested);

static __inline__ float next_particle_sample(float sample)
{
    float band = (float)(int)(sample * 0.000007826379260222893f);
    return __builtin_fabsf((sample - band * 127773.0f) * 16807.0f - band * 2836.0f);
}

void func_13CC58(int emitter, const ParticleBounds *bounds, int requested,
                 float initial_fraction, float fraction_step)
{
    const ParticlePreset *preset = bounds->preset;
    struct {
        float base, step;
    } x, y, z, first_variation, brightness_range, last_variation;
    unsigned int color;
    float red, green, blue, lifetime, sample;
    float *transform;
    int count;

    x.base = bounds->first.x;
    y.base = bounds->first.y;
    z.base = bounds->first.z;
    x.step = (bounds->last.x - x.base) * 0.0000000004656612873077392578125f;
    y.step = (bounds->last.y - y.base) * 0.0000000004656612873077392578125f;
    z.step = (bounds->last.z - z.base) * 0.0000000004656612873077392578125f;
    first_variation.base = preset->first_x;
    brightness_range.base = preset->first_y;
    last_variation.base = preset->first_z;
    first_variation.step = (preset->last_x - first_variation.base) * 0.0000000004656612873077392578125f;
    brightness_range.step = (preset->last_y - brightness_range.base) * 0.0000000004656612873077392578125f;
    last_variation.step = (preset->last_z - last_variation.base) * 0.0000000004656612873077392578125f;
    color = preset->color;
    red = (float)(color & 0xffu);
    green = (float)((color >> 8) & 0xffu);
    blue = (float)((color >> 16) & 0xffu);
    transform = bounds->transform;
    lifetime = preset->lifetime;
    /* The caller supplies interpolation fractions, which this body does not read. */
    sample = (float)rand();
    while (requested > 0) {
        Particle *particle = func_07B5A8((char *)&count, emitter, requested);
        Particle *end;

        if (count == 0)
            break;
        end = particle + count;
        do {
            float point[3];
            float variation, brightness, other_variation;
            unsigned int r, g, b;

            point[0] = x.base + x.step * sample;
            sample = next_particle_sample(sample);
            point[1] = y.base + y.step * sample;
            sample = next_particle_sample(sample);
            point[2] = z.base + z.step * sample;
            sample = next_particle_sample(sample);
            variation = first_variation.base + first_variation.step * sample;
            sample = next_particle_sample(sample);
            brightness = brightness_range.base + brightness_range.step * sample;
            sample = next_particle_sample(sample);
            other_variation = last_variation.base + last_variation.step * sample;

            func_0EABF0(particle->position, transform, point);
            particle->lifetime = lifetime;
            particle->variation = variation;
            particle->preset = preset;
            b = (unsigned int)(int)(brightness * blue);
            g = (unsigned int)(int)(brightness * green);
            r = (unsigned int)(int)(brightness * red);
            particle->combined_variation = other_variation + variation;
            particle->color = (b << 16) | (g << 8) | r;
        } while (++particle != end);
        requested -= count;
    }
}
