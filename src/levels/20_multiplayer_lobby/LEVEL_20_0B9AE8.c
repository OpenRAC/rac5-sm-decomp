/* RAC5 role
 * Symbol: func_0B9AE8
 * Name: EmitSphereBurst
 * Kind: descriptive
 * Subsystem: Particles
 * Confidence: medium
 * Behavior: Emits a burst of particles around a point. For every particle it
 *   draws a start radius, a size, a lifetime, a speed, a brightness and a
 *   random direction from the ranges of the effect. The record gets the rate
 *   of the lifetime, the end point of the flight including the drop caused by
 *   gravity, the travel back to the start, the shaded color, the size and the
 *   drop. Each particle starts a fixed step earlier or later than the one
 *   before it. The buffer is requested again until all wanted particles are
 *   written or no room is left.
 * Evidence: func_075968 is the named routine PAR_Emit, which returns room
 *   for a number of 0x2C byte records. The constants are those of the shared
 *   random generator, scaled to one, two and two pi. cosf and sqrtf build the
 *   direction from an angle and a height.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0B9AE8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0B9AE8 */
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
    float radius_min;
    float radius_max;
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
extern Particle *func_075968(int *count, int emitter, int wanted);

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

void func_0B9AE8(int emitter, Source *source, int wanted, float start, float step)
{
    float radius_min = source->radius_min;
    float radius_range = (source->radius_max - radius_min) * 4.656613e-10f;
    float size_min = source->settings->size_min;
    float size_range = (source->settings->size_max - size_min) * 4.656613e-10f;
    float life_min = source->settings->life_min;
    float life_range = (source->settings->life_max - life_min) * 4.656613e-10f;
    float speed_min = source->settings->speed_min;
    float speed_range = (source->settings->speed_max - speed_min) * 4.656613e-10f;
    float shade_min = source->settings->shade_min;
    float shade_range = (source->settings->shade_max - shade_min) * 4.656613e-10f;
    float red = source->settings->color & 0xFF;
    float green = source->settings->color >> 8 & 0xFF;
    float blue = source->settings->color >> 16 & 0xFF;
    unsigned int alpha = source->settings->color >> 24;
    float gravity = source->settings->gravity;
    float x = source->position.x;
    float y = source->position.y;
    float z = source->position.z;
    float phase = start;
    float seed = rand();

    while (wanted > 0) {
        int count;
        Particle *list = func_075968(&count, emitter, wanted);
        Particle *particle;
        Particle *end;

        if (count == 0) {
            break;
        }
        end = list + count;
        for (particle = list; particle != end; particle++) {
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
            float up = up_seed * 9.313226e-10f + -1.0f;
            float angle_seed = NextSeed(up_seed);
            float angle = angle_seed * 2.9258362e-09f + -3.1415927f;
            float cosine;
            float sine;
            float across;
            float dx, dy;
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
            dx = cosine * across;
            dy = sine * across;
            px = x + dx * radius;
            py = y + dy * radius;
            pz = z + up * radius;
            vx = dx * speed;
            vy = dy * speed;
            vz = up * speed;
            rate = 1.0f / life;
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
        wanted -= count;
    }
}
