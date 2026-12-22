/* RAC5 role
 * Symbol: func_16DDA8
 * Name: HandleActorKnockbackEvent
 * Kind: inferred
 * Subsystem: Actors / Damage
 * Confidence: medium
 * Behavior: Events 10 and 11 only tear the actor down and return 3. For
 *   other events it returns 1 when the actor is already in state 6. Otherwise
 *   it plays reaction 0, sets flag 8 and state 6, gives the actor a launch
 *   velocity with strength and speed taken from two tables by level, removes
 *   its registration from the matching pool and returns 3.
 * Evidence: func_07C468 tears down an active object and func_1DE858 writes
 *   the velocity in the state record. D_0023A248 and D_0023A258 are the two
 *   tables read by level, and func_095488 removes an index from one of the
 *   pools at D_0024A578. The meaning of the event numbers is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x16DDA8; one complete USA placement
 */

/* LEVEL_03.REL:0x16DDA8 */
typedef struct {
    float x, y, z, w;
} Vector;

typedef struct {
    unsigned short index;
    unsigned char reserved;
    unsigned char group;
} Registration;

typedef struct {
    char pad00[0x68];
} Pool;

typedef struct {
    char pad00[0x10];
    Vector velocity;
} State;

typedef struct Actor {
    char pad00[0x45];
    unsigned char state_id;
    char pad46[0xE];
    State *state;
    Registration *registration;
    char pad5C[8];
    unsigned int flags;
} Actor;

extern const float D_0023A248[];
extern const float D_0023A258[];
extern Pool D_0024A578[];

extern void func_07C468(Actor *actor, int notify);
extern void func_07CB08(Actor *actor, unsigned int index, float x,
                       int a, int b, float y);
extern void func_1DE858(Vector *velocity, Actor *actor, const Vector *point,
                        const Vector *direction, const Actor *source,
                        float strength, float speed);
extern void func_095488(Pool *pool, unsigned int index);

static __inline__ void RemoveFromPool(Pool *pool, Registration *registration)
{
    if (registration->index != 0xFFFF) {
        func_095488(pool, registration->index);
        registration->index = 0xFFFF;
    }
}

int func_16DDA8(Actor *actor, unsigned int event, unsigned int level,
                const Vector *point, const Vector *direction,
                const Actor *source)
{
    State *state = actor->state;
    Registration *registration;

    if (event - 10 < 2) {
        func_07C468(actor, 1);
        return 3;
    }
    if (actor->state_id == 6)
        return 1;

    func_07CB08(actor, 0, 0.125f, 0, 1, 0.0f);
    actor->flags |= 8;
    actor->state_id = 6;
    func_1DE858(&state->velocity, actor, point, direction, source,
                 D_0023A248[level], D_0023A258[level]);

    registration = actor->registration;
    RemoveFromPool(&D_0024A578[registration->group], registration);
    return 3;
}
