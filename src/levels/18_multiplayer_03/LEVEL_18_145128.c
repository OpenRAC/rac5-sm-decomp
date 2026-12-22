/* RAC5 role
 * Symbol: func_145128
 * Name: PickGroupTarget
 * Kind: descriptive
 * Subsystem: Multiplayer / Enemy groups
 * Confidence: medium
 * Behavior: Looks for a target among the twelve actor slots of a group. It
 *   returns 8 at once when the state is not active. Otherwise it checks as
 *   many slots as there are actors in the group, skips empty slots and other
 *   model kinds, and stops at the first actor of kind 0x2BD88B60; when its
 *   mode is neither 13 nor 15 and its busy byte is zero it is stored as the
 *   target. It returns 7 when a target was stored and 8 otherwise.
 * Evidence: The kind 0x2BD88B60 is one of the class numbers that
 *   LEVEL_18_145E88 distinguishes. The results 7 and 8 look like state numbers
 *   of a caller that is not matched yet, and the meaning of modes 13 and 15 is
 *   not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x145128; one complete USA placement
 */

/* LEVEL_18.REL:0x145128 */
typedef struct {
    char pad_00[0xAF];
    unsigned char busy;
} ActorState;

typedef struct {
    char pad_00[0x24];
    int kind;
} Model;

typedef struct {
    char pad_00[0x40];
    Model *model;
    char pad_44;
    unsigned char mode;
    char pad_46[0x12];
    ActorState *state;
} Actor;

typedef struct {
    Actor *actor;
    char pad_04[0x18];
} Slot;

typedef struct {
    char pad_00[0x58];
    Slot *slots;
} Pool;

typedef struct {
    char pad_00[0x2C];
    Pool *pool;
    char pad_30[8];
    unsigned char active;
} State;

typedef struct {
    char pad_00[0x30];
    Actor *target;
} Work;

typedef struct {
    char pad_00[0x54];
    State *state;
    Work *work;
} Object;

static __inline__ unsigned char IsUsable(Actor *actor)
{
    ActorState *state = actor->state;

    if (actor->mode == 15 || actor->mode == 13)
        return 0;
    return state->busy == 0;
}

static __inline__ unsigned int CountActors(Pool *pool)
{
    unsigned int count = 0;
    Slot *slot = pool->slots;
    Slot *end = slot + 12;

    do {
        if (slot->actor != 0)
            count++;
        slot++;
    } while (slot < end);
    return count;
}

static __inline__ Actor *GetActor(Pool *pool, unsigned int index)
{
    Slot *slot = &pool->slots[index];

    return slot->actor;
}

int func_145128(Object *object)
{
    State *state = object->state;
    Work *work = object->work;
    Actor *actor;
    unsigned int i;
    int found;

    if (state->active == 0)
        return 8;
    found = 0;
    for (i = 0; i < CountActors(state->pool); i++) {
        actor = GetActor(state->pool, i);
        if (actor != 0 && actor->model->kind == 0x2BD88B60) {
            if (IsUsable(actor)) {
                work->target = actor;
                found = 1;
            }
            break;
        }
    }
    return found ? 7 : 8;
}
