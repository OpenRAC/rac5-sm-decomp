/* USA LEVEL_04 0x1FE100, pinned with gnu-ee-trial.
 * Linked body 2052/2056 bytes, 497 differing words.
 * First differing word at +0x4.
 * Recover the color and random-tuple live ranges at particle allocation and the emission loop header.
 */

/* Emits batches of particles along a moving origin with seeded variation. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct EmissionSettings {
    float lifetime;
    float unknown_04;
    float extra;
    char unknown_0c[8];
    unsigned int color_from;
    unsigned int color_to;
    float y_offset;
    float unknown_20;
    float lifetime_spread;
    float extra_spread;
    char unknown_2c[8];
    float y_spread;
} EmissionSettings;

typedef struct EmissionOrigin {
    Vec3 position;
    float spread;
    float unknown_10;
    float spread_range;
} EmissionOrigin;

typedef struct Particle {
    float life;
    Vec3 position;
    const EmissionSettings *settings;
    float inverse_lifetime;
    Vec3 velocity;
    unsigned int color;
    float extra;
} Particle;

extern void *emit_particles(int *, int, int) __asm__("func_09A760");
extern int rand(void);
extern float cosf(float);
extern float sqrtf(float);
extern float fabsf(float);

static inline float next_variation(float seed)
{
    float quotient = (float)(int)(seed * 7.826379e-6f);
    return fabsf((seed - quotient * 127773.0f) * 16807.0f - quotient * 2836.0f);
}

void func_1FE100(int pool, const EmissionSettings *settings,
                 const EmissionOrigin *origin, const Vec3 *velocity,
                 int count, float start, float step)
{
    float lifetime = settings->lifetime;
    float lifetime_spread = settings->lifetime_spread;
    float extra = settings->extra;
    float extra_spread = settings->extra_spread;
    float y_offset = settings->y_offset;
    float y_spread = settings->y_spread;
    unsigned int from = settings->color_from;
    unsigned int to = settings->color_to;
    float red = (float)(from & 0xffU);
    float green = (float)((from >> 8) & 0xffU);
    float blue = (float)((from >> 16) & 0xffU);
    float alpha = (float)((from >> 24) & 0xffU);
    float red_range = ((float)(to & 0xffU) - red) * 4.656612873e-10f;
    float green_range = ((float)((to >> 8) & 0xffU) - green) * 4.656612873e-10f;
    float blue_range = ((float)((to >> 16) & 0xffU) - blue) * 4.656612873e-10f;
    float alpha_range = ((float)((to >> 24) & 0xffU) - alpha) * 4.656612873e-10f;
    Vec3 position = origin->position;
    float spread = origin->spread;
    float spread_range = origin->spread_range;
    float seed = (float)rand();

    while (count > 0) {
        int emitted;
        Particle *particle = emit_particles(&emitted, pool, count);
        Particle *end;

        if (!emitted)
            break;
        end = particle + emitted;
        while (particle != end) {
            float age = 1.0f - start;
            float inverse;
            float extra_value;
            float angle;
            float radius;
            float cosine;
            float sine;
            Vec3 motion;
            Vec3 offset;
            unsigned int r, g, b, a;

            seed = next_variation(seed);
            inverse = 1.0f / (lifetime + lifetime_spread * seed);
            particle->inverse_lifetime = inverse;
            motion = *velocity;
            seed = next_variation(seed);
            offset.y = position.y + motion.y * age;
            offset.x = position.x + motion.x * age;
            offset.z = position.z + motion.z * age;
            extra_value = extra + extra_spread * seed;

            seed = next_variation(seed);
            radius = sqrtf(spread + spread_range * seed);
            seed = next_variation(seed);
            seed = next_variation(seed);
            angle = seed * 2.925836240e-9f + -3.141592741f;
            cosine = cosf(angle);
            sine = sqrtf(1.0f - cosine * cosine);
            if (angle < 0.0f)
                sine = -sine;

            particle->extra = extra_value;
            particle->position.y = offset.y;
            particle->velocity.x = motion.x;
            particle->settings = settings;
            particle->velocity.z = motion.z;
            particle->position.z = offset.z + sine * radius;
            particle->life = 1.0f - age * inverse;
            particle->position.x = offset.x + cosine * radius;
            start += step;

            seed = next_variation(seed);
            particle->velocity.y = motion.y + y_offset + y_spread * seed;
            seed = next_variation(seed);
            r = (unsigned int)(int)(red + red_range * seed);
            seed = next_variation(seed);
            g = (unsigned int)(int)(green + green_range * seed);
            seed = next_variation(seed);
            b = (unsigned int)(int)(blue + blue_range * seed);
            seed = next_variation(seed);
            a = (unsigned int)(int)(alpha + alpha_range * seed);
            particle->color = (a << 24) | (b << 16) | (g << 8) | r;
            ++particle;
        }
        count -= emitted;
    }
}
