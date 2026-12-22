/* RAC5 role
 * Symbol: func_18EFC0
 * Name: ChooseNextState
 * Kind: descriptive
 * Subsystem: Moby / State selection
 * Confidence: medium
 * Behavior: Returns the number of the state an actor should enter. A pending
 *   result other than 1 is returned as it is. While nothing was started yet,
 *   kinds 2 and 11 mark the start and give 10, and a linked object that is
 *   ready marks the start and gives 7. Otherwise the result is 1 when the
 *   actor faces the tracked position within about 37 degrees on the ground
 *   plane, and 4 when it does not.
 * Evidence: The callers at 0x18F550 and 0x18F5C8 pass the result as the new
 *   state to the routine at 0x18EBB0. func_18EF60 gives the pending result,
 *   func_1908A0 tests a linked object and func_01A2D0 returns the tracked
 *   position, whose normalized flat direction is compared with the actor's
 *   front vector (limit 0.8). The meaning of the single states is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x18EFC0; one complete USA placement
 */

/* LEVEL_01.REL:0x18EFC0 */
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

typedef struct Link Link;

typedef struct Config {
    char pad00[0x98];
    Link *links[1];
} Config;

typedef struct State {
    char pad00[0x4F8];
    unsigned char kind;
    char pad4F9[3];
    unsigned char started;
} State;

typedef struct Actor {
    char pad00[0x20];
    Vec4 front;
    Vec4 pos;
    char pad40[0x14];
    Config *config;
    State *state;
} Actor;

extern float sqrtf(float x);
extern int func_18EF60(Actor *actor);
extern long func_1908A0(Link *link);
extern Vec3 *func_01A2D0(void);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void SubFlat(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = 0.0f;
    out->z = a->z - b->z;
}

static __inline__ void NormalizeFlat(Vec3 *v)
{
    float one = 1.0f;
    float len = v->x * v->x + v->z * v->z;

    if (len < 2.384185791015625e-07f)
        return;
    len = one / Sqrt(len);
    v->x = len * v->x;
    v->z = len * v->z;
}

static __inline__ void DirectionToTracked(Vec3 *out, Vec3 *from)
{
    SubFlat(out, func_01A2D0(), from);
    NormalizeFlat(out);
}

static __inline__ float DotFlat(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->z * b->z;
}

int func_18EFC0(Actor *actor)
{
    State *state = actor->state;
    Config *config = actor->config;
    int result = func_18EF60(actor);
    int kind = state->kind;
    Link *link = config->links[kind];
    Vec3 dir;

    if (result != 1)
        return result;
    if (state->started == 0) {
        switch ((short)kind) {
        case 2:
        case 11:
            state->started = result;
            return 10;
        }
        if (link != 0 && func_1908A0(link) != 0) {
            state->started = result;
            return 7;
        }
    }
    DirectionToTracked(&dir, (Vec3 *)&actor->pos);
    if (DotFlat(&dir, (Vec3 *)&actor->front) >= 0.8f)
        return 1;
    return 4;
}
