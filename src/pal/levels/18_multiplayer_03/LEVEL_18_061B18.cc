/* RAC5 role
 * Symbol: func_061B18
 * Name: EmitBurstParticles
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Fills the particle pools for a burst at an object. From a
 *   settings record it computes how many sparks, smoke puffs, glows and embers
 *   the given number of steps needs and asks the pools for them. In each step
 *   it picks a random point and direction in front of the object and, at the
 *   interval of each kind, writes a spark with its glow, a smoke puff, a
 *   streak or a rising ember with random size, life and turn. At the end it
 *   may add one ring. The third argument holds the colors of the spark, glow,
 *   streak and ring.
 * Evidence: func_087B10 is the accepted PAR_Emit, which returns records and
 *   the number granted; the written fields are the ones that the sprite writer
 *   LEVEL_01:0x1091B8 reads. func_0CA858 receives a point, a unit direction
 *   and a color and is the streak effect used by other shots. The caller
 *   LEVEL_16:0x165128 passes the impact point of a turret shot and a color
 *   row. The names spark, smoke, ember and ring are inferred from size, motion
 *   and color handling.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x061C48
 */

/* LEVEL_18.REL:0x061C48 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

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
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Actor;

typedef struct {
    float speed_min;
    float speed_max;
    float spark_size_min;
    float spark_size_max;
    float spark_drag;
    float spark_weight;
    float spark_life_min;
    float spark_life_max;
    float spark_fade;
    unsigned int spark_interval;
    unsigned char sparks;
    char pad29[3];
    float smoke_size_min;
    float smoke_size_max;
    float smoke_life;
    float smoke_fade;
    float smoke_radius;
    float smoke_drag;
    unsigned int smoke_interval;
    unsigned char smoke;
    unsigned char smoke_delayed;
    char pad4A[2];
    float streak_speed;
    float streak_length;
    float streak_width;
    float streak_life;
    unsigned int streak_interval;
    unsigned char streaks;
    char pad61[3];
    float rise_min;
    float rise_max;
    float ember_size;
    float ember_life;
    float ember_fade;
    unsigned int ember_color;
    unsigned int ember_interval;
    unsigned char embers;
    char pad81[3];
    float ring_size;
    float ring_growth;
    float ring_life;
    float ring_fade;
    unsigned char ring;
    char pad95[3];
    unsigned int steps;
    unsigned char streak_context;
} Settings;

typedef struct {
    unsigned int spark;
    unsigned int glow;
    unsigned int streak;
    unsigned int ring;
} Colors;

typedef struct {
    Vec3 position;
    Vec3 velocity;
    float size;
    float drag;
    float life;
    float fade;
    float fade_step;
    float angle_cos;
    float angle_sin;
    float turn_sin;
    float turn_cos;
    float growth;
    unsigned int color;
    float weight;
    float delay;
    int depth_offset;
} Particle;

extern int D_001A4F4C;
extern int D_001A4F50;
extern int D_001A4F54;
extern int D_001A4F58;
extern Actor D_001CE200;
extern Vec3 D_001CE2B8;

extern "C" {
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern Actor *func_000E40(void);
extern Particle *func_087B10(int *granted, int emitter, int count);
extern void func_0CA858(int group, const Vec4 *position, const Vec4 *direction, float speed, float length, float width, unsigned int color, unsigned int fade, float thin, float life, int mode, float scale, int style, int context);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Random(void)
{
    return rand() * 4.656612873077393e-10f;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * Random();
}

static inline float RandomSpread(float width)
{
    return Random() * width - width * 0.5f;
}

static inline int RandomBelow(int count)
{
    return count != 0 ? rand() % count : 0;
}

static inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static inline void Copy3(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Sub(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void AddBoth(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x += a->x + b->x;
    out->y += a->y + b->y;
    out->z += a->z + b->z;
}

static inline void Scale(Vec4 *out, float s, const Vec4 *a)
{
    out->x = s * a->x;
    out->y = s * a->y;
    out->z = s * a->z;
}

static inline void SetLength(Vec4 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    scale = length / Sqrt(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline Actor *GetPlayer(void)
{
    if (func_000E40() != 0)
        return func_000E40();
    return &D_001CE200;
}

static inline float SineFromCosine(float angle, float cosine)
{
    float square = 1.0f - cosine * cosine;
    float sine = Sqrt(square);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static inline void SetAngles(Particle *p, float turn)
{
    float angle = RandomRange(-3.1415927f, 3.1415927f);
    float cosine = cosf(angle);
    float sine = SineFromCosine(angle, cosine);

    p->angle_cos = cosine;
    p->angle_sin = sine;
    cosine = cosf(turn);
    sine = SineFromCosine(turn, cosine);
    p->turn_sin = sine;
    p->turn_cos = cosine;
}

static inline void InitParticle(Particle *p, const Vec3 *position, const Vec3 *velocity, float size, float drag, float life, float fade, float growth, float weight, float delay, unsigned int color, float turn)
{
    Copy3(&p->position, position);
    Copy3(&p->velocity, velocity);
    p->size = size;
    p->drag = drag;
    p->life = life;
    p->fade = fade;
    p->growth = growth;
    p->color = color;
    p->weight = weight;
    p->delay = delay;
    p->depth_offset = 0;
    p->fade_step = (color >> 24) / p->fade;
    SetAngles(p, turn);
}

extern "C" void func_061B18(Actor *actor, Settings *settings, Colors *colors)
{
    Vec4 offset;
    unsigned int steps;
    int count;
    Particle *particle;
    Particle *end;
    Particle *glow;
    Particle *glow_end;
    Particle *ember;
    Particle *ember_end;

    Sub(&offset, &actor->position, &GetPlayer()->position);
    steps = settings->steps;
    count = 0;
    if (settings->sparks)
        count = (steps - 1) / settings->spark_interval + 1;
    if (settings->smoke)
        count += (steps - 1) / settings->smoke_interval + 1;
    int granted = 0;
    particle = count > 0 ? func_087B10(&granted, D_001A4F4C, count) : 0;
    end = particle + granted;
    int glow_granted = 0;
    count = settings->sparks ? (steps - 1) / settings->spark_interval + 1 : 0;
    glow = count > 0 ? func_087B10(&glow_granted, D_001A4F50, count) : 0;
    glow_end = glow + glow_granted;
    int ember_granted = 0;
    count = settings->embers ? (steps - 1) / settings->ember_interval + 1 : 0;
    ember = count > 0 ? func_087B10(&ember_granted, D_001A4F54, count) : 0;
    ember_end = ember + ember_granted;
    for (unsigned int i = 0; i < steps; i++) {
        Vec4 point;
        Vec4 velocity;
        Vec4 side;
        Vec4 lift;
        float a, b, c;
        float speed;

        Copy(&point, &actor->position);
        point.x += RandomSpread(0.7f);
        point.y += RandomSpread(0.7f);
        point.z += RandomSpread(0.7f);
        a = RandomRange(0.01f, 1.0f);
        b = RandomRange(0.01f, 2.0f) - 1.0f;
        c = RandomRange(0.01f, 1.0f);
        Scale(&velocity, a, &actor->forward);
        Scale(&side, b, &actor->right);
        Scale(&lift, c, &actor->up);
        AddBoth(&velocity, &side, &lift);
        speed = RandomRange(settings->speed_min, settings->speed_max);
        SetLength(&velocity, speed);
        if (settings->sparks && i % settings->spark_interval == 0) {
            float life = RandomRange(settings->spark_life_min, settings->spark_life_max);
            float size = RandomRange(settings->spark_size_min, settings->spark_size_max);
            float growth = -(size - RandomRange(0.025f, 0.075f)) / life;
            float turn = RandomRange(0.0f, 0.2f) * 0.5f * (1.0f / 25.0f) * 60.0f;

            if (RandomBelow(2) == 0)
                turn = -turn;
            if (particle != end) {
                InitParticle(particle, (Vec3 *)&point, (Vec3 *)&velocity, size, settings->spark_drag, life, settings->spark_fade, growth, settings->spark_weight, 0.0f, colors->spark, turn);
                particle++;
            }
            if (glow != glow_end) {
                InitParticle(glow, (Vec3 *)&point, (Vec3 *)&velocity, size * 1.3f, settings->spark_drag, life, settings->spark_fade, growth, settings->spark_weight, 0.0f, colors->glow, turn);
                glow++;
            }
        }
        if (settings->smoke && i % settings->smoke_interval == 0) {
            if (particle != end) {
                Vec4 place;
                float radius;
                float size;
                float growth;
                float turn;
                float delay;

                Copy(&place, &actor->position);
                radius = settings->smoke_radius;
                place.x += radius * Random() - settings->smoke_radius;
                place.y += radius * Random() - settings->smoke_radius;
                place.z += radius * Random() - settings->smoke_radius;
                size = RandomRange(settings->smoke_size_min, settings->smoke_size_max);
                growth = -((size - 0.05f) / 25.000498f);
                turn = RandomRange(0.03f, 0.2f) * 0.5f * (1.0f / 25.0f) * 60.0f;
                if (settings->smoke_delayed)
                    delay = (i + 1) * 0.016667f * 25.0f;
                else
                    delay = 0.0f;
                InitParticle(particle, (Vec3 *)&place, &D_001CE2B8, size, settings->smoke_drag, settings->smoke_life, settings->smoke_fade, growth, 1.0f, delay, colors->spark, turn);
                particle++;
            }
        }
        if (settings->streaks && i % settings->streak_interval == 0) {
            Vec4 direction;

            Scale(&direction, 1.0f / speed, &velocity);
            func_0CA858(0, &point, &direction, settings->streak_speed, settings->streak_length, settings->streak_width, colors->streak, 0, 0.0f, settings->streak_life, 0, 1.0f, 3, settings->streak_context);
        }
        if (settings->embers && i % settings->ember_interval == 0) {
            if (ember != ember_end) {
                velocity.x = velocity.z = 0.0f;
                velocity.y = RandomRange(settings->rise_min, settings->rise_max);
                point.x += RandomSpread(1.5f);
                point.y += RandomSpread(1.5f);
                point.z += RandomSpread(1.5f);
                InitParticle(ember, (Vec3 *)&point, (Vec3 *)&velocity, settings->ember_size, 0.0f, settings->ember_life, settings->ember_fade, settings->ember_size * 0.2f, 1.0f, 0.0f, settings->ember_color, 0.024f);
                ember++;
            }
        }
    }
    if (steps >= settings->steps && settings->ring) {
        int ring_granted;
        Particle *ring = func_087B10(&ring_granted, D_001A4F58, 1);

        if (ring != 0) {
            Vec4 point;

            Copy(&point, &actor->position);
            InitParticle(ring, (Vec3 *)&point, &D_001CE2B8, settings->ring_size * 1.33f, 0.0f, settings->ring_life, settings->ring_fade, settings->ring_growth * 1.33f, 0.0f, 0.0f, colors->ring, (0.10000000894069672f * STEP));
        }
    }
}
