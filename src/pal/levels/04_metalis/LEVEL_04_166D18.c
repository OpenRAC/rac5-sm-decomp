/* RAC5 role
 * Symbol: func_166D18
 * Name: HitTouchedTarget
 * Kind: inferred
 * Subsystem: Actors / Contact
 * Confidence: medium
 * Behavior: Does nothing until the actor's timer has reached a sixth of a
 *   second. Then it offers the hit to func_1E47F0 with a strength of 3, or 4
 *   when the actor is charged, and when that succeeds it passes the actor's
 *   forward direction times 20 to func_012290.
 * Evidence: The second argument is the touched object, and func_1E47F0 gets
 *   both objects, the timer and the strength. That func_012290 pushes the hero
 *   is likely but not proven.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x168038
 */

/* LEVEL_04.REL:0x168038 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float timer;
    char pad_04[0x86];
    unsigned char charged;
} State;

typedef struct {
    char pad_00[0x20];
    Vec3 forward;
    char pad_2C[0x2C];
    State *state;
} Actor;

extern int func_1E47F0(Actor *actor, Actor *target, float strength, float damage);
extern void func_012290(Vec3 *delta);

static __inline__ void Scale(Vec3 *out, const Vec3 *in, float k)
{
    out->x = in->x * k;
    out->y = in->y * k;
    out->z = in->z * k;
}

void func_166D18(Actor *actor, Actor *target)
{
    State *state = actor->state;
    Vec3 push;

    if (state->timer < (0.16666667f * STEP))
        return;
    if (func_1E47F0(actor, target, state->timer, state->charged ? 4.0f : 3.0f)) {
        Scale(&push, &actor->forward, 20.0f);
        func_012290(&push);
    }
}
