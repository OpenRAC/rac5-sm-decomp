/* RAC5 role
 * Symbol: func_176738
 * Name: StartAnimationAndShiftVector
 * Kind: descriptive
 * Subsystem: Object states / Animation
 * Confidence: medium
 * Behavior: Starts animation 8 on the object, copies the shared 28-byte
 *   parameter block D_0039F220 into it and sets the timer of the state to 0.1.
 *   It then adds 0.72 times the vector at 0x10 of the object's source record to
 *   the object's own vector.
 * Evidence: func_1730A0 is the accepted start of an animation by index with
 *   two float values, and accepted neighbours load the same kind of block next
 *   to the same call. The meaning of the two vectors is not established. The
 *   local vector is unused: the retail frame reserves these 16 bytes and no
 *   retail instruction touches them.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x177A98
 */

/* LEVEL_10.REL:0x177A98 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    int w[7];
} Params;

typedef struct {
    char pad_00[4];
    float timer;
} State;

typedef struct {
    char pad_00[0x10];
    Vec3 vector;
} Source;

typedef struct {
    Source *source;
    char pad_04[0xA4 - 0x04];
    Params params;
    Vec3 vector;
} Object;

extern Params D_0039F220;

extern void func_1730A0(Object *o, int index, float first, float second);

static __inline__ void AddScaled(Vec3 *out, const Vec3 *v, float s)
{
    out->x = out->x + v->x * s;
    out->y = out->y + v->y * s;
    out->z = out->z + v->z * s;
}

void func_176738(State *state, Object *o)
{
    Vec3 step; /* unused; the retail frame reserves these 16 bytes */

    func_1730A0(o, 8, 0.0f, 0.15f);
    o->params = D_0039F220;
    state->timer = 0.1f;
    AddScaled(&o->vector, &o->source->vector, (0.6f * STEP));
}
