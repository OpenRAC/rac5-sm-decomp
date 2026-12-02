/* Particle initialization at LEVEL_01.REL:0x0E61E8.
 * The float generator follows the recurrence in LEVEL_01:0x0366A0.
 * The pinned route emits 1584 bytes for the 1628-byte reference body at
 * each of 20 placements. There are 385 differing words starting at +0x08.
 * The named import call sites move, beginning with rand. Reopen with a measured
 * reconstruction of the range and color loads before the rand call.
 */
typedef struct {
    float lifetime_min;
    float lifetime_max;
    float speed_min;
    float speed_max;
    float radius_min;
    float radius_max;
    float color_scale_min;
    float color_scale_max;
    float acceleration;
    unsigned int color;
} ParticleRanges;

typedef struct {
    float origin_x;
    float origin_y;
    float origin_z;
    float size_min;
    float size_max;
    const ParticleRanges *ranges;
} ParticleEmission;

typedef struct {
    float phase;
    float inverse_lifetime;
    float x;
    float y;
    float z;
    float x_delta;
    float y_delta;
    float z_delta;
    unsigned int color;
    float size;
    float y_quadratic;
} Particle;

extern void *emit_particles(char *count, int emitter, int requested) __asm__("func_097658");
extern int rand(void);
extern float cosf(float angle);
extern float sqrtf(float value);

static __inline__ float next_seed(float seed)
{
    float quotient = (float)(int)(seed * 7.826379260222893e-06f);
    return __builtin_fabsf((seed - quotient * 127773.0f) * 16807.0f
                          - quotient * 2836.0f);
}

void func_0E61E8(int emitter, const ParticleEmission *emission, int requested,
                  float phase, float phase_step)
{
    const float normalize = 4.656612873077393e-10f;
    const ParticleRanges *ranges = emission->ranges;
    float size_min = emission->size_min;
    float size_range = (emission->size_max - size_min) * normalize;
    float lifetime_min = ranges->lifetime_min;
    float lifetime_range = (ranges->lifetime_max - lifetime_min) * normalize;
    float speed_min = ranges->speed_min;
    float speed_range = (ranges->speed_max - speed_min) * normalize;
    float radius_min = ranges->radius_min;
    float radius_range = (ranges->radius_max - radius_min) * normalize;
    float color_scale_min = ranges->color_scale_min;
    float color_scale_range = (ranges->color_scale_max - color_scale_min) * normalize;
    float red = (float)(ranges->color & 0xFFu);
    float green = (float)((ranges->color >> 8) & 0xFFu);
    float blue = (float)((ranges->color >> 16) & 0xFFu);
    unsigned int alpha = ranges->color & 0xFF000000u;
    float acceleration = ranges->acceleration;
    float origin_x = emission->origin_x;
    float origin_y = emission->origin_y;
    float origin_z = emission->origin_z;
    float seed = (float)rand();

    while (requested > 0) {
        int count;
        Particle *particle = emit_particles((char *)&count, emitter, requested);
        char *record = (char *)particle;
        char *end;

        if (count == 0)
            break;

        end = record + count * (int)sizeof(Particle);
        while (record != end) {
            float size = size_min + size_range * seed;
            float lifetime, speed, radius, color_scale;
            float vertical, angle, cosine, sine, radial, dir_x, dir_y;
            float vx, vy, vz, y_quadratic, inverse_lifetime;

            seed = next_seed(seed);
            lifetime = lifetime_min + lifetime_range * seed;
            seed = next_seed(seed);
            speed = speed_min + speed_range * seed;
            seed = next_seed(seed);
            radius = radius_min + radius_range * seed;
            seed = next_seed(seed);
            color_scale = color_scale_min + color_scale_range * seed;
            seed = next_seed(seed);
            vertical = seed * (2.0f * normalize) - 1.0f;
            seed = next_seed(seed);
            angle = seed * 2.925836239953128e-09f - 3.1415927410125732f;

            cosine = cosf(angle);
            sine = __builtin_sqrtf(1.0f - cosine * cosine);
            if (angle < 0.0f)
                sine = -sine;
            radial = __builtin_sqrtf(1.0f - vertical * vertical);
            dir_x = cosine * radial;
            dir_y = sine * radial;
            vx = dir_x * speed;
            vy = dir_y * speed;
            vz = vertical * speed;
            y_quadratic = ((acceleration * -0.5f) * lifetime) * lifetime;
            inverse_lifetime = 1.0f / lifetime;

            particle->phase = 1.0f - phase * inverse_lifetime;
            particle->inverse_lifetime = inverse_lifetime;
            particle->x = (origin_x + dir_x * radius) + vx * lifetime;
            particle->y = ((origin_y + dir_y * radius) + vy * lifetime) + y_quadratic;
            particle->z = (origin_z + vertical * radius) + vz * lifetime;
            particle->x_delta = -vx * lifetime;
            particle->y_delta = -vy * lifetime - (y_quadratic + y_quadratic);
            particle->z_delta = -vz * lifetime;
            particle->color = alpha | ((unsigned int)(int)(color_scale * blue) << 16)
                                    | ((unsigned int)(int)(color_scale * green) << 8)
                                    | (unsigned int)(int)(color_scale * red);
            particle->size = size;
            particle->y_quadratic = y_quadratic;
            phase += phase_step;
            record += sizeof(Particle);
            particle++;
        }
        requested -= count;
    }
}
