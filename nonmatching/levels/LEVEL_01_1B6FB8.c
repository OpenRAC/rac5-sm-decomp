/* RAC5 role
 * Symbol: func_1B6FB8
 * Name: ActivateTeleporter
 * Kind: descriptive
 * Subsystem: Level objects / Teleporter
 * Confidence: medium
 * Behavior: Activates a teleporter. It finds the destination record with
 *   the key of the actor, resolves the two actors of its parameters, sets
 *   whether it is unlocked from an item, an index or the progress of the
 *   destination, reads the clock when the teleporter shows it, and
 *   registers the collision node. Returns 0 when no destination or first
 *   actor exists.
 * Evidence: D_00228098 holds 23 destination records with a key.
 *   func_0276F0, func_027408 and func_027680 answer the three unlock
 *   questions, sceCdReadClock and sceScfGetLocalTimefromRTC give the time.
 *   The meaning of flag 0x20 is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1B6FB8; 8 USA placements
 */

/* USA LEVEL_01.REL:0x1B6FB8, 864 bytes, 8 placements; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 864 bytes; 7 differing words by position, 7 after alignment; first difference
 * +0xC. No matching credit.
 * Remaining difference: registers of the first block only: retail holds the two compared
 * keys in $v1 and $v0, this source in $a0 and $v1. One more instruction between the two
 * loads when registers are assigned would give the retail order.
 * Reopen with a table lookup that has another statement in that block.
 */
/* LEVEL_01:0x1B6FB8 -- activates a teleporter: finds its destination record, resolves its references, sets whether it is unlocked and registers its collision node. */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    int key;
    int field_04;
    int field_08;
    int unlock_offset;
} Destination;

typedef struct {
    unsigned char pad_00[0xC];
    int option_0C;
    int option_10;
    int option_14;
    unsigned char pad_18[0x1C];
} ModelEntry;

typedef struct {
    unsigned char pad_00[4];
    ModelEntry *entries;
    unsigned char pad_08[0x37];
    unsigned char mode;
} Model;

typedef struct {
    unsigned char pad_00[0x40];
    Model *model;
} LinkedActor;

typedef struct {
    int first_actor;
    int second_actor;
    int base_offset;
    int unlock_index;
    int first_index;
    unsigned char shows_clock;
    signed char item;
} Parameters;

typedef struct Actor Actor;

typedef struct {
    unsigned short link;
    unsigned char kind;
    unsigned char pool;
    Actor *owner;
} Node;

typedef struct {
    Node node;
    Destination *destination;
} State;

struct Actor {
    unsigned char pad_00[0x40];
    Model *model;
    unsigned char model_index;
    unsigned char unlocked;
    unsigned char pad_46[0xE];
    Parameters *parameters;
    State *state;
    int key;
    unsigned char pad_60[4];
    unsigned int flags;
    unsigned char pad_68[0xF];
    unsigned char field_77;
};

typedef struct {
    unsigned char status;
    unsigned char second;
    unsigned char minute;
    unsigned char hour;
    unsigned char pad;
    unsigned char day;
    unsigned char month;
    unsigned char year;
} Clock;

typedef struct {
    unsigned char pad_00[0x68];
} Pool;

extern Destination D_00228098[0x17];
extern int D_00206D94;
extern unsigned int D_001F3FB8;
extern int D_00208E50;
extern int D_00208E54;
extern float D_00208E58;
extern unsigned int D_00208E5C;
extern Pool D_0022F6F8[];

extern void sceCdReadClock(Clock *clock);
extern void sceScfGetLocalTimefromRTC(Clock *clock);
extern int func_027408(int offset, unsigned char mask);
extern unsigned char func_027680(unsigned int index);
extern unsigned char func_0276F0(unsigned int index);
extern void func_07CB58(Actor *actor, float time, unsigned int index);
extern int func_081D90(Vec4 *low, Vec4 *high, Actor *actor);
extern void func_095270(Pool *pool, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);

static inline int ResolveActor(int *slot)
{
    int offset = *slot;
    LinkedActor *linked;

    if (offset == 0)
        return 0;
    linked = (LinkedActor *)(D_00206D94 + offset);
    if (linked->model == 0) {
        *slot = 0;
        return 0;
    }
    *slot = (int)linked;
    return 1;
}

static inline int ResolveOffset(int *slot)
{
    int offset = *slot;

    if (offset == 0)
        return 0;
    *slot = D_00206D94 + offset;
    return 1;
}

static inline int IsWide(const Vec4 *low, const Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static inline void RegisterNode(Actor *actor, Node *node)
{
    Vec4 low;
    Vec4 high;
    ModelEntry *entry;
    unsigned int flags;

    node->kind = 2;
    node->link = 0xFFFF;
    node->owner = actor;
    entry = &actor->model->entries[actor->model_index];
    flags = (actor->flags & 0x1420) | 1;
    if (entry->option_0C != 0)
        flags |= 0x80;
    if (entry->option_10 != 0)
        flags |= 0x100;
    if (entry->option_14 != 0)
        flags |= 0x200;
    if (actor->model->mode == 1)
        flags |= 0x800;
    if ((actor->flags >> 3) & 1)
        flags |= 0x400;
    if (func_081D90(&low, &high, actor)) {
        int wide = IsWide(&low, &high);

        node->pool = wide;
        func_095270(&D_0022F6F8[wide], node, &low, &high, flags);
    }
}

static inline int FromBcd(unsigned char value)
{
    return (value >> 4) * 10 + (value & 0xF);
}

int func_1B6FB8(Actor *actor)
{
    State *state = actor->state;
    Parameters *parameters = actor->parameters;
    unsigned int i;

    state->destination = 0;
    for (i = 0; i < 0x17; i++) {
        if (D_00228098[i].key == actor->key) {
            state->destination = &D_00228098[i];
            break;
        }
    }
    if (state->destination == 0)
        return 0;
    if (!ResolveActor(&parameters->first_actor) && parameters->first_index == -1)
        return 0;
    ResolveActor(&parameters->second_actor);
    if (actor->unlocked == 0) {
        if (parameters->item != 0) {
            if (func_0276F0(parameters->item))
                actor->unlocked = 1;
            else
                actor->flags |= 0x20;
        } else if (parameters->unlock_index == 0) {
            if (func_027408(state->destination->unlock_offset, 0xFF)) {
                actor->unlocked = 1;
            } else {
                actor->flags |= 0x20;
                ResolveOffset(&parameters->base_offset);
            }
        } else {
            if (func_027680(parameters->unlock_index))
                actor->unlocked = 1;
            else
                actor->flags |= 0x20;
        }
    }
    if (parameters->shows_clock) {
        Clock clock;

        sceCdReadClock(&clock);
        sceScfGetLocalTimefromRTC(&clock);
        D_00208E50 = FromBcd(clock.hour);
        D_00208E54 = FromBcd(clock.minute);
        D_00208E58 = (float)(clock.second >> 4) * 10.0f + (float)(clock.second & 0xF);
        D_00208E5C = D_001F3FB8;
    }
    actor->field_77 = 0x3C;
    RegisterNode(actor, &state->node);
    func_07CB58(actor, 0.0f, 1);
    return 1;
}
