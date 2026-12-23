/* RAC5 role
 * Symbol: func_0D3158
 * Name: EmitDebrisFromDisc
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Emits a random number of particles around a center. Each starts
 *   at a random place on a flat disc and flies out at a random speed, tilted
 *   from the vertical by a random angle between the two given ones. Its sizes,
 *   life, spin, starting rotation and color are drawn between the limits of
 *   the settings record. Returns nothing.
 * Evidence: func_07B5A8 is the shared allocator of particle records,
 *   func_0E5930 blends the two colors of the settings with one random value,
 *   and cosf and sinf turn the drawn yaw and pitch into a direction. The last
 *   four fields copied to the record are named from the sibling
 *   LEVEL_03:0x1095D0 and their exact meaning is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0D3158, LEVEL_21.REL + 0x0D3158; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0D3158 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float gravity;
    float drag;
    float radius;
    float speed_min;
    float speed_max;
    float start_min;
    float start_max;
    float end_min;
    float end_max;
    float spin_min;
    float spin_max;
    float bounce_min;
    float bounce_max;
    float life_min;
    float life_max;
    float fade;
    unsigned int color_first;
    unsigned int color_second;
    int count_min;
    int count_max;
} Settings;

typedef struct {
    Vec3 position;
    Vec3 velocity;
    float size;
    float gravity;
    float life;
    float fade_time;
    float fade_rate;
    float turn_cosine;
    float turn_sine;
    float spin_sine;
    float spin_cosine;
    float growth;
    unsigned int color;
    float drag;
    float bounce;
    int state;
} Particle;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern Particle *func_07B5A8(int *granted, void *pool, int count);
extern unsigned int func_0E5930(unsigned int first, unsigned int second, float t);

static __inline__ int RandomIndex(int count)
{
    if (count != 0)
        return rand() % count;
    return 0;
}

static __inline__ int RandomInt(int low, int high)
{
    return low + RandomIndex(high - low);
}

static __inline__ float RandomUnit(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static __inline__ float Random(float low, float high)
{
    float range = high - low;

    return low + range * RandomUnit();
}

static __inline__ float RandomBelow(float limit)
{
    return limit * RandomUnit();
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float SineFromCosine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ void Copy(Vec4 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Store(Vec3 *out, const Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void AddScaled(Vec4 *out, const Vec4 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ void Scale(Vec4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Init(Particle *particle, const Vec4 *position, const Vec4 *velocity, float size, float gravity, float life, float fade, float growth, unsigned int color, float drag, float bounce)
{
    Store(&particle->position, position);
    Store(&particle->velocity, velocity);
    particle->size = size;
    particle->gravity = gravity;
    particle->life = life;
    particle->fade_time = fade;
    particle->growth = growth;
    particle->color = color;
    particle->drag = drag;
    particle->bounce = bounce;
    particle->state = 0;
}

void func_0D3158(void *pool, const Vec3 *center, const Settings *settings, float low, float high)
{
    Vec4 position;
    Vec4 direction;
    int count;
    Particle *particle;
    int i;

    position.w = 1.0f;
    direction.w = 1.0f;
    count = RandomInt(settings->count_min, settings->count_max);
    particle = func_07B5A8(&count, pool, count);
    for (i = 0; i < count; i++, particle++) {
        float pitch = Random(low, high);
        float yaw = RandomUnit() * 2.0f * 3.1415927f;
        float sine;
        float start;
        float end;
        float life;
        float growth;
        float fade;
        float spin;
        float bounce;
        float turn;
        float cosine;
        unsigned int color;

        direction.x = cosf(yaw);
        direction.z = sinf(yaw);
        direction.y = 0.0f;
        Copy(&position, center);
        AddScaled(&position, &direction, RandomBelow(settings->radius));
        sine = sinf(pitch);
        direction.x *= sine;
        direction.z *= sine;
        direction.y = cosf(pitch);
        Scale(&direction, Random(settings->speed_min, settings->speed_max));
        start = Random(settings->start_min, settings->start_max);
        end = Random(settings->end_min, settings->end_max);
        life = Random(settings->life_min, settings->life_max);
        growth = (end - start) / life;
        fade = settings->fade * life;
        spin = Random(settings->spin_min, settings->spin_max);
        color = func_0E5930(settings->color_first, settings->color_second, RandomUnit());
        bounce = Random(settings->bounce_min, settings->bounce_max);
        Init(particle, &position, &direction, start, settings->gravity, life, fade, growth, color, settings->drag, bounce);
        particle->fade_rate = (float)(color >> 24) / particle->fade_time;
        turn = Random(-3.1415927f, 3.1415927f);
        cosine = cosf(turn);
        sine = SineFromCosine(turn, cosine);
        particle->turn_cosine = cosine;
        particle->turn_sine = sine;
        cosine = cosf(spin);
        sine = SineFromCosine(spin, cosine);
        particle->spin_sine = sine;
        particle->spin_cosine = cosine;
    }
}
