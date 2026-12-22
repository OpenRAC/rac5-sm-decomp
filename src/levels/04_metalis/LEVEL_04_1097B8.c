/* RAC5 role
 * Symbol: func_1097B8
 * Name: EmitFanParticles
 * Kind: descriptive
 * Subsystem: Particles / Emitters
 * Confidence: high
 * Behavior: Fills an emitter with the requested number of particles, asking
 *   for blocks until the request is met or no block is available. For each
 *   particle it draws a distance, size, life, speed and growth inside the
 *   ranges of the source and its style, and two angles inside a yaw and a
 *   pitch limit; with the probability given by the source the direction points
 *   forward, otherwise backward. The direction is turned by the 3 by 3 matrix
 *   of the source, and the start age is staggered by a fixed step.
 * Evidence: func_09A760 is the shared particle allocator and func_131DE8 the
 *   product of a 3 by 3 matrix and a vector. The random step uses the
 *   constants 127773, 16807 and 2836 of the known Park and Miller generator,
 *   with the C library random number as its seed. The names of the drag and
 *   growth fields are guesses from their place in the record.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1097B8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1097B8 */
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
    float drag_18;
    float growth_min_1C;
    float growth_max_20;
    unsigned int color_24;
} Style;

typedef struct {
    Matrix3 matrix_00;
    Vec3 position_24;
    float distance_min_30;
    float distance_max_34;
    float yaw_38;
    float pitch_3C;
    float gravity_40;
    float front_44;
    Style *style_48;
} Source;

typedef struct {
    float age_00;
    float rate_04;
    Vec3 position_08;
    Vec3 velocity_14;
    unsigned int color_20;
    float size_24;
    float drag_28;
    float growth_2C;
    float gravity_30;
} Particle;

extern float cosf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);
extern int rand(void);
extern void *memset(void *out, int value, unsigned int size);
extern Particle *func_09A760(int *got, void *pool, int want);
extern void func_131DE8(Vec3 *out, const Matrix3 *matrix, const Vec3 *v);

static __inline__ float NextSeed(float seed)
{
    float q = (float)(int)(seed * 7.826379260222893e-06f);

    return fabsf((seed - q * 127773.0f) * 16807.0f - q * 2836.0f);
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void SinCos(float *sine, float *cosine, float angle)
{
    float c = cosf(angle);
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *cosine = c;
    *sine = s;
}

static __inline__ void Scale(Vec3 *out, float scale, const Vec3 *v)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void func_1097B8(void *pool, Source *source, int requested, float start, float step)
{
    int count;
    Style *style = source->style_48;
    const Vec3 *origin = &source->position_24;
    float distance_min = source->distance_min_30;
    float distance_step = (source->distance_max_34 - distance_min) * 4.656612873077393e-10f;
    float size_min = style->size_min_00;
    float size_step = (style->size_max_04 - size_min) * 4.656612873077393e-10f;
    float life_min = style->life_min_08;
    float life_step = (style->life_max_0C - life_min) * 4.656612873077393e-10f;
    float speed_min = style->speed_min_10;
    float speed_step = (style->speed_max_14 - speed_min) * 4.656612873077393e-10f;
    float yaw_min = -source->yaw_38;
    float yaw_step = 2.0f * source->yaw_38 * 4.656612873077393e-10f;
    float pitch_min = -source->pitch_3C;
    float pitch_step = 2.0f * source->pitch_3C * 4.656612873077393e-10f;
    float growth_min = style->growth_min_1C;
    float growth_step = (style->growth_max_20 - growth_min) * 4.656612873077393e-10f;
    float front = source->front_44;
    float drag = style->drag_18;
    unsigned int color = style->color_24;
    float time = start;
    float seed = (float)rand();

    while (requested > 0) {
        Particle *first = func_09A760(&count, pool, requested);
        Particle *particle;
        Particle *end;

        if (count == 0)
            break;
        end = first + count;
        for (particle = first; particle != end; particle++) {
            float seed_distance = NextSeed(seed);
            float seed_size = NextSeed(seed_distance);
            float seed_life = NextSeed(seed_size);
            float seed_speed = NextSeed(seed_life);
            float seed_yaw = NextSeed(seed_speed);
            float seed_pitch = NextSeed(seed_yaw);
            float seed_growth = NextSeed(seed_pitch);
            float distance = distance_min + distance_step * seed_distance;
            float size = size_min + size_step * seed_size;
            float life = life_min + life_step * seed_life;
            float speed = speed_min + speed_step * seed_speed;
            float yaw = yaw_min + yaw_step * seed_yaw;
            float pitch = pitch_min + pitch_step * seed_pitch;
            float growth = growth_min + growth_step * seed_growth;
            float yaw_sine;
            float yaw_cosine;
            float pitch_sine;
            float pitch_cosine;
            float forward;
            float rate;
            int in_front;
            Vec3 turned;
            Vec3 local;
            Vec3 direction;

            seed = NextSeed(seed_growth);
            in_front = seed * 4.656612873077393e-10f <= front;
            SinCos(&yaw_sine, &yaw_cosine, yaw);
            SinCos(&pitch_sine, &pitch_cosine, pitch);
            forward = pitch_cosine * yaw_cosine;
            memset(&direction, 0, sizeof(direction));
            if (!in_front)
                forward = -forward;
            direction.x = forward;
            direction.y = pitch_sine;
            direction.z = pitch_cosine * yaw_sine;
            local = direction;
            turned = local;
            func_131DE8(&direction, &source->matrix_00, &turned);
            rate = 1.0f / life;
            AddScaled(&particle->position_08, origin, &direction, distance);
            Scale(&particle->velocity_14, speed, &direction);
            particle->age_00 = 1.0f - time * rate;
            particle->rate_04 = rate;
            particle->size_24 = size;
            particle->drag_28 = drag;
            particle->growth_2C = growth;
            particle->color_20 = color;
            particle->gravity_30 = source->gravity_40;
            time += step;
        }
        requested -= count;
    }
}
