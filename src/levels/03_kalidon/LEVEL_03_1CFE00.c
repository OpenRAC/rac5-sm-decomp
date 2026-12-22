/* RAC5 role
 * Symbol: func_1CFE00
 * Name: SetEnemyState
 * Kind: descriptive
 * Subsystem: Enemy / State machine
 * Confidence: medium
 * Behavior: Changes the state byte of an enemy when the new state differs.
 *   Each state from 6 to 27 starts its own animation or pose and does the
 *   matching setup: it marks or releases the slot of the enemy in its group,
 *   copies a target position into the enemy data, chooses a random slot or
 *   waiting time, sets object flags or enlarges the scale by half. States
 *   without a case only store the new value.
 * Evidence: func_07CB08 starts an animation by index with a blend time of
 *   0.125 and func_07C938 sets a fixed pose. func_167F50 and func_1680C8 act
 *   on the group with the slot index that is also used for the slot flags. The
 *   names of the states and of the enemy are not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1CFE00; one complete USA placement
 */

/* LEVEL_03.REL:0x1CFE00 */
typedef struct {
    unsigned char pad00[0x18], flags, pad19[3];
} Entry;
typedef struct {
    Entry entries[12];
} EntryList;
typedef struct {
    unsigned char pad00[0x58];
    EntryList *list;
} EffectOwner;
typedef struct {
    unsigned char pad00[0x10];
    float x;
    unsigned char pad14[4];
    float z;
} Position;
typedef struct {
    unsigned char pad00[4];
    Position *target;
} PositionSource;
typedef struct Actor Actor;
typedef struct {
    unsigned char pad00[0x0c];
    PositionSource *positions;
    EffectOwner *effects;
    float x, z;
    unsigned char pad1c[0x24];
    float f40;
} ActorData;
typedef struct {
    unsigned char pad00[0x40];
    Actor *target;
    unsigned char pad44[0x24], index, ready, random_slot;
} ActorState;
struct Actor {
    unsigned char pad00[0x30];
    float x;
    unsigned char pad34[4];
    float z;
    unsigned char pad3c[9], state, counter, pad47[0x0d];
    ActorData *data;
    ActorState *transition;
    unsigned char pad5c[8];
    unsigned int flags;
    unsigned char pad68[8];
    float timer;
};

extern int rand(void);
extern void func_07C938(Actor *actor, float offset, unsigned int index);
extern void func_07CB08(Actor *actor, unsigned int index, float blend,
                        int arg, int mode, float offset);
extern void func_167F50(EffectOwner *owner, int index);
extern void func_1680C8(EffectOwner *owner, int index);
extern float func_026DA8(void);

static __inline__ void MarkEntry(EffectOwner *owner, int index)
{
    Entry *entry = &owner->list->entries[index];

    entry->flags |= 4;
}

static __inline__ int Random(int count)
{
    return rand() % count;
}

static __inline__ float RandomRange(float low, float high)
{
    return (float)rand() * (1.0f / 2147483648.0f) * (high - low) + low;
}

void func_1CFE00(Actor *actor, int state)
{
    ActorData *data = actor->data;
    ActorState *transition = actor->transition;
    EffectOwner *effects;
    Position *target;
    Actor *other;
    int index;

    if (actor->state == state)
        return;

    switch (state) {
    case 6:
        func_07C938(actor, 0.0f, 7);
        if (data->effects)
            MarkEntry(data->effects, transition->index);
        break;
    case 7:
        func_07CB08(actor, 8, 0.125f, 0, 1, 0.0f);
        break;
    case 8:
        func_07CB08(actor, 9, 0.125f, 0, 1, 0.0f);
        break;
    case 9:
        actor->flags |= 0x20;
        break;
    case 11:
        func_07CB08(actor, 0, 0.125f, 0, 1, 0.0f);
        break;
    case 12:
        data->f40 *= 1.5f;
        func_07CB08(actor, 10, 0.125f, 0, 1, 0.0f);
        break;
    case 13:
        func_07CB08(actor, 2, 0.125f, 0, 1, 0.0f);
        func_167F50(data->effects, transition->index);
        break;
    case 15:
        actor->counter = 1;
        func_07CB08(actor, 3, 0.125f, 0, 1, 0.0f);
        break;
    case 16:
        func_07CB08(actor, 0, 0.125f, 0, 1, 0.0f);
        actor->timer = func_026DA8();
        break;
    case 17:
        transition->ready = 1;
        target = data->positions->target;
        data->x = target->x;
        data->z = target->z;
        func_07CB08(actor, 1, 0.125f, 0, 1, 0.0f);
        break;
    case 19:
        transition->random_slot = Random(4);
        break;
    case 20:
        actor->timer = RandomRange(0.0f, 5.0f);
        func_07CB08(actor, 0, 0.125f, 0, 1, 0.0f);
        break;
    case 21:
        if (data->effects)
            MarkEntry(data->effects, transition->index);
        other = transition->target;
        data->x = other->x;
        data->z = other->z;
        func_07CB08(actor, 2, 0.125f, 0, 1, 0.0f);
        break;
    case 22:
        actor->flags |= 8;
        index = transition->index;
        effects = data->effects;
        if (effects->list->entries[index].flags & 1)
            func_1680C8(effects, index);
        func_07CB08(actor, 4, 0.125f, 0, 1, 0.0f);
        break;
    case 23:
        actor->flags |= 0x40000;
        func_07CB08(actor, 6, 0.125f, 0, 1, 0.0f);
        break;
    case 25:
        actor->timer = 3.0f;
        func_07CB08(actor, 0, 0.125f, 0, 1, 0.0f);
        break;
    case 26:
        func_07CB08(actor, 2, 0.125f, 0, 1, 0.0f);
        break;
    case 27:
        func_07CB08(actor, 16, 0.125f, 0, 1, 0.0f);
        break;
    }

    actor->state = state;
}
