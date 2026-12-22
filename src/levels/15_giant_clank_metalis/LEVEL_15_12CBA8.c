/* RAC5 role
 * Symbol: func_12CBA8
 * Name: EmitSegmentParticles
 * Kind: descriptive
 * Subsystem: Particles / Emitters
 * Confidence: high
 * Behavior: Fills an emitter with the requested number of particles, asking
 *   for blocks until the request is met or no block is available. Each
 *   particle starts at a point of the segment between two end points chosen by
 *   the running time, moved by a random radius along a random direction whose
 *   height lies inside a given range and which is turned by the source matrix.
 *   It receives a random size, life, speed and brightness; the color is the
 *   style color scaled by the brightness, and the start age is staggered by a
 *   fixed step.
 * Evidence: func_07B5A8 is the shared particle allocator and func_0EA938 the
 *   product of a 3 by 3 matrix and a vector. The particle and style layouts
 *   are those of the neighbouring emitters at 0x12C008 and 0x12C610, and the
 *   random step uses the constants 127773, 16807 and 2836 of the known Park
 *   and Miller generator.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x12CBA8, LEVEL_21.REL + 0x12CBA8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x12CBA8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float m[9];
} Matrix3;

typedef struct {
    float size_min_00;
    float size_max_04;
    float life_min_08;
    float life_max_0C;
    float speed_min_10;
    float speed_max_14;
    float bright_min_18;
    float bright_max_1C;
    unsigned int pad_20;
    unsigned int color_24;
} Style;

typedef struct {
    Vec3 start_00;
    Vec3 end_0C;
    float radius_min_18;
    float radius_max_1C;
    float up_min_20;
    float up_max_24;
    Matrix3 *matrix_28;
    Style *style_2C;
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

extern int rand(void);
extern float fabsf(float x);
extern float cosf(float x);
extern float sqrtf(float x);
extern Particle *func_07B5A8(int *count, void *emitter, int wanted);
extern void func_0EA938(Vec3 *out, const Matrix3 *matrix, const Vec3 *v);

static __inline__ float NextSeed(float seed)
{
    float q = (float)(int)(seed * 7.826379260222893e-06f);

    return fabsf((seed - q * 127773.0f) * 16807.0f - q * 2836.0f);
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

void func_12CBA8(void *emitter, Source *source, int requested, float start, float step)
{
    int count;
    Style *style = source->style_2C;
    float radius_min = source->radius_min_18;
    float radius_step = (source->radius_max_1C - radius_min) * 4.656612873077393e-10f;
    float size_min = style->size_min_00;
    float size_step = (style->size_max_04 - size_min) * 4.656612873077393e-10f;
    float life_min = style->life_min_08;
    float life_step = (style->life_max_0C - life_min) * 4.656612873077393e-10f;
    float speed_min = style->speed_min_10;
    float speed_step = (style->speed_max_14 - speed_min) * 4.656612873077393e-10f;
    float bright_min = style->bright_min_18;
    float bright_step = (style->bright_max_1C - bright_min) * 4.656612873077393e-10f;
    float up_min = source->up_min_20;
    float up_step = (source->up_max_24 - up_min) * 4.656612873077393e-10f;
    float red = (float)(style->color_24 & 0xFF);
    float green = (float)((style->color_24 >> 8) & 0xFF);
    float blue = (float)((style->color_24 >> 16) & 0xFF);
    unsigned int alpha = style->color_24 >> 24;
    float x = source->start_00.x;
    float y = source->start_00.y;
    float z = source->start_00.z;
    float span_x = source->end_0C.x - x;
    float span_y = source->end_0C.y - y;
    float span_z = source->end_0C.z - z;
    Matrix3 *matrix = source->matrix_28;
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
            float up = up_min + up_step * seed_up;
            float angle = seed_angle * 2.925836239953128e-09f + -3.1415927410125732f;
            float cosine;
            float sine;
            float radial;
            float rate;
            float position_x;
            float position_y;
            float position_z;
            float velocity_x;
            float velocity_y;
            float velocity_z;
            float offset_x;
            float offset_y;
            float offset_z;
            Vec3 local;
            Vec3 direction;

            seed = seed_angle;
            cosine = cosf(angle);
            sine = Sqrt(1.0f - cosine * cosine);
            if (angle < 0.0f)
                sine = -sine;
            radial = Sqrt(1.0f - up * up);
            local.x = cosine * radial;
            local.y = sine * radial;
            local.z = up;
            func_0EA938(&direction, matrix, &local);
            rate = 1.0f / life;
            offset_x = direction.x * radius;
            velocity_x = direction.x * speed;
            position_x = x + span_x * time + offset_x;
            offset_y = direction.y * radius;
            velocity_y = direction.y * speed;
            position_y = y + span_y * time + offset_y;
            offset_z = direction.z * radius;
            velocity_z = direction.z * speed;
            position_z = z + span_z * time + offset_z;
            particle->size_24 = size;
            particle->style_28 = style;
            particle->rate_04 = rate;
            Set(&particle->position_08, position_x, position_y, position_z);
            Set(&particle->velocity_14, velocity_x, velocity_y, velocity_z);
            particle->age_00 = 1.0f - time * rate;
            particle->color_20 = (alpha << 24) | ((int)(bright * blue) << 16) | ((int)(bright * green) << 8)
                                 | (int)(bright * red);
            time += step;
        }
        requested -= count;
    } while (requested > 0);
}
