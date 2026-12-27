/* RAC5 role
 * Symbol: func_195508
 * Name: UpdateRobotShrapnel
 * Kind: descriptive
 * Subsystem: Effects / Shrapnel
 * Confidence: medium
 * Behavior: Per-frame update of a RobotShrapnel piece. Moves the piece
 *   through func_1BBF08. In mode 0 it takes the unit direction of the
 *   velocity, feeds the trail and, on one frame out of six on average, throws
 *   sparks in the opposite direction. In the other modes, once the age has
 *   reached a limit, it throws sparks on average every 100 frames from a
 *   random point within the radius of the settings.
 * Evidence: The class callback table names RobotShrapnel::update; the
 *   probabilities come from comparing rand() scaled to 0..1 with 1/6 and
 *   1/120. func_0D7298 and func_0D7128 are emitters with a direction and with
 *   random directions. The role of func_0DA930 (a trail with its own timer) is
 *   inferred from its arguments.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x196A08
 */

/* LEVEL_06.REL:0x196A08 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct SparkInfo SparkInfo;
typedef struct TrailInfo TrailInfo;

typedef struct Settings {
    float radius;
    float smoke_delay;
} Settings;

typedef struct State {
    Vec3 velocity;
    char pad0C[0x18];
    float trail_time;
    char pad28[4];
    SparkInfo *sparks;
    TrailInfo *trail;
    Settings *settings;
} State;

typedef struct Object {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[9];
    unsigned char mode;
    char pad46[0x12];
    State *state;
    char pad5C[0x14];
    float age;
} Object;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern int func_1BBF08(Object *object, State *state, Settings *settings, float scale);
extern void func_0DA930(Vec3 *position, Vec3 *direction, TrailInfo *info, float *time);
extern void func_0D7298(Vec3 *position, Vec3 *direction, SparkInfo *info, void *owner);
extern void func_0D7128(Vec3 *position, SparkInfo *info, void *owner);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float RandomUnit(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static inline float RandomUpTo(float limit)
{
    return limit * ((float)rand() * 4.656612873077393e-10f);
}

static inline int Normalize(Vec3 *out, const Vec3 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (squared < 2.384185791015625e-7f)
        return 0;
    length = Sqrt(squared);
    scale = 1.0f / length;
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
    return 1;
}

static inline void Negate(Vec3 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static inline void RandomDirection(Vec3 *out)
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

static inline void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

void func_195508(Object *object, float time)
{
    State *state = object->state;
    Settings *settings = state->settings;
    Vec3 direction;

    func_1BBF08(object, state, settings, 1.0f);
    if (object->mode == 0) {
        if ((unsigned char)Normalize(&direction, &state->velocity)) {
            func_0DA930(&object->pos, &direction, state->trail, &state->trail_time);
            if (RandomUnit() <= (0.1666666716337204f * STEP)) {
                Negate(&direction);
                func_0D7298(&object->pos, &direction, state->sparks, 0);
            }
        }
    } else if (object->age >= settings->smoke_delay) {
        if (RandomUnit() <= (1.0f / 100.0f)) {
            RandomDirection(&direction);
            AddScaled(&direction, &object->pos, &direction, RandomUpTo(settings->radius));
            func_0D7128(&direction, state->sparks, 0);
        }
    }
}
