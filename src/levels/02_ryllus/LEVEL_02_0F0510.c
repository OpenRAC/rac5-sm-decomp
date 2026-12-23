/* RAC5 role
 * Symbol: func_0F0510
 * Name: EmitOrbitingParticlePairs
 * Kind: descriptive
 * Subsystem: Particles / Emitters
 * Confidence: high
 * Behavior: Creates a random number of particle pairs from a settings
 *   record. Each pair is a main particle and a larger glow particle with
 *   random colors, sizes and rotations; the main one stores the owner, two
 *   random axes at right angles with random lengths and a random turn rate,
 *   and is then placed once by its update function. Stops when no particle is
 *   free and releases the main particle when its glow cannot be created.
 * Evidence: func_09A058 is the accepted particle allocator, func_127300
 *   blends the two packed colors and func_0F0B70, stored as the update
 *   function, moves the pair on the ellipse of the two axes around the owner.
 *   The class of the settings record and the caller are not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0F0510; one complete USA placement
 */

/* LEVEL_02.REL:0x0F0510 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    int low;
    int high;
} IntRange;

typedef struct {
    float low;
    float high;
} FloatRange;

typedef struct {
    IntRange count;
    FloatRange turn_rate;
    FloatRange size;
    FloatRange axis_length;
    FloatRange side_length;
    unsigned int color_low;
    unsigned int color_high;
    unsigned int glow_color;
    float glow_size;
} EmitterSettings;

struct Particle;

typedef struct {
    Vec3 axis;
    void *owner;
    Vec3 side;
    float angle;
    struct Particle *glow;
    float turn_rate;
} PairState;

typedef struct Particle {
    void (*update)(struct Particle *particle);
    char pad_04[4];
    unsigned int color;
    Vec3 position;
    float size;
    float sine;
    float cosine;
    PairState state;
} Particle;

typedef struct {
    char pad_00[0x8C];
    unsigned short glow;
    char pad_8E[0x2A];
    unsigned short pair;
} Textures;

extern Textures D_002AF2C0;
extern struct {
    Particle *particle;
} D_0020B358;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void *func_09A058(int priority, int blend, unsigned short texture, int kind, int unused);
extern unsigned int func_127300(unsigned int a, unsigned int b, float t);
extern void func_09DF10(void *particle);
extern void func_0F0B70(Particle *particle);

/* Frees one particle and empties its pointer. */
#define FREE_PARTICLE(p)                            \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it the code is 4 bytes shorter */ \
        if ((p) != 0) {                             \
            if ((p) == D_0020B358.particle)         \
                D_0020B358.particle = 0;            \
            else                                    \
                func_09DF10(p);                     \
        }                                           \
        (p) = 0;                                    \
    } while (0)

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Random(void)
{
    return (float)rand() * 4.656613e-10f;
}

static inline int RandomInt(int count)
{
    if (count != 0)
        return rand() % count;
    return 0;
}

static inline int PickInt(int low, int high)
{
    return low + RandomInt(high - low);
}

static inline float Pick(float low, float high)
{
    float range = high - low;

    return low + range * Random();
}

static inline void RandomRotation(Particle *particle)
{
    float angle = Random() * 6.2831855f + -3.1415927f;
    float c = cosf(angle);
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    particle->sine = s;
    particle->cosine = c;
}

static inline void RandomDirection(Vec3 *v)
{
    float angle;
    float c;
    float s;
    float r;

    v->z = (float)rand() * 9.313226e-10f - 1.0f;
    angle = (float)rand() * 2.9258362e-09f - 3.1415927f;
    c = cosf(angle);
    s = Sqrt(1.0f - c * c);
    if (angle < 0.0f)
        s = -s;
    r = Sqrt(1.0f - v->z * v->z);
    v->x = c * r;
    v->y = s * r;
}

static inline void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Scale(Vec3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;

    if (square < 2.384185791015625e-07f)
        return;
    length = Sqrt(square);
    Scale(v, 1.0f / length);
}

void func_0F0510(void *owner, const EmitterSettings *settings)
{
    unsigned int count = PickInt(settings->count.low, settings->count.high);
    unsigned int i;

    for (i = 0; i < count; i++) {
        Particle *particle = func_09A058(0, 3, D_002AF2C0.pair, 1, 1);
        PairState *state;
        Vec3 other;

        if (particle == 0)
            return;
        particle->color = func_127300(settings->color_low, settings->color_high, Random());
        particle->update = func_0F0B70;
        particle->size = Pick(settings->size.low, settings->size.high);
        RandomRotation(particle);
        state = &particle->state;
        state->glow = func_09A058(1, 3, D_002AF2C0.glow, 1, 1);
        if (state->glow == 0) {
            FREE_PARTICLE(particle);
            return;
        }
        state->glow->color = settings->glow_color;
        state->glow->update = 0;
        state->glow->size = particle->size + settings->glow_size;
        RandomRotation(state->glow);
        RandomDirection(&state->axis);
        RandomDirection(&other);
        Cross(&state->side, &state->axis, &other);
        Normalize(&state->side);
        Scale(&state->axis, Pick(settings->axis_length.low, settings->axis_length.high));
        Scale(&state->side, Pick(settings->side_length.low, settings->side_length.high));
        state->turn_rate = Pick(settings->turn_rate.low, settings->turn_rate.high);
        state->angle = 0.0f;
        state->owner = owner;
        func_0F0B70(particle);
    }
}
