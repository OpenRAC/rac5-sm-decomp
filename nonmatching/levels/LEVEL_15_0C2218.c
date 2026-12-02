/* USA LEVEL_15 / LEVEL_21:0C2218, measured with gnu-ee-trial-divpad.
 * Linked 1128/1060 bytes; 272 differing words at fixed offsets, first word at +0x0.
 * Reopen with evidence for the interpolation local lifetimes around the nine separate random draws.
 */

/* USA LEVEL_15.REL and LEVEL_21.REL:0x0C2218. Emits a batch of rotating particles. */
typedef struct {
    float min, max;
} Range;

typedef struct {
    float position[3];
    float spread;
    Range field_10, lifetime, speed;
    float acceleration;
    Range rotation_scale, angular_speed;
    unsigned int color;
} Config;

typedef struct {
    unsigned int age;
    float decay;
    float position[3];
    float velocity[3];
    float acceleration;
    unsigned int color;
    float field_28;
    float rotation[2];
    float angular_step[2];
} Particle;

extern int rand(void);
extern float fabsf(float);
extern float cosf(float);
extern float sqrtf(float);
extern void func_0E6620(float *out, float sample, float next);
extern void *func_07B5A8(char *record, int index, int count);

static __inline__ float sample_range(Range range)
{
    return range.min + (range.max - range.min) * ((float)rand() * 4.656612873077393e-10f);
}

void func_0C2218(float frame_offset, int emitter, float frame_time, Config *config, int count)
{
    int allocated;
    Particle *particle, *end;
    float direction[3];
    float speed, lifetime, value, spread, rotation_scale, angle, angular_step;
    float seed, quotient, c, s;
    const float step = 0.033333335f;

    while (count > 0) {
        particle = func_07B5A8((char *)&allocated, emitter, count);
        if (allocated == 0)
            break;
        end = particle + allocated;
        for (; particle != end; ++particle) {
            speed = sample_range(config->speed);
            lifetime = sample_range(config->lifetime);
            value = sample_range(config->field_10);
            spread = ((float)rand() * 4.6566123179658803e-10f) * config->spread;
            rotation_scale = sample_range(config->rotation_scale);
            angle = ((float)rand() * 4.656612873077393e-10f) * 6.2831855f - 3.1415927f;
            angular_step = sample_range(config->angular_speed);
            angular_step *= (float)(1 - (rand() & 2));
            seed = (float)rand();
            quotient = (float)(int)(seed * 7.826379e-06f);
            func_0E6620(direction, seed, fabsf((seed - quotient * 127773.0f) * 16807.0f - quotient * 2836.0f));

            particle->age = 0;
            particle->decay = 1.0f / lifetime;
            particle->position[0] = config->position[0] + direction[0] * spread;
            particle->position[1] = config->position[1] + direction[1] * spread;
            particle->position[2] = config->position[2] + direction[2] * spread;
            speed *= step;
            particle->velocity[0] = speed * direction[0];
            particle->velocity[1] = speed * direction[1];
            particle->velocity[2] = speed * direction[2];
            particle->acceleration = config->acceleration * step * step;
            particle->color = config->color;
            particle->field_28 = value;

            c = cosf(angle);
            s = sqrtf(1.0f - c * c);
            if (angle < 0.0f)
                s = -s;
            particle->rotation[0] = rotation_scale * c;
            particle->rotation[1] = rotation_scale * s;

            angular_step *= step;
            c = cosf(angular_step);
            s = sqrtf(1.0f - c * c);
            if (angular_step < 0.0f)
                s = -s;
            particle->angular_step[1] = s;
            particle->angular_step[0] = c;
        }
        count -= allocated;
    }
}
