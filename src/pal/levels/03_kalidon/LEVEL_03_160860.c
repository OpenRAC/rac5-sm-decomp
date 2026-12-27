/* RAC5 role
 * Symbol: func_160860
 * Name: TimedEnemy_Hit
 * Kind: descriptive
 * Subsystem: Kalidon / Enemy damage
 * Confidence: medium
 * Behavior: Hit handler of an enemy object. It returns 1 while the enemy is
 *   in modes 0x10, 0x11, 0x13 or 0x14 unless the hit kind is 7, and while its
 *   class record is locked. Kinds 6 and 7 switch a slot effect on or off and
 *   kind 10 removes the enemy at once. Otherwise the damage is taken from its
 *   health: at zero the enemy is thrown away from the attacker, enters mode
 *   0x13 and leaves its proxy pool, or is removed for kind 11, and 3 is
 *   returned; a surviving enemy may enter mode 0x15 and 2 is returned.
 * Evidence: func_1DE858 fills a launch velocity, func_162010 sets the mode,
 *   func_095488 releases an index from a pool of D_0024A578 and func_07C468
 *   tears the object down. The argument layout agrees with the class hit
 *   handlers called with a damage value; the names of the modes and hit kinds
 *   are unknown.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x161BA8
 */

/* LEVEL_03.REL:0x161BA8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Actor Actor;

typedef struct {
    char bytes[0x68];
} Pool;

typedef struct {
    char pad00[0x2C];
    void *slots;
    int locked;
} Class;

typedef struct {
    unsigned short proxyIndex;
    unsigned char pad02;
    unsigned char proxyPool;
    char pad04[0x20];
    float velocity[4];
    char pad34[0xC];
    unsigned char slot;
    char pad41[0x1B];
    float health;
    float stun;
} State;

struct Actor {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0xE];
    Class *info;
    State *state;
};

extern float D_00238F48[];
extern Pool D_0024A578[];

extern void func_016F78(Actor *actor, int enabled, void *slots, unsigned char slot);
extern void func_162010(Actor *actor, int mode);
extern void func_1DE858(float *velocity, Actor *actor, float *from, float *direction, Actor *other, float speed, float spread);
extern void func_095488(Pool *pool, unsigned int index);
extern void func_07C468(Actor *actor, int notify);

static __inline__ void Release(Pool *pool, State *state)
{
    if (state->proxyIndex != 0xFFFF) {
        func_095488(pool, state->proxyIndex);
        state->proxyIndex = 0xFFFF;
    }
}

int func_160860(Actor *actor, float damage, int kind, int flags, float *from, float *direction, Actor *other)
{
    int mode = actor->mode;
    Class *info = actor->info;
    State *state = actor->state;

    if ((mode == 0x13 || mode == 0x14 || (unsigned char)mode == 0x11 || (unsigned char)mode == 0x10) && kind != 7)
        return 1;
    if (kind == 6) {
        func_016F78(actor, 1, info->slots, state->slot);
    } else if (kind == 7) {
        func_016F78(actor, 0, info->slots, state->slot);
    } else if (kind == 10) {
        func_07C468(actor, 1);
        return 3;
    }
    if (info->locked != 0)
        return 1;
    state->health -= damage;
    if (state->health <= 0.0f) {
        func_016F78(actor, 0, info->slots, state->slot);
        if (kind == 11) {
            func_07C468(actor, 1);
        } else {
            func_1DE858(state->velocity, actor, from, direction, other, D_00238F48[flags], (0.21666668f * STEP));
            func_162010(actor, 0x13);
            Release(&D_0024A578[state->proxyPool], state);
        }
        return 3;
    }
    if (actor->mode != 0x15 && state->stun > 1.5f && flags != 0) {
        state->stun = 0.0f;
        func_162010(actor, 0x15);
    }
    return 2;
}
