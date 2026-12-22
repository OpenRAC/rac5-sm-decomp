/* RAC5 role
 * Symbol: func_16D5A0
 * Name: HandleActorDamageEvent
 * Kind: inferred
 * Subsystem: Actors / Damage
 * Confidence: medium
 * Behavior: Events 10 and 11 only call the first helper and return 3. For
 *   other events it returns 1 when the actor is already in state 4. Otherwise
 *   it plays reaction 0, sets flag 8 and state 4, launches the actor along the
 *   given direction with strength and speed taken from two tables by level,
 *   and removes its bounds registration from the matching pool. It then
 *   returns 3.
 * Evidence: The registration at 0x58 holds an index and a pool number;
 *   func_095488 removes the index from one of the 0x68-byte pools at
 *   D_0024A578 and 0xFFFF marks it empty. D_00239FA0 and D_00239FB0 are the
 *   two tables read by level. The meaning of the event numbers is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x16D5A0; one complete USA placement
 */

/* LEVEL_03.REL:0x16D5A0 */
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
    char pad00[0x38];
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

extern const float D_00239FA0[];
extern const float D_00239FB0[];
extern Pool D_0024A578[];

extern void func_07C468(Actor *actor, int notify);
extern void func_07CB08(Actor *actor, unsigned int index, float x,
                       int a, int b, float y);
extern void func_1DE858(Vector *velocity, Actor *actor, const Vector *point,
                       const Vector *direction, const Actor *source,
                       float strength, float speed);
extern void func_095488(Pool *pool, unsigned int index);

static __inline__ void removeFromPool(Pool *pool, Registration *registration)
{
    if (registration->index != 0xFFFF) {
        func_095488(pool, registration->index);
        registration->index = 0xFFFF;
    }
}

static __inline__ void releaseBounds(Registration *registration)
{
    removeFromPool(&D_0024A578[registration->group], registration);
}

int func_16D5A0(Actor *actor, unsigned int event, unsigned int level,
                const Vector *point, const Vector *direction,
                const Actor *source)
{
    State *state = actor->state;

    if (event - 10 < 2) {
        func_07C468(actor, 1);
        return 3;
    }
    if (actor->state_id == 4)
        return 1;

    func_07CB08(actor, 0, 0.125f, 0, 1, 0.0f);
    actor->flags |= 8;
    actor->state_id = 4;
    func_1DE858(&state->velocity, actor, point, direction, source,
                 D_00239FA0[level], D_00239FB0[level]);

    releaseBounds(actor->registration);
    return 3;
}
