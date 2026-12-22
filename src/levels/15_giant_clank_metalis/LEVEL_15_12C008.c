/* RAC5 role
 * Symbol: func_12C008
 * Name: EmitSphereBurst
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Adds a requested number of particles to a pool. The source
 *   record gives a center, a radius range and a style; the style gives ranges
 *   for size, life, speed and brightness and a color. Every particle starts on
 *   a random direction at a random distance from the center and moves outward
 *   along it; its color is the style color scaled by the brightness, its rate
 *   is one over its life, and its age is set back by a start time that grows
 *   by a fixed step for each particle. It stops when the pool gives no more
 *   records.
 * Evidence: func_07B5A8 returns a run of free particle records and their
 *   count; the random values follow the minimal standard generator (16807,
 *   127773, 2836). The names of the size and age fields are inferred from
 *   their use here.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x12C008, LEVEL_21.REL + 0x12C008; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x12C008 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float size_min_00;
    float size_max_04;
    float life_min_08;
    float life_max_0C;
    float speed_min_10;
    float speed_max_14;
    float bright_min_18;
    float bright_max_1C;
    char pad_20[4];
    unsigned int color_24;
} Style;

typedef struct {
    Vec3 center_00;
    float radius_min_0C;
    float radius_max_10;
    Style *style_14;
} Source;

typedef struct {
    float age_00;
    float rate_04;
    Vec3 position_08;
    Vec3 velocity_14;
    unsigned int color_20;
    float size_24;
    Style *style_28;
} Particle;

extern float cosf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);
extern int rand(void);
extern Particle *func_07B5A8(int *got, void *pool, int want);

static __inline__ float NextSeed(float seed)
{
    float q = (float)(int)(seed * 7.826379260222893e-06f);

    return fabsf((seed - q * 127773.0f) * 16807.0f - q * 2836.0f);
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Scale(Vec3 *out, float x, float y, float z, float s)
{
    out->x = x * s;
    out->y = y * s;
    out->z = z * s;
}

void func_12C008(void *emitter, Source *source, int requested, float start, float step)
{
    int count;
    Style *style = source->style_14;
    float radius_min = source->radius_min_0C;
    float radius_step = (source->radius_max_10 - radius_min) * 4.656612873077393e-10f;
    float size_min = style->size_min_00;
    float size_step = (style->size_max_04 - size_min) * 4.656612873077393e-10f;
    float life_min = style->life_min_08;
    float life_step = (style->life_max_0C - life_min) * 4.656612873077393e-10f;
    float speed_min = style->speed_min_10;
    float speed_step = (style->speed_max_14 - speed_min) * 4.656612873077393e-10f;
    float bright_min = style->bright_min_18;
    float bright_step = (style->bright_max_1C - bright_min) * 4.656612873077393e-10f;
    float red = (float)(style->color_24 & 0xFF);
    float green = (float)((style->color_24 >> 8) & 0xFF);
    float blue = (float)((style->color_24 >> 16) & 0xFF);
    unsigned int alpha = style->color_24 >> 24;
    float x = source->center_00.x;
    float y = source->center_00.y;
    float z = source->center_00.z;
    float time = start;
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
            float seed_up = NextSeed(seed_bright);
            float seed_angle = NextSeed(seed_up);
            float radius = radius_min + radius_step * seed;
            float size = size_min + size_step * seed_size;
            float life = life_min + life_step * seed_life;
            float speed = speed_min + speed_step * seed_speed;
            float bright = bright_min + bright_step * seed_bright;
            float up = seed_up * 9.313225746154785e-10f + -1.0f;
            float angle = seed_angle * 2.925836239953128e-09f + -3.1415927410125732f;
            float cosine;
            float sine;
            float radial;
            float dx;
            float dy;
            float rate;

            seed = seed_angle;
            cosine = cosf(angle);
            sine = Sqrt(1.0f - cosine * cosine);
            if (angle < 0.0f)
                sine = -sine;
            radial = Sqrt(1.0f - up * up);
            dx = cosine * radial;
            dy = sine * radial;
            rate = 1.0f / life;
            particle->rate_04 = rate;
            particle->position_08.x = x + dx * radius;
            particle->position_08.y = y + dy * radius;
            particle->position_08.z = z + up * radius;
            Scale(&particle->velocity_14, dx, dy, up, speed);
            particle->age_00 = 1.0f - time * rate;
            particle->color_20 = (alpha << 24) | ((int)(bright * blue) << 16) | ((int)(bright * green) << 8) | (int)(bright * red);
            particle->size_24 = size;
            particle->style_28 = style;
            time += step;
        }
        requested -= count;
    } while (requested > 0);
}
