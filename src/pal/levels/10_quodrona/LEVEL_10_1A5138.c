/* RAC5 role
 * Symbol: func_1A5138
 * Name: ActivatePsychicBomb
 * Kind: descriptive
 * Subsystem: Gadgets / Psychic bomb
 * Confidence: high
 * Behavior: Activates the bomb object. It picks a random unit axis and a
 *   random spin angle of 12 to 18 degrees and turns the stored matrix by a
 *   part of it. It then prepares ten bolts in five pairs: both bolts of a pair
 *   start and end at the object's position, move in opposite random directions
 *   at a random speed between 1 and 2 units, get a new trail and wait a delay
 *   that grows by 0.1 per bolt. Finally it clears three counters, sets the
 *   active byte and returns 1.
 * Evidence: The class callback table names this slot PsychicBomb::activate.
 *   func_122030 turns a matrix about an axis and func_1099B8 fills the sample
 *   list of a segment between two points with the settings of D_0022ED48.
 *   rand, cosf and sqrtf build the uniform directions. The meaning of the
 *   three cleared counters is unknown.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x1A65F0
 */

/* LEVEL_10.REL:0x1A65F0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char trail[0x5C];
    Vec3 start;
    Vec3 end;
    Vec3 velocity;
    float delay;
} Bolt;

typedef struct {
    int phase;
    Bolt bolts[10];
    char matrix[0x40];
    Vec3 axis;
    float field_578;
    float field_57C;
    float field_580;
    float spin;
    unsigned char active;
} BombState;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[0x1C];
    BombState *state;
} Object;

typedef struct {
    float a, b;
    int c, d;
    float density;
    float e, f;
} TrailSetup;

extern void *D_0021192C[1];
extern TrailSetup D_0022ED48;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void func_1099B8(void *trail, void *list, Vec3 *start, Vec3 *end, TrailSetup *setup);
extern void func_122030(void *matrix, Vec3 *axis, float angle);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Random(void)
{
    return (float)rand() * 4.656613e-10f;
}

static __inline__ float RandomRange(float low, float range)
{
    return Random() * range + low;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *in, float k)
{
    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static __inline__ void RandomDirection(Vec3 *v)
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

int func_1A5138(Object *object)
{
    BombState *state = object->state;
    int i;

    state->phase = 0;
    RandomDirection(&state->axis);
    state->spin = RandomRange((0.20943953f * STEP), (0.10471974f * 30.0f / 25.0f));
    func_122030(state->matrix, &state->axis, state->spin * 0.15f);
    for (i = 0; i < 10; i++) {
        Vec3 direction;

        Copy(&state->bolts[i].start, &object->position);
        Copy(&state->bolts[i].end, &object->position);
        RandomDirection(&direction);
        Scale(&state->bolts[i].velocity, &direction, Random() + 1.0f);
        func_1099B8(&state->bolts[i], D_0021192C[0], &state->bolts[i].start, &state->bolts[i].end, &D_0022ED48);
        state->bolts[i].delay = i * -0.1f;
        i++;
        Copy(&state->bolts[i].start, &object->position);
        Copy(&state->bolts[i].end, &object->position);
        Scale(&state->bolts[i].velocity, &direction, -(Random() + 1.0f));
        func_1099B8(&state->bolts[i], D_0021192C[0], &state->bolts[i].start, &state->bolts[i].end, &D_0022ED48);
        state->bolts[i].delay = i * -0.1f;
    }
    state->field_578 = 0.0f;
    state->field_57C = 0.0f;
    state->field_580 = 0.0f;
    state->active = 1;
    return 1;
}
