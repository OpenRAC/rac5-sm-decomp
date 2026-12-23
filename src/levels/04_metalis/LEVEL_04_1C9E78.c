/* RAC5 role
 * Symbol: func_1C9E78
 * Name: ActivateTeleporter
 * Kind: descriptive
 * Subsystem: Level objects / Teleporter
 * Confidence: high
 * Behavior: Prepares a teleporter when its level part becomes active. It
 *   looks up the destination record with the key of the object in a table of
 *   23 entries and returns 0 when there is none. It turns the stored offsets
 *   of the two linked actors into pointers, or clears them when the actor has
 *   no model, and returns 0 when neither the first actor nor a first index
 *   exists. It then decides from an item, a level flag or an unlock index
 *   whether the teleporter is unlocked, stores the current hour, minute and
 *   second when the teleporter shows a clock, and registers its collision node
 *   with flags taken from the model entry. It returns 1.
 * Evidence: The class callback table names this function as
 *   Teleporter::activate. sceCdReadClock and sceScfGetLocalTimefromRTC fill
 *   the clock, whose bytes are converted from decimal digits, and func_098368
 *   receives the node, two corner points and the flags. What func_07FFB8
 *   starts and the meaning of the model entry options are not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1C9E78; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1C9E78 */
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
    const Destination *destination;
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

extern const Destination D_00242358[0x17];
extern int D_002201B4;
extern unsigned int D_0020D138;
extern int D_002226A8;
extern int D_002226AC;
extern float D_002226B0;
extern unsigned int D_002226B4;
extern Pool D_00249EF8[];

extern void sceCdReadClock(Clock *clock);
extern void sceScfGetLocalTimefromRTC(Clock *clock);
extern int func_027098(int offset, unsigned char mask);
extern unsigned char func_027310(unsigned int index);
extern unsigned char func_027380(unsigned int index);
extern void func_07FFB8(Actor *actor, float time, unsigned int index);
extern int func_0851A0(Vec4 *low, Vec4 *high, Actor *actor);
extern void func_098368(Pool *pool, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);

static inline int ResolveActor(int *slot)
{
    int offset = *slot;
    LinkedActor *linked;

    if (offset == 0)
        return 0;
    linked = (LinkedActor *)(D_002201B4 + offset);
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
    *slot = D_002201B4 + offset;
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
    if (func_0851A0(&low, &high, actor)) {
        int wide = IsWide(&low, &high);

        node->pool = wide;
        func_098368(&D_00249EF8[wide], node, &low, &high, flags);
    }
}

static inline int FromBcd(unsigned char value)
{
    return (value >> 4) * 10 + (value & 0xF);
}

int func_1C9E78(Actor *actor)
{
    Parameters *parameters = actor->parameters;
    State *state = actor->state;
    unsigned int i;

    state->destination = 0;
    for (i = 0; i < 0x17; i++) {
        if (D_00242358[i].key == actor->key) {
            state->destination = &D_00242358[i];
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
            if (func_027380(parameters->item))
                actor->unlocked = 1;
            else
                actor->flags |= 0x20;
        } else if (parameters->unlock_index == 0) {
            if (func_027098(state->destination->unlock_offset, 0xFF)) {
                actor->unlocked = 1;
            } else {
                actor->flags |= 0x20;
                ResolveOffset(&parameters->base_offset);
            }
        } else {
            if (func_027310(parameters->unlock_index))
                actor->unlocked = 1;
            else
                actor->flags |= 0x20;
        }
    }
    if (parameters->shows_clock) {
        Clock clock;

        sceCdReadClock(&clock);
        sceScfGetLocalTimefromRTC(&clock);
        D_002226A8 = FromBcd(clock.hour);
        D_002226AC = FromBcd(clock.minute);
        D_002226B0 = (float)(clock.second >> 4) * 10.0f + (float)(clock.second & 0xF);
        D_002226B4 = D_0020D138;
    }
    actor->field_77 = 0x3C;
    RegisterNode(actor, &state->node);
    func_07FFB8(actor, 0.0f, 1);
    return 1;
}
