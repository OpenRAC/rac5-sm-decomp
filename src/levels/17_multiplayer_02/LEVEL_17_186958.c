/* RAC5 role
 * Symbol: func_186958
 * Name: EmitBurstParticles
 * Kind: descriptive
 * Subsystem: Particles / Emitters
 * Confidence: high
 * Behavior: Emits up to the wanted number of particles around the point of a
 *   burst record. Each particle gets a random direction, distance, size, life,
 *   speed and one more random value from a cheap seed generator that rand
 *   starts. Its position is the center plus the direction times the distance,
 *   its velocity the direction times the speed, and its remaining life is
 *   reduced by a phase that grows by the given step from one particle to the
 *   next. It stops when the particle pool grants no more.
 * Evidence: func_088C08 is PAR_Emit and returns a list and the granted
 *   count. The generator uses the multiplier 16807 with the constants 127773
 *   and 2836, cosf and sqrtf build a unit direction from an angle and a
 *   height, and callers pass a burst record that they fill themselves. The
 *   meaning of the last random value and of the fixed value copied from the
 *   settings is not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x186958; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x186958 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float size_min;
    float size_max;
    float life_min;
    float life_max;
    float speed_min;
    float speed_max;
    float drag;
    float turn_min;
    float turn_max;
    unsigned int color;
} BurstConfig;

typedef struct {
    Vec3 position;
    float radius_min;
    float radius_max;
    float unk_14;
    float height;
    BurstConfig *config;
} Burst;

typedef struct {
    float left;
    float rate;
    Vec3 position;
    Vec3 velocity;
    unsigned int color;
    float size;
    float drag;
    float turn;
    int texture;
} Particle;

extern int rand(void);
extern float cosf(float angle);
extern float fabsf(float value);
extern float sqrtf(float value);
extern Particle *func_088C08(int *granted, int emitter, int wanted);

static __inline__ float Sqrt(float value)
{
    return sqrtf(value);
}

static __inline__ float NextSeed(float seed)
{
    float k = (float)(int)(seed * 7.826379e-06f);

    return fabsf((seed - k * 127773.0f) * 16807.0f - k * 2836.0f);
}

static __inline__ void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void func_186958(int emitter, int texture, const Burst *burst, int wanted, float start, float step)
{
    const BurstConfig *config = burst->config;
    float radius_min = burst->radius_min;
    float radius_range = (burst->radius_max - radius_min) * 4.656613e-10f;
    float size_min = config->size_min;
    float size_range = (config->size_max - size_min) * 4.656613e-10f;
    float life_min = config->life_min;
    float life_range = (config->life_max - life_min) * 4.656613e-10f;
    float speed_min = config->speed_min;
    float speed_range = (config->speed_max - speed_min) * 4.656613e-10f;
    float height_min = -burst->height;
    float height_range = (burst->height + burst->height) * 4.656613e-10f;
    float turn_min = config->turn_min;
    float turn_range = (config->turn_max - turn_min) * 4.656613e-10f;
    float drag = config->drag;
    unsigned int color = config->color;
    float x = burst->position.x;
    float y = burst->position.y;
    float z = burst->position.z;
    float phase = start;
    float seed = rand();
    int granted;
    Particle *first;

    while (wanted > 0 && (first = func_088C08(&granted, emitter, wanted), granted != 0)) {
        Particle *particle = first;
        Particle *end = first + granted;

        for (; particle != end; particle++) {
            float seed1, seed2, seed3, seed4, seed5, seed6;
            float radius;
            float size;
            float life;
            float speed;
            float height;
            float angle;
            float turn;
            float cosine;
            float sine;
            float flat;
            float dx;
            float dz;

            seed1 = NextSeed(seed);
            radius = radius_min + radius_range * seed1;
            seed2 = NextSeed(seed1);
            size = size_min + size_range * seed2;
            seed3 = NextSeed(seed2);
            life = life_min + life_range * seed3;
            seed4 = NextSeed(seed3);
            speed = speed_min + speed_range * seed4;
            seed5 = NextSeed(seed4);
            height = height_min + height_range * seed5;
            seed6 = NextSeed(seed5);
            angle = seed6 * 2.9258362e-09f + -3.1415927f;
            seed = NextSeed(seed6);
            turn = turn_min + turn_range * seed;
            cosine = cosf(angle);
            sine = Sqrt(1.0f - cosine * cosine);
            if (angle < 0.0f)
                sine = -sine;
            flat = Sqrt(1.0f - height * height);
            dx = cosine * flat;
            dz = sine * flat;
            Set(&particle->position, x + dx * radius, y + height * radius, z + dz * radius);
            particle->drag = drag;
            particle->color = color;
            particle->size = size;
            particle->rate = 1.0f / life;
            Set(&particle->velocity, dx * speed, height * speed, dz * speed);
            particle->turn = turn;
            particle->texture = texture;
            particle->left = 1.0f - phase * particle->rate;
            phase += step;
        }
        wanted -= granted;
    }
}
