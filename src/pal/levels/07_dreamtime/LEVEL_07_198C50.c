/* RAC5 role
 * Symbol: func_198C50
 * Name: ActivateElectricGlass
 * Kind: descriptive
 * Subsystem: Level object / Electric glass
 * Confidence: medium
 * Behavior: Activation of the Lvl07EleGlass object. Turns the reference of
 *   the glass actor into an address and returns 0 when it does not resolve;
 *   otherwise marks that actor with flag 0x20, runs its reset method and
 *   unlinks it. Resolves up to five pane references, marking each and giving
 *   it a random drift within 0.1, then the last reference, which must resolve
 *   too. Clears three state values, registers the collision node of the
 *   object, stores a value of the class record 0x9FB7A6DB in D_0021CFE4 and
 *   returns 1.
 * Evidence: The class callback table names Lvl07EleGlass::activate.
 *   func_0973F8 files a node in the collision grid and func_181998 unlinks a
 *   node from its list. What the class record 0x9FB7A6DB and the last
 *   referenced actor are is not known.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x19A0B0
 */

/* LEVEL_07.REL:0x19A0B0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Actor Actor;

typedef struct ModelEntry {
    char pad00[0xC];
    int option_0C;
    int option_10;
    int option_14;
    char pad18[0x1C];
} ModelEntry;

typedef struct Methods {
    char pad00[0x28];
    void (*reset)(Actor *actor);
} Methods;

typedef struct Model {
    char pad00[4];
    ModelEntry *entries;
    char pad08[8];
    Methods *methods;
    char pad14[0x2B];
    unsigned char mode;
} Model;

typedef struct Node {
    int link;
    char pad04[0xA];
    unsigned char kind;
    unsigned char pool;
    Actor *owner;
    int backlink;
} Node;

typedef struct Parameters {
    unsigned int glass;
    unsigned int panes[5];
    unsigned int switch_actor;
} Parameters;

typedef struct State {
    float drift[5];
    float value_14;
    float value_18;
    float value_1C;
    Node node;
} State;

struct Actor {
    char pad00[0x40];
    Model *model;
    unsigned char model_index;
    char pad45[0xF];
    Parameters *parameters;
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[0xE];
    unsigned char group;
    unsigned char subgroup;
};

typedef struct Entry {
    char pad00[0xC];
    int value;
    char pad10[0x14];
    unsigned int id;
    char pad28[0x1C];
} Entry;

typedef struct Table {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} Table;

typedef struct Pool {
    char pad00[0x68];
} Pool;

extern unsigned int D_0021B094;
extern Table *D_0021B090;
extern Pool D_00244FF8[2];
extern int D_0021CFE4;

extern int rand(void);
extern void func_181998(Actor *actor);
extern int func_083F28(float *low, float *high, Actor *actor);
extern void func_0973F8(Pool *pool, Node *node, float *low, float *high, unsigned int flags);

static inline int Resolve(unsigned int *slot)
{
    unsigned int offset = *slot;
    Actor *linked;

    if (offset == 0)
        return 0;
    linked = (Actor *)(D_0021B094 + offset);
    if (linked->model == 0) {
        *slot = 0;
        return 0;
    }
    *slot = (unsigned int)linked;
    return 1;
}

static inline float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.656612873077393e-10f);
}

static inline int IsLarge(float *low, float *high)
{
    float dx = high[0] - low[0];
    float dz = high[2] - low[2];

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static inline unsigned int NodeFlags(Actor *actor)
{
    ModelEntry *entry = &actor->model->entries[actor->model_index];
    unsigned int base = actor->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

    if (entry->option_0C == 0)
        flags = plain;
    if (entry->option_10 != 0)
        flags |= 0x100;
    if (entry->option_14 != 0)
        flags |= 0x200;
    if (actor->model->mode == 1)
        flags |= 0x800;
    if ((actor->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static inline void RegisterNode(Actor *actor, Node *node, unsigned int flags)
{
    float low[4];
    float high[4];

    if (func_083F28(low, high, node->owner)) {
        int large = IsLarge(low, high);

        node->pool = large;
        func_0973F8(&D_00244FF8[large], node, low, high, flags);
    }
}

static inline void SetupNode(Actor *actor, Node *node)
{
    node->kind = 2;
    node->owner = actor;
    node->backlink = 0;
    node->link = 0;
}

static inline Entry *FindEntry(unsigned int id)
{
    Table *table = D_0021B090;
    unsigned int i;

    for (i = 0; i < table->count; i++) {
        if (table->entries[i].id == id)
            return &table->entries[i];
    }
    return 0;
}

int func_198C50(Actor *actor)
{
    Parameters *p = actor->parameters;
    State *state = actor->state;
    Entry *entry;
    unsigned int i;

    if (!Resolve(&p->glass))
        return 0;
    ((Actor *)p->glass)->flags |= 0x20;
    if (((Actor *)p->glass)->model->methods->reset != 0)
        ((Actor *)p->glass)->model->methods->reset((Actor *)p->glass);
    func_181998((Actor *)p->glass);
    for (i = 0; i < 5; i++) {
        if (Resolve(&p->panes[i])) {
            ((Actor *)p->panes[i])->flags |= 0x20;
            state->drift[i] = RandomFloat(-(0.10000000894069672f * STEP), (0.10000000894069672f * STEP));
        }
    }
    if (!Resolve(&p->switch_actor))
        return 0;
    state->value_14 = 0.0f;
    state->value_18 = 0.0f;
    state->value_1C = 0.0f;
    SetupNode(actor, &state->node);
    RegisterNode(actor, &state->node, NodeFlags(actor) | 0x1000);
    entry = FindEntry(0x9FB7A6DB);
    D_0021CFE4 = entry->value;
    actor->group = 30;
    actor->subgroup = 50;
    return 1;
}
