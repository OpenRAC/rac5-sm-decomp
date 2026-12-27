/* RAC5 role
 * Symbol: func_18D2F0
 * Name: HandleActorDamage
 * Kind: descriptive
 * Subsystem: Dayni Moon / Actor
 * Confidence: medium
 * Behavior: Reacts to a hit of the given kind. Kind 10 calls func_0845F8
 *   with 1 and returns 3. For any other kind it returns 1 when the actor is
 *   already in state 13 or 14, and otherwise calls func_017980 for the slot of
 *   the actor. Kind 11 then calls func_0845F8 as well, and every other kind
 *   fills the knockback record with speed and spread just under 0.3 from the hit
 *   position, direction and source and starts state 13. All these paths return
 *   3.
 * Evidence: func_20A188 is the copy of the InitRandomOutwardVelocity and
 *   receives the last three parameters, as in other damage handlers of the
 *   level. func_18D860 is the state transition of the same actor. That kinds
 *   10 and 11 end the actor is inferred from func_0845F8 with argument 1; the
 *   third parameter is not read.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x18E640
 */

/* LEVEL_08.REL:0x18E640 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct State {
    char pad_00[0x24];
    float knockback[4];
    char pad_34[0x21];
    unsigned char slot;
} State;

typedef struct Config {
    char pad_00[0x2C];
    int slots;
} Config;

typedef struct Actor {
    char pad_00[0x45];
    unsigned char mode;
    char pad_46[0xE];
    Config *config;
    State *state;
} Actor;

extern void func_0845F8(Actor *actor, int notify);
extern void func_017980(Actor *actor, int enabled, int slots, unsigned char index);
extern void func_20A188(float speed, float spread, float *out, Actor *actor, float *from, float *direction, Actor *source);
extern void func_18D860(Actor *actor, unsigned char previous, int state);

static __inline__ int IsHurt(Actor *actor)
{
    return (unsigned char)(actor->mode - 13) < 2;
}

int func_18D2F0(Actor *actor, int kind, int amount, float *from, float *direction, Actor *source)
{
    State *state = actor->state;
    Config *config = actor->config;

    if (kind == 10) {
        func_0845F8(actor, 1);
    } else {
        if (IsHurt(actor)) {
            return 1;
        }
        func_017980(actor, 0, config->slots, state->slot);
        if (kind == 11) {
            func_0845F8(actor, 1);
            return 3;
        }
        func_20A188((0.25f * STEP), (0.25f * STEP), state->knockback, actor, from, direction, source);
        func_18D860(actor, actor->mode, 13);
    }
    return 3;
}
