/* RAC5 role
 * Symbol: func_158338
 * Name: InitRandomParticle
 * Kind: descriptive
 * Subsystem: Particles / Setup
 * Confidence: high
 * Behavior: Initializes a particle with random values. It picks a bright
 *   opaque colour, a size between 0.15 and 0.2, an animation rate and a life
 *   rate, a random unit direction and a random drift of up to half a unit. It
 *   clears the start position and both timers, and then calls func_158710.
 * Evidence: All random values come from rand, with cosf and sqrtf used to
 *   build the two unit vectors. The colour components are each 150 to 254.
 *   func_158710 picks a new life rate, frame and direction for the same
 *   object.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x158338; one complete USA placement
 */

/* LEVEL_01.REL:0x158338 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float initial[4];
    Vec3 direction;
    char pad1c[4];
    Vec3 drift;
    char pad2c[0x24];
    float life_rate;
    char pad54[8];
    float animation_rate;
    float elapsed;
    float accumulator;
} State;

typedef struct {
    unsigned int color;
    float size;
} Parameters;

typedef struct {
    char pad00[0x54];
    State *state;
    Parameters *parameters;
} Obj;

extern int rand(void);
extern float cosf(float angle);
extern float sqrtf(float x);
extern void func_158710(Obj *obj);

static __inline__ float RandRange(float low, float high)
{
    float span = high - low;

    return (float)rand() * 4.656612873077393e-10f * span + low;
}

static __inline__ int RandMod(int n)
{
    return rand() % n;
}

static __inline__ void Scale3(Vec3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void RandomDirection(Vec3 *out)
{
    float angle, cosine, sine, radial;

    out->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    radial = sqrtf(1.0f - out->z * out->z);
    out->x = cosine * radial;
    out->y = sine * radial;
}

void func_158338(Obj *obj)
{
    State *state = obj->state;
    Parameters *parameters = obj->parameters;
    int red, green, blue;
    float half, scale;

    red = (RandMod(105) + 150) & 255;
    green = (RandMod(105) + 150) & 255;
    blue = (RandMod(105) + 150) & 255;
    parameters->color = 0xff000000U | (blue << 16) | (green << 8);
    parameters->color |= red;
    parameters->size = RandRange(0.15f, 0.2f);
    state->animation_rate = RandRange(0.8333334f, 1.16666675f);
    state->life_rate = RandRange(0.010000000707805157f, 0.03333333507180214f);
    RandomDirection(&state->direction);
    RandomDirection(&state->drift);
    half = 0.5f;
    scale = (float)rand() * 4.656612873077393e-10f * half;
    Scale3(&state->drift, scale);
    state->initial[0] = 0.0f;
    state->initial[1] = 0.0f;
    state->initial[2] = 0.0f;
    state->initial[3] = 0.0f;
    state->accumulator = 0.0f;
    state->elapsed = 0.0f;
    func_158710(obj);
}
