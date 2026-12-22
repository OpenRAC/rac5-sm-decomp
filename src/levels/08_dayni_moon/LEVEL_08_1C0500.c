/* RAC5 role
 * Symbol: func_1C0500
 * Name: HandleActorDamage
 * Kind: inferred
 * Subsystem: Actors / Damage
 * Confidence: medium
 * Behavior: Applies damage of a given kind to an actor. Unless the kind is 7
 *   it is refused with 1 when the actor is immune, carries flag 8 or is in
 *   mode 0x10; kind 10 removes the actor at once and returns 3. Otherwise the
 *   health at offset 0x40 of the state drops by the amount: at zero or below
 *   the actor is removed (kind 11) or knocked back and put in mode 0x14, a
 *   counter is raised under a global condition, and 3 is returned. A survivor
 *   may be pushed back into mode 0x13, and 2 is returned.
 * Evidence: func_20A188 and func_014EB8 compute a push from two points and
 *   the source, func_1C1258 changes the mode, and func_0845F8 and func_21D820
 *   run only when the actor goes away. The class of the actor, the meaning of
 *   the damage kinds and the counter at D_002801B0 + 9 are not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1C0500; one complete USA placement
 */

/* LEVEL_08.REL:0x1C0500 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 push;
    float time;
} Knockback;

typedef struct Actor Actor;

typedef struct {
    char pad00[0x24];
    unsigned int type;
} Class;

typedef struct {
    char pad00[0x30];
    void *slots;
    int immune;
    char pad38[6];
    unsigned char flinches;
} Settings;

typedef struct {
    char pad00[0x24];
    Knockback knockback;
    char pad34[0xC];
    float health;
    char pad44[4];
    int flinchTimer;
    unsigned char slot;
} State;

struct Actor {
    char pad00[0x40];
    Class *class;
    unsigned char pad44;
    unsigned char mode;
    char pad46[0xE];
    Settings *settings;
    State *state;
    char pad5C[8];
    unsigned int flags;
};

typedef struct {
    char pad00[9];
    unsigned char kills;
    char pad0A[3];
    unsigned char active;
} Challenge;

extern int D_00264470;
extern Challenge D_002801B0;

extern void func_017980(Actor *actor, int enabled, void *slots, unsigned char slot);
extern void func_21D820(int actor, float scale);
extern void func_21D890(float scale);
extern void func_0845F8(Actor *actor, int notify);
extern void func_20A188(float speed, float spread, Knockback *out, Actor *actor, float *from, float *dir, Actor *source);
extern void func_014EB8(Knockback *out, Actor *actor, float *from, float *dir, Actor *source);
extern void func_1C1258(Actor *actor, int oldMode, int mode);

static inline void StartFlinch(Knockback *out, Actor *actor, float *from, float *dir, Actor *source)
{
    func_014EB8(out, actor, from, dir, source);
    out->time = 0.0f;
}

static inline int InChallenge(void)
{
    int active = D_002801B0.active;

    return active > 0 && active < 0x40;
}

int func_1C0500(Actor *actor, int kind, int flinch, float *from, float *dir, Actor *source, float damage)
{
    Settings *settings = actor->settings;
    State *state = actor->state;

    if (kind != 7) {
        if (settings->immune || (actor->flags & 8))
            return 1;
        if (actor->mode == 0x10)
            return 1;
    }
    if (kind == 6 && state->health > 0.0f) {
        func_017980(actor, 1, settings->slots, state->slot);
    } else if (kind == 7) {
        func_017980(actor, 0, settings->slots, state->slot);
    } else if (kind == 10) {
        func_21D820((int)actor, 0.6f);
        func_21D890(0.6f);
        func_0845F8(actor, 1);
        return 3;
    }
    state->health -= damage;
    if (state->health <= 0.0f) {
        func_017980(actor, 0, settings->slots, state->slot);
        if (kind == 11) {
            func_21D820((int)actor, 0.6f);
            func_21D890(0.6f);
            func_0845F8(actor, 1);
        } else {
            func_20A188(0.26666668f, 0.23333335f, &state->knockback, actor, from, dir, source);
            func_1C1258(actor, actor->mode, 0x14);
        }
        if (D_00264470 == 8 && InChallenge() && (source == 0 || source->class->type != 0x131380AC))
            D_002801B0.kills++;
        return 3;
    }
    if (state->flinchTimer > 0)
        return 2;
    if (!flinch)
        return 2;
    if (actor->mode != 1 || settings->flinches) {
        StartFlinch(&state->knockback, actor, from, dir, source);
        func_1C1258(actor, actor->mode, 0x13);
    }
    return 2;
}
