/* RAC5 role
 * Symbol: func_1CEAC8
 * Name: HandleActorDamage
 * Kind: descriptive
 * Subsystem: Actors / Damage
 * Confidence: medium
 * Behavior: Handles a damage event. It returns 1 while the actor is already
 *   in one of two final states, unless the event is 7. Event 10 finishes the
 *   actor at once. Otherwise event 6 turns the slot flag on while the timer
 *   runs and event 7 turns it off, and the amount is taken from the timer.
 *   When the timer runs out the slot is released; event 11 then finishes the
 *   actor, any other event launches it with a speed chosen by the level,
 *   removes it from its spatial index and starts state 22. It returns 3 when
 *   finished and 2 otherwise, after starting state 27 if the wait value has
 *   passed 1.5.
 * Evidence: func_016F78 sets the flag bit of the actor's slot, func_1DE858
 *   computes a random outward velocity from the two table values, and
 *   func_095488 removes the handle from the pool at D_0024A578. The names of
 *   the events and states are still unknown.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1CEAC8; one complete USA placement
 */

/* LEVEL_03.REL:0x1CEAC8 */
typedef struct {
    char pad_00[0x18];
    unsigned char flags;
    char pad_19[3];
} ActorSlot;

typedef struct {
    char pad_00[0x58];
    ActorSlot *slots;
} ActorSlots;

typedef struct {
    char pad_00[0x10];
    ActorSlots *slots;
} Config;

typedef struct {
    unsigned short handle;
    char pad_02;
    unsigned char pool;
    char pad_04[0x44 - 4];
    float velocity[3];
    char pad_50[0x10];
    float timer;
    float wait;
    unsigned char slot;
} State;

typedef struct Obj {
    char pad_00[0x45];
    unsigned char mode;
    char pad_46[0x54 - 0x46];
    Config *config;
    State *state;
} Obj;

typedef struct {
    char pad_00[0x68];
} Pool;

extern float D_00243DF0[];
extern float D_00243E00[];
extern Pool D_0024A578[];

extern void func_016F78(Obj *o, int enabled, ActorSlots *slots, unsigned char index);
extern void func_1DE858(float speed, float spread, float *out, Obj *obj, float *from, float *dir, Obj *other);
extern void func_095488(Pool *pool, unsigned int index);
extern void func_1CFE00(Obj *o, int state);
extern void func_07C468(Obj *o, int notify);

static __inline__ void Release(Pool *pool, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        func_095488(pool, *handle);
        *handle = 0xFFFF;
    }
}

static __inline__ void ClearActive(ActorSlots *slots, unsigned int index)
{
    ActorSlot *slot = slots->slots + index;

    slot->flags &= ~4;
}

int func_1CEAC8(Obj *o, int event, int level, float amount, float *from, float *dir, Obj *other)
{
    Config *config = o->config;
    State *st = o->state;

    if ((unsigned int)(o->mode - 0x16) < 2 && event != 7)
        return 1;
    if (event == 10) {
finish:
        func_07C468(o, 1);
        return 3;
    }
    if (event == 6 && 0.0f < st->timer) {
        func_016F78(o, 1, config->slots, st->slot);
    } else if (event == 7) {
        func_016F78(o, 0, config->slots, st->slot);
    }
    st->timer -= amount;
    if (st->timer <= 0.0f) {
        func_016F78(o, 0, config->slots, st->slot);
        if (event == 11)
            goto finish;
        if (config->slots != 0)
            ClearActive(config->slots, st->slot);
        func_1DE858(D_00243DF0[level], D_00243E00[level], st->velocity, o, from, dir, other);
        Release(&D_0024A578[st->pool], &st->handle);
        func_1CFE00(o, 0x16);
        return 3;
    }
    if (1.5f <= st->wait && o->mode != 0x1B && level != 0) {
        func_1CFE00(o, 0x1B);
        st->wait = 0.0f;
    }
    return 2;
}
