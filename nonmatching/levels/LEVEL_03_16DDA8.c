/* USA LEVEL_03.REL 0x16DDA8. Unaccepted reconstruction.
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Representative link 324/324 bytes, 6 differing words.
 * First differing word +0xE8.
 * Reopen when evidence supports this next step.
 * Recover the pool table base and group index live ranges after the velocity update, with the FactoryRotor descriptor ABI.
 */
/* Handles the actor event and clears the current pool registration on transition. */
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

int func_16DDA8(Actor *actor, unsigned int event, unsigned int level,
                const Vector *point, const Vector *direction,
                const Actor *source)
{
    State *state = actor->state;
    Registration *registration;
    Pool *pool;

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
    pool = &D_0024A578[registration->group];
    if (registration->index != 0xFFFF) {
        func_095488(pool, registration->index);
        registration->index = 0xFFFF;
    }
    return 3;
}
