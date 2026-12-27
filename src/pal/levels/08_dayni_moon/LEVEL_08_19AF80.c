/* RAC5 role
 * Symbol: func_19AF80
 * Name: SelectNearestTarget
 * Kind: inferred
 * Subsystem: Enemy / Target search
 * Confidence: medium
 * Behavior: Chooses the target of an object. It first counts down the frames
 *   for which an earlier target is ignored. When the leading value of the
 *   state is at least 1/6 it makes one search in a narrow frontal cone,
 *   otherwise it searches the cone from distance 100 on and then all
 *   directions. When nothing is found it calls a fallback.
 * Evidence: func_1FA3F0 walks a list of candidates, skips the ignored one
 *   and compares squared distance and the cosine of the facing angle with the
 *   given limits. func_19AED8 repeats the search without the ignored target.
 *   The meaning of the first state value is not known.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x19C320
 */

/* LEVEL_08.REL:0x19C320 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Target Target;

typedef struct {
    Target *target;
} Hit;

typedef struct {
    void *query;
} Config;

typedef struct {
    float f_00;
    char pad_04[0x5C];
    Target *target_60;
    char pad_64[4];
    Target *ignored_68;
    char pad_6C[0x10];
    unsigned char ignoredFrames_7C;
} State;

typedef struct {
    char pad_00[0x30];
    float pos[3];
    char pad_3C[0x18];
    Config *config;
    State *state;
} Obj;

extern Hit *func_1FA3F0(void *query, Obj *o, float *pos, float *distance,
                        float minDistance, float maxDistance, float minCos, float maxCos, Target *ignored);
extern int func_19AED8(Obj *o);

static __inline__ int Probe(Obj *o, State *state, Config *config, float minDistance, float minCos)
{
    Hit *hit = func_1FA3F0(config->query, o, o->pos, 0, minDistance, 1.0e30f, minCos, 1.0001f, state->ignored_68);

    state->target_60 = hit ? hit->target : 0;
    return state->target_60 != 0;
}

void func_19AF80(Obj *o)
{
    State *state = o->state;
    Config *config = o->config;

    if (state->ignored_68 != 0) {
        if (--state->ignoredFrames_7C == 0)
            state->ignored_68 = 0;
    }
    if (state->f_00 >= (0.16666667f * STEP)) {
        if (!Probe(o, state, config, 0.0f, 0.9238795f))
            func_19AED8(o);
    } else {
        if (!Probe(o, state, config, 100.0f, 0.9238795f) && !Probe(o, state, config, 100.0f, -1.0001f))
            func_19AED8(o);
    }
}
