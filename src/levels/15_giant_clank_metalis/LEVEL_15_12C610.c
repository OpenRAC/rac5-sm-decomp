/* RAC5 role
 * Symbol: func_12C610
 * Name: EmitConeParticles
 * Kind: descriptive
 * Subsystem: Particles / Emission
 * Confidence: high
 * Behavior: Fills up to the requested number of pooled particles from one
 *   burst. Each particle takes a random start distance, size, lifetime, speed
 *   and brightness within the ranges of the burst and its style, and a random
 *   direction inside the cone around the burst axis. Position and remaining
 *   life are advanced by the age of the particle, which grows by one step per
 *   particle, and the colour is the style colour scaled by the brightness. It
 *   stops when the pool gives no more records.
 * Evidence: func_07B5A8 is PAR_Emit and returns a run of records with their
 *   count, func_0E6C80 turns a cosine and an angle into a direction around an
 *   axis, and rand seeds the 16807 float generator. The caller, a trail
 *   update, passes the burst, the count, the first age and the time step.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x12C610, LEVEL_21.REL + 0x12C610; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x12C610 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Style {
    float size_low;
    float size_high;
    float life_low;
    float life_high;
    float speed_low;
    float speed_high;
    float bright_low;
    float bright_high;
    int pad20;
    unsigned int colour;
} Style;

typedef struct Burst {
    Vec3 position;
    float start_low;
    float start_high;
    Vec3 axis;
    float cone;
    Style *style;
} Burst;

typedef struct Particle {
    float life;
    float decay;
    Vec3 position;
    Vec3 velocity;
    unsigned int colour;
    float size;
    Style *style;
} Particle;

extern int rand(void);
extern float fabsf(float x);
extern Particle *func_07B5A8(int *count, int emitter, int requested);
extern void func_0E6C80(Vec3 *out, Vec3 *axis, float cosine, float angle);

static inline void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* One step of the 16807 minimal random generator, on a float seed. */
static inline float NextSeed(float seed)
{
    float q = (float)(int)(seed * 7.826379260222893e-06f);

    return fabsf((seed - q * 127773.0f) * 16807.0f - q * 2836.0f);
}

void func_12C610(int emitter, Burst *burst, int requested, float age, float step)
{
    Vec3 direction;
    int count;
    Style *style = burst->style;
    float start_low = burst->start_low;
    float start_step = (burst->start_high - start_low) * 4.656612873077393e-10f;
    float size_low = style->size_low;
    float size_step = (style->size_high - size_low) * 4.656612873077393e-10f;
    float life_low = style->life_low;
    float life_step = (style->life_high - life_low) * 4.656612873077393e-10f;
    float speed_low = style->speed_low;
    float speed_step = (style->speed_high - speed_low) * 4.656612873077393e-10f;
    float bright_low = style->bright_low;
    float bright_step = (style->bright_high - bright_low) * 4.656612873077393e-10f;
    float cone_low = burst->cone;
    float cone_step = (1.0f - cone_low) * 4.656612873077393e-10f;
    float red = (float)(style->colour & 0xFF);
    float green = (float)((style->colour >> 8) & 0xFF);
    float blue = (float)((style->colour >> 16) & 0xFF);
    unsigned int alpha = style->colour >> 24;
    float time = age;
    float origin_x = burst->position.x;
    float origin_y = burst->position.y;
    float origin_z = burst->position.z;
    float seed = (float)rand();

    do {
        Particle *particle = func_07B5A8(&count, emitter, requested);
        Particle *end;

        if (count == 0)
            break;
        end = particle + count;
        for (; particle != end; particle++) {
            float seed_size = NextSeed(seed);
            float seed_life = NextSeed(seed_size);
            float seed_speed = NextSeed(seed_life);
            float seed_bright = NextSeed(seed_speed);
            float seed_cone = NextSeed(seed_bright);
            float seed_angle = NextSeed(seed_cone);
            float start = start_low + start_step * seed;
            float size = size_low + size_step * seed_size;
            float life = life_low + life_step * seed_life;
            float speed = speed_low + speed_step * seed_speed;
            float bright = bright_low + bright_step * seed_bright;
            float decay;
            float position_x;
            float position_y;
            float position_z;
            float velocity_x;
            float velocity_y;
            float velocity_z;

            func_0E6C80(&direction, &burst->axis, cone_low + cone_step * seed_cone,
                        -3.1415927f + 2.925836239953128e-09f * seed_angle);
            seed = seed_angle;
            velocity_x = direction.x * speed;
            velocity_y = direction.y * speed;
            velocity_z = direction.z * speed;
            position_x = origin_x + direction.x * start + velocity_x * time;
            position_y = origin_y + direction.y * start + velocity_y * time;
            position_z = origin_z + direction.z * start + velocity_z * time;
            decay = 1.0f / life;
            particle->size = size;
            particle->style = style;
            particle->decay = decay;
            Set(&particle->position, position_x, position_y, position_z);
            Set(&particle->velocity, velocity_x, velocity_y, velocity_z);
            particle->life = 1.0f - time * decay;
            particle->colour = (alpha << 24) | ((int)(bright * blue) << 16) | ((int)(bright * green) << 8)
                             | (int)(bright * red);
            time += step;
        }
        requested -= count;
    } while (requested > 0);
}
