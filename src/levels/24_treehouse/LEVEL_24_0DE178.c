/* RAC5 role
 * Symbol: func_0DE178
 * Name: EmitLineParticles
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Emits a number of particles along the line from the source
 *   position to its target. The age of a particle also gives its place on the
 *   line. Size, life, speed and brightness are drawn from the ranges of the
 *   settings record. The start direction has a random height between two
 *   limits and a random angle, and is turned by the matrix of the source. The
 *   record receives the end position after a full life with gravity, the
 *   travel back to the start, the remaining life, its rate, the drop and the
 *   color scaled by the brightness.
 * Evidence: func_090580 is the shared allocator of particle records and
 *   func_11B7A0 multiplies a vector by a matrix. The constants 16807, 127773
 *   and 2836 are a minimal standard random generator seeded by rand.
 *   LEVEL_01:0E61E8 fills the same record from a sphere.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0DE178; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0DE178 */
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
    float shade_min;
    float shade_max;
    float gravity;
    unsigned int color;
} Settings;

typedef struct {
    Vec3 position;
    Vec3 target;
    float radius_min;
    float radius_max;
    float up_min;
    float up_max;
    float *matrix;
    Settings *settings;
} Source;

typedef struct {
    float age;
    float rate;
    Vec3 end;
    Vec3 travel;
    unsigned int color;
    float size;
    float drop;
} Particle;

extern int rand(void);
extern float cosf(float angle);
extern float sqrtf(float value);
extern float fabsf(float value);
extern void func_11B7A0(Vec3 *out, float *matrix, Vec3 *in);
extern Particle *func_090580(int *count, int emitter, int wanted);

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

void func_0DE178(int emitter, Source *source, int wanted, float start, float step)
{
    Settings *settings = source->settings;
    float radius_min = source->radius_min;
    float radius_range = (source->radius_max - radius_min) * 4.656613e-10f;
    float size_min = settings->size_min;
    float size_range = (settings->size_max - size_min) * 4.656613e-10f;
    float life_min = settings->life_min;
    float life_range = (settings->life_max - life_min) * 4.656613e-10f;
    float speed_min = settings->speed_min;
    float speed_range = (settings->speed_max - speed_min) * 4.656613e-10f;
    float shade_min = settings->shade_min;
    float shade_range = (settings->shade_max - shade_min) * 4.656613e-10f;
    float up_min = source->up_min;
    float up_range = (source->up_max - up_min) * 4.656613e-10f;
    float red = settings->color & 0xFF;
    float green = (settings->color >> 8) & 0xFF;
    float blue = (settings->color >> 16) & 0xFF;
    unsigned int alpha = settings->color >> 24;
    float phase = start;
    float gravity = source->settings->gravity;
    float x = source->position.x;
    float y = source->position.y;
    float z = source->position.z;
    float along_x = source->target.x - x;
    float along_y = source->target.y - y;
    float along_z = source->target.z - z;
    float *matrix = source->matrix;
    float seed = rand();
    int granted;
    Particle *particle;
    Particle *end;

    do {
        particle = func_090580(&granted, emitter, wanted);
        if (granted == 0)
            return;
        end = particle + granted;
        for (; particle != end; particle++) {
            float radius = radius_min + radius_range * seed;
            float size_seed = NextSeed(seed);
            float size = size_min + size_range * size_seed;
            float life_seed = NextSeed(size_seed);
            float life = life_min + life_range * life_seed;
            float speed_seed = NextSeed(life_seed);
            float speed = speed_min + speed_range * speed_seed;
            float shade_seed = NextSeed(speed_seed);
            float shade = shade_min + shade_range * shade_seed;
            float up_seed = NextSeed(shade_seed);
            float up = up_min + up_range * up_seed;
            float angle_seed = NextSeed(up_seed);
            float angle = angle_seed * 2.9258362e-09f + -3.1415927f;
            float cosine;
            float sine;
            float across;
            Vec3 local;
            Vec3 direction;
            float px, py, pz;
            float vx, vy, vz;
            float rate;
            float drop;

            seed = angle_seed;
            cosine = cosf(angle);
            sine = Sqrt(1.0f - cosine * cosine);
            if (angle < 0.0f) {
                sine = -sine;
            }
            across = Sqrt(1.0f - up * up);
            local.x = cosine * across;
            local.y = sine * across;
            local.z = up;
            func_11B7A0(&direction, matrix, &local);
            rate = 1.0f / life;
            px = x + along_x * phase + direction.x * radius;
            py = y + along_y * phase + direction.y * radius;
            pz = z + along_z * phase + direction.z * radius;
            vx = direction.x * speed;
            vy = direction.y * speed;
            vz = direction.z * speed;
            drop = gravity * -0.5f * life * life;
            Set(&particle->end, px + vx * life, py + vy * life + drop, pz + vz * life);
            Set(&particle->travel, -vx * life, -vy * life - (drop + drop), -vz * life);
            particle->age = 1.0f - phase * rate;
            particle->rate = rate;
            particle->size = size;
            particle->drop = drop;
            particle->color = alpha << 24 | (int)(shade * blue) << 16 | (int)(shade * green) << 8 | (int)(shade * red);
            phase += step;
        }
        wanted -= granted;
    } while (wanted > 0);
}
