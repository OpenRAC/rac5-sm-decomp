/* USA LEVEL_15 / LEVEL_21:0FB228, measured with gnu-ee-trial-divpad.
 * Linked 1212/1228 bytes; 293 differing words at fixed offsets, first word at +0x0.
 * Reopen with evidence for the generator's coefficient and range lifetimes across the nested loops.
 */

/* USA LEVEL_15.REL and LEVEL_21.REL:0x0FB228. Emits particles at sampled positions and velocities. */
typedef struct {
    float min, max;
} Range;

typedef struct {
    Range field_00, lifetime, velocity;
    unsigned int field_18;
} ParticleParams;

typedef struct {
    float position[3];
    Range spread;
    ParticleParams *particle;
    unsigned int field_18;
} Config;

typedef struct {
    unsigned int age;
    float decay;
    float position[3];
    float velocity[3];
    float field_20;
    unsigned int field_24;
    unsigned char phase;
    unsigned char unknown_29[3];
    unsigned int field_2C;
} Particle;

extern int rand(void);
extern float fabsf(float);
extern float cosf(float);
extern float sqrtf(float);
extern void *func_07B5A8(char *record, int index, int count);

static __inline__ float advance(float state)
{
    float quotient = (float)(int)(state * 7.826379e-06f);
    return fabsf((state - quotient * 127773.0f) * 16807.0f - quotient * 2836.0f);
}

void func_0FB228(float frame_offset, int emitter, float frame_time, Config *config, int count)
{
    float x = config->position[0], y = config->position[1], z = config->position[2];
    float spread_min = config->spread.min;
    float value_min = config->particle->field_00.min;
    float lifetime_min = config->particle->lifetime.min;
    float velocity_min = config->particle->velocity.min;
    unsigned int field_24 = config->particle->field_18;
    unsigned int field_2C = config->field_18;
    const float random_scale = 4.656612873077393e-10f;
    float spread_step = (config->spread.max - spread_min) * random_scale;
    float value_step = (config->particle->field_00.max - value_min) * random_scale;
    float lifetime_step = (config->particle->lifetime.max - lifetime_min) * random_scale;
    float velocity_step = (config->particle->velocity.max - velocity_min) * random_scale;
    float seed = (float)rand();
    int allocated;
    Particle *particle, *end;

    while (count > 0) {
        particle = func_07B5A8((char *)&allocated, emitter, count);
        if (allocated == 0)
            break;
        end = particle + allocated;
        for (; particle != end; ++particle) {
            float spread, value, lifetime, velocity, dz, angle, dx, dy, xy;
            float phase;

            spread = spread_min + spread_step * seed;
            seed = advance(seed);
            value = value_min + value_step * seed;
            seed = advance(seed);
            lifetime = lifetime_min + lifetime_step * seed;
            seed = advance(seed);
            velocity = velocity_min + velocity_step * seed;
            seed = advance(seed);
            dz = seed * 9.313225746154785e-10f - 1.0f;
            seed = advance(seed);
            angle = seed * 2.925836239953128e-09f - 3.1415927f;
            seed = advance(seed);
            phase = (float)((int)(seed * 2.98023223876953125e-08f) & 63);

            dx = cosf(angle);
            dy = sqrtf(1.0f - dx * dx);
            if (angle < 0.0f)
                dy = -dy;
            xy = sqrtf(1.0f - dz * dz);
            particle->age = 0;
            dy *= xy;
            dx *= xy;
            particle->field_20 = value;
            particle->field_24 = field_24;
            particle->field_2C = field_2C;
            particle->decay = 1.0f / lifetime;
            particle->velocity[2] = dz * velocity;
            particle->position[1] = y + dy * spread;
            particle->position[0] = x + dx * spread;
            particle->position[2] = z + dz * spread;
            particle->velocity[0] = dx * velocity;
            particle->velocity[1] = dy * velocity;
            particle->phase = (unsigned char)(int)phase;
        }
        count -= allocated;
    }
}
