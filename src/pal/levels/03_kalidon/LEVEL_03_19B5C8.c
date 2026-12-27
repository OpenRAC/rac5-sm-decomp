/* RAC5 role
 * Symbol: func_19B5C8
 * Name: ThrowGadgetSpark
 * Kind: descriptive
 * Subsystem: Effects / Gadget
 * Confidence: medium
 * Behavior: Does nothing when the effect state has no target actor.
 *   Otherwise it takes the position of the target through func_080590, a
 *   random unit direction, a random value between 0.07 and 0.15 and a random
 *   color between the two colors selected by func_024D70 for gadget 13 and the
 *   player of the holder, picks one of the two particle systems D_002216C0 and
 *   D_002216C4 at random and adds one particle through func_1E6320.
 * Evidence: func_024D70 returns whether the level of a gadget is above 2;
 *   the four bytes of the two colors are interpolated with the same random
 *   weight. The meaning of the four float parameters given to func_1E6320,
 *   among them the random value, is not established.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x19CAE8
 */

/* LEVEL_03.REL:0x19CAE8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Holder {
    char pad00[0xF8];
    int player;
} Holder;

typedef struct Actor Actor;

typedef struct State {
    Holder *holder;
    char pad04[4];
    Actor *target;
} State;

struct Actor {
    char pad00[0x58];
    State *state;
};

extern void *D_002216C0;
extern void *D_002216C4;
extern unsigned int D_0023EFF0[2];
extern unsigned int D_0023EFF8[2];

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void func_080590(Actor *actor, Vec4 *out, int follow, int drift);
extern int func_024D70(int gadget, int player);
extern void func_1E6320(void *system, Vec4 *position, Vec4 *direction, float a, float b, float c, float d, int color, float e, float f);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.656612873077393e-10f);
}

static inline float RandomUnit(void)
{
    return (float)rand() * 4.656612317965880e-10f;
}

static inline void RandomDirection(Vec4 *out)
{
    float angle;
    float cosine;
    float sine;
    float radial;

    out->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
    cosine = cosf(angle);
    sine = Sqrt(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    radial = Sqrt(1.0f - out->z * out->z);
    out->x = cosine * radial;
    out->y = sine * radial;
}

static inline unsigned int LerpColor(const unsigned int a, const unsigned int b, float t)
{
    float s = 1.0f - t;
    int red = (int)((a & 0xFF) * s + (b & 0xFF) * t);
    int green = (int)(((a >> 8) & 0xFF) * s + ((b >> 8) & 0xFF) * t);
    int blue = (int)(((a >> 16) & 0xFF) * s + ((b >> 16) & 0xFF) * t);
    int alpha = (int)(((a >> 24) & 0xFF) * s + ((b >> 24) & 0xFF) * t);

    return (alpha << 24) | (blue << 16) | (green << 8) | red;
}

void func_19B5C8(Actor *actor)
{
    State *state = actor->state;
    Vec4 position;
    Vec4 direction;
    float size;
    int upgraded;
    unsigned int color;
    void *system;

    if (state->target == 0)
        return;
    func_080590(state->target, &position, 0, 0);
    RandomDirection(&direction);
    size = RandomFloat(0.07000000029802322f, 0.15000000596046448f);
    upgraded = func_024D70(13, state->holder->player);
    color = LerpColor(D_0023EFF0[upgraded], D_0023EFF8[upgraded], RandomUnit());
    system = D_002216C0;
    if (rand() >> 30)
        system = D_002216C4;
    func_1E6320(system, &position, &direction, (0.10000000894069672f * STEP), (0.4000000357627869f * STEP), size, 6.6667995f, color, (3.0000596f / STEP), 0.0f);
}
