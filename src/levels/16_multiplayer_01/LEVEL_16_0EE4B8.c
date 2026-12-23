/* RAC5 role
 * Symbol: func_0EE4B8
 * Name: SpawnBurstAlongSide
 * Kind: descriptive
 * Subsystem: Particles / Burst
 * Confidence: high
 * Behavior: Creates a random number of particles for an emitter. Each starts
 *   at a random point along the side axis of the matrix, inside a disc around
 *   the up and front axes, and gets a random start size, growth, life, fade
 *   time, color, wobble, spin and turn. The velocity goes along the front axis
 *   tilted by a random angle, or, when the flag is set, along the up axis at
 *   the growth rate. Returns nothing.
 * Evidence: The settings have the layout of the accepted sibling
 *   LEVEL_01:0x109E18; func_0881C8 reserves the particles, func_101378 blends
 *   the two colors and rand, cosf and sinf give the random directions. In the
 *   flag case the front velocity is written first and then overwritten by the
 *   up velocity, as in the machine code.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0EE4B8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0EE4B8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 side;
    Vec4 up;
    Vec4 front;
    Vec4 position;
} Matrix;

typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    float drag_00;
    float gravity_04;
    float radius_08;
    float speed_min_0C;
    float speed_max_10;
    float start_min_14;
    float start_max_18;
    float end_min_1C;
    float end_max_20;
    float spin_min_24;
    float spin_max_28;
    float wobble_min_2C;
    float wobble_max_30;
    float life_min_34;
    float life_max_38;
    float fade_3C;
    unsigned int color_min_40;
    unsigned int color_max_44;
    int count_min_48;
    int count_max_4C;
} Burst;

typedef struct {
    Vec3 position_00;
    Vec3 velocity_0C;
    float size_18;
    float drag_1C;
    float life_20;
    float fade_time_24;
    float fade_rate_28;
    float turn_cosine_2C;
    float turn_sine_30;
    float spin_sine_34;
    float spin_cosine_38;
    float growth_3C;
    unsigned int color_40;
    float gravity_44;
    float wobble_48;
    int field_4C;
} Particle;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern Particle *func_0881C8(int *count, int emitter, int requested);
extern unsigned int func_101378(unsigned int from, unsigned int to, float t);

static __inline__ float RandomUnit(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * RandomUnit();
}

static __inline__ float RandomBelow(float limit)
{
    return limit * RandomUnit();
}

static __inline__ int RandomIndex(int count)
{
    if (count != 0) {
        return rand() % count;
    }
    return 0;
}

static __inline__ int RandomInt(int low, int high)
{
    if (low == high) {
        return low;
    }
    return low + RandomIndex(high - low);
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float SineFromCosine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static __inline__ void AddScaled(Vec4 *out, const Vec4 *a, const Vec4 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void Step(Vec4 *out, const Vec4 *a, float s)
{
    out->x += a->x * s;
    out->y += a->y * s;
    out->z += a->z * s;
}

static __inline__ void Scale(Vec4 *out, float s, const Vec4 *a)
{
    out->x = s * a->x;
    out->y = s * a->y;
    out->z = s * a->z;
}

static __inline__ void Copy(Vec3 *out, const Vec4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

void func_0EE4B8(int emitter, const Matrix *matrix, float width, float angle_min, float angle_max, const Burst *burst, int rising)
{
    int count = RandomInt(burst->count_min_48, burst->count_max_4C);
    Particle *particles;
    Particle *particle;
    unsigned int i;

    particles = func_0881C8(&count, emitter, count);
    for (i = 0, particle = particles; i < count; i++, particle++) {
        Vec4 position;
        Vec4 velocity;
        Vec2 disc;
        float start;
        float end;
        float life;
        float growth;
        float fade;
        float spin;
        float wobble;
        float turn;
        float cosine;
        float sine;
        float drag;
        float gravity;
        float reach;
        float angle;
        unsigned int color;

        position.w = 1.0f;
        velocity.w = 1.0f;
        AddScaled(&position, &matrix->position, &matrix->side, RandomFloat(-width, width));
        start = RandomFloat(burst->start_min_14, burst->start_max_18);
        angle = RandomUnit() * 2.0f * 3.1415927f;
        disc.x = cosf(angle);
        disc.y = sinf(angle);
        reach = RandomBelow(burst->radius_08);
        Step(&position, &matrix->up, start + disc.x * reach);
        Step(&position, &matrix->front, disc.y * reach);
        end = RandomFloat(burst->end_min_1C, burst->end_max_20);
        life = RandomFloat(burst->life_min_34, burst->life_max_38);
        growth = (end - start) / life;
        if (rising) {
            Scale(&velocity, RandomFloat(burst->speed_min_0C, burst->speed_max_10), &matrix->front);
            Scale(&velocity, growth, &matrix->up);
        } else {
            float speed = RandomFloat(burst->speed_min_0C, burst->speed_max_10);
            float tilt = RandomFloat(angle_min, angle_max);

            Scale(&velocity, cosf(tilt) * speed, &matrix->front);
            Step(&velocity, &matrix->up, sinf(tilt) * speed);
        }
        fade = burst->fade_3C * life;
        spin = RandomFloat(burst->spin_min_24, burst->spin_max_28);
        color = func_101378(burst->color_min_40, burst->color_max_44, RandomUnit());
        wobble = RandomFloat(burst->wobble_min_2C, burst->wobble_max_30);
        drag = burst->drag_00;
        gravity = burst->gravity_04;
        Copy(&particle->position_00, &position);
        Copy(&particle->velocity_0C, &velocity);
        particle->size_18 = start;
        particle->drag_1C = drag;
        particle->life_20 = life;
        particle->fade_time_24 = fade;
        particle->growth_3C = growth;
        particle->gravity_44 = gravity;
        particle->wobble_48 = wobble;
        particle->color_40 = color;
        particle->field_4C = 0;
        particle->fade_rate_28 = (float)(color >> 24) / particle->fade_time_24;
        turn = RandomFloat(-3.1415927f, 3.1415927f);
        cosine = cosf(turn);
        sine = SineFromCosine(turn, cosine);
        particle->turn_cosine_2C = cosine;
        particle->turn_sine_30 = sine;
        cosine = cosf(spin);
        sine = SineFromCosine(spin, cosine);
        particle->spin_sine_34 = sine;
        particle->spin_cosine_38 = cosine;
    }
}
