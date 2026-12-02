/* USA LEVEL_04.REL body at 0x1C5888. Retained C reconstruction.
 * Linked using the pinned compiler route and GNU EE as.
 * 432 of 508 bytes, 118 differing words.
 * First differing word at +0x8 in the representative placement.
 * Recover the owner and callback types and the vector temporary lifetimes.
 */
typedef struct Actor Actor;

typedef struct {
    char unknown_00[0x20];
    unsigned int kind;
    char unknown_24[0x10];
} ActorClass;

typedef struct {
    char unknown_00[4];
    ActorClass *classes;
} ActorTable;

typedef struct {
    char unknown_00[0xC];
    unsigned short flags;
    char unknown_0e[0xA];
    Actor *contact;
} ActorState;

struct Actor {
    char unknown_00[0x20];
    float forward[4];
    float position[4];
    ActorTable *table;
    unsigned char classIndex;
    char unknown_45[0x13];
    ActorState *state;
};

typedef struct {
    float normal[4];
    Actor *actor;
    int kind;
    char unknown_18[8];
} Probe;

extern int func_020960(float *distance, Probe *hit, float *origin,
                       float *direction, int flags, int unused0, int unused1, float reach);

static __inline__ int SameDirection(const float *a, const float *b)
{
    return __builtin_fabsf(a[0] - b[0]) <= 0.00001f
        && __builtin_fabsf(a[1] - b[1]) <= 0.00001f
        && __builtin_fabsf(a[2] - b[2]) <= 0.00001f;
}

float func_1C5888(Actor *actor, float reach)
{
    Probe hit;
    float origin[4];
    float distance;
    ActorState *state = actor->state;

    hit.actor = 0;
    hit.kind = 0;
    distance = 0.0f;
    origin[0] = actor->forward[0] * -0.125f + actor->position[0];
    origin[1] = (actor->forward[1] * -0.125f + 0.2f) + actor->position[1];
    origin[2] = actor->forward[2] * -0.125f + actor->position[2];
    state->flags |= 8;
    func_020960(&distance, &hit, origin, actor->forward, 8, 0, 0, reach);
    state->flags &= ~8;

    if (hit.kind == 2
        && hit.actor->table->classes[hit.actor->classIndex].kind
             == actor->table->classes[actor->classIndex].kind
        && !SameDirection(hit.actor->forward, actor->forward)) {
        state->contact = hit.actor;
        return 0.0f;
    }
    return hit.kind != 0 ? distance : 0.0f;
}
