/* RAC5 role
 * Symbol: func_1732B0
 * Name: EmitConeParticles
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Emits the wanted number of particles from an emitter. Start
 *   distance, size, lifetime, speed and angle from the axis are drawn from
 *   ranges with a running random value; each record gets its age, rate,
 *   position, velocity, a centre that moves along the axis, its size and its
 *   drift. The start phase advances by a fixed step for each particle and
 *   nothing is returned.
 * Evidence: func_08D018 hands out runs of 52-byte records and their count,
 *   func_112898 turns an axis, a spread and an angle into a direction, and the
 *   constants 16807, 127773 and 2836 are those of a common random number step.
 *   The effect that uses the emitter is not named by this code.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x1732B0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x1732B0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float size_min;
    float pad_04;
    float life_min;
    float pad_0C;
    float speed_min;
    float pad_14;
    float drift;
    char pad_1C[0x10];
    float size_range;
    float life_range;
    float speed_range;
} Settings;

typedef struct {
    char pad_00[0x18];
    Vec3 axis;
    Vec3 position;
} Origin;

typedef struct {
    char pad_00[0x14];
    Origin *origin;
    char pad_18[8];
    Settings *settings;
} Emitter;

typedef struct {
    float start_min;
    float pad_04;
    float spread_min;
    float pad_0C;
    float start_range;
    float spread_range;
} Shape;

typedef struct {
    float age;
    float rate;
    Vec3 position;
    Vec3 velocity;
    Vec3 center;
    float size;
    float drift;
} Particle;

extern int rand(void);
extern float fabsf(float value);
extern Particle *func_08D018(int *count, Emitter *emitter, int wanted);
extern void func_112898(float *out, float *axis, float spread, float angle);

static inline float NextSeed(float seed)
{
    float k = (float)(int)(seed * 7.826379e-06f);

    return fabsf((seed - k * 127773.0f) * 16807.0f - k * 2836.0f);
}

static inline void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void func_1732B0(Emitter *emitter, Shape *shape, int wanted, float start, float step)
{
    float start_min = shape->start_min;
    float start_range = shape->start_range;
    float size_min = emitter->settings->size_min;
    float size_range = emitter->settings->size_range;
    float life_min = emitter->settings->life_min;
    float life_range = emitter->settings->life_range;
    float speed_min = emitter->settings->speed_min;
    float speed_range = emitter->settings->speed_range;
    float spread_min = shape->spread_min;
    float spread_range = shape->spread_range;
    float drift = emitter->settings->drift;
    float x = emitter->origin->position.x;
    float y = emitter->origin->position.y;
    float z = emitter->origin->position.z;
    float ax = emitter->origin->axis.x;
    float ay = emitter->origin->axis.y;
    float az = emitter->origin->axis.z;
    float phase = start;
    float seed = rand();
    int count;
    Particle *particle;
    Particle *end;

    do {
        particle = func_08D018(&count, emitter, wanted);
        if (count == 0)
            return;
        end = particle + count;
        for (; particle != end; particle++) {
            float offset = start_min + start_range * seed;
            float size_seed = NextSeed(seed);
            float size = size_min + size_range * size_seed;
            float life_seed = NextSeed(size_seed);
            float life = life_min + life_range * life_seed;
            float speed_seed = NextSeed(life_seed);
            float speed = speed_min + speed_range * speed_seed;
            float spread_seed = NextSeed(speed_seed);
            float spread = spread_min + spread_range * spread_seed;
            float angle_seed = NextSeed(spread_seed);
            float angle = angle_seed * 2.9258362e-09f + -3.1415927f;
            Vec3 dir;
            float px, py, pz;
            float vx, vy, vz;
            float rate;
            float moved;

            seed = NextSeed(angle_seed);
            func_112898(&dir.x, &emitter->origin->axis.x, spread, angle);
            rate = 1.0f / life;
            vx = dir.x * speed;
            vy = dir.y * speed;
            vz = dir.z * speed;
            px = x + dir.x * offset;
            py = y + dir.y * offset;
            pz = z + dir.z * offset;
            moved = phase * drift;
            Set(&particle->position, px + vx * phase, py + vy * phase, pz + vz * phase);
            particle->size = size;
            particle->drift = moved;
            Set(&particle->velocity, vx, vy, vz);
            particle->age = 1.0f - phase * rate;
            particle->rate = rate;
            Set(&particle->center, x + ax * moved, y + ay * moved, z + az * moved);
            phase += step;
        }
        wanted -= count;
    } while (wanted > 0);
}
