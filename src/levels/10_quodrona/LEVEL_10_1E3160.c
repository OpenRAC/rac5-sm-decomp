/* RAC5 role
 * Symbol: func_1E3160
 * Name: JoinArenaAndEnterState
 * Kind: descriptive
 * Subsystem: Enemies / Activation
 * Confidence: high
 * Behavior: Called for a spawned enemy when its controller lets it in, or
 *   directly when it has no controller. Unless the enemy is in state 6 it
 *   claims an arena slot with the limits 0.6 and stores the slot number. It
 *   clears the stored state number and enters the same state again through the
 *   method table, adds the position to the stored bounds and files them in the
 *   collision grid with the flags of its model, and removes the link to the
 *   controller. Returns nothing.
 * Evidence: The function at LEVEL_10:0x1E1988 hands this function to the
 *   controller as a callback and calls it at once when there is no controller.
 *   func_16A450 is the slot request with the same arguments in other enemies,
 *   and func_0955E0 files an entry in one of the two grids of D_00238AF8. The
 *   meaning of state 6 is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1E3160; one complete USA placement
 */

/* LEVEL_10.REL:0x1E3160 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Actor Actor;

typedef struct {
    char pad00[0xC];
    int option0C;
    int option10;
    int option14;
    char pad18[0x1C];
} ModelEntry;

typedef struct {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x37];
    unsigned char mode;
} Model;

typedef struct {
    unsigned short index;
    unsigned char kind;
    unsigned char grid;
    Actor *owner;
    Vec3 low;
    Vec3 high;
    unsigned char next_grid;
    char pad21;
    unsigned short flags;
} Proxy;

typedef struct {
    char pad00[4];
    void (*set_state)(Actor *actor, int state);
} Methods;

typedef struct {
    Methods *methods;
    Proxy proxy;
    char pad28[0x41];
    unsigned char slot;
} State;

typedef struct {
    char pad00[0x30];
    Actor *arena;
    Actor *controller;
} Settings;

struct Actor {
    char pad00[0x30];
    Vec3 position;
    char pad3C[4];
    Model *model;
    unsigned char model_index;
    unsigned char state_id;
    char pad46[0xE];
    Settings *settings;
    State *state;
    char pad5C[8];
    int flags;
};

typedef struct {
    char pad00[0x68];
} Grid;

extern Grid D_00238AF8[2];

extern int func_16A450(Actor *arena, Actor *actor, Settings *settings, float near, float far);
extern void func_0955E0(Grid *grid, Proxy *proxy, Vec3 *low, Vec3 *high, unsigned int flags);

static inline void Add3(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline unsigned int ProxyFlags(const Actor *actor)
{
    Model *model = actor->model;
    ModelEntry *entry = &model->entries[actor->model_index];
    unsigned int base = actor->flags & 0x1420;
    unsigned int alt = base | 1;
    unsigned int flags = base | 0x81;

    if (entry->option0C == 0)
        flags = alt;
    if (entry->option10 != 0)
        flags |= 0x100;
    if (entry->option14 != 0)
        flags |= 0x200;
    if (model->mode == 1)
        flags |= 0x800;
    if (((unsigned int)actor->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static inline void Insert(Proxy *proxy, int grid, Vec3 *low, Vec3 *high, unsigned int flags)
{
    proxy->grid = grid;
    func_0955E0(&D_00238AF8[grid], proxy, low, high, flags);
}

static inline void Reinsert(Proxy *proxy)
{
    Vec3 low;
    Vec3 high;
    Actor *owner = proxy->owner;

    Add3(&low, &proxy->low, &owner->position);
    Add3(&high, &proxy->high, &owner->position);
    Insert(proxy, proxy->next_grid, &low, &high, ProxyFlags(owner) | proxy->flags);
}

void func_1E3160(Actor *actor)
{
    Settings *settings = actor->settings;
    State *state = actor->state;
    int state_id;

    if (actor->state_id != 6)
        state->slot = func_16A450(settings->arena, actor, settings, 0.6f, 0.6f);
    state_id = actor->state_id;
    actor->state_id = 0xFF;
    state->methods->set_state(actor, state_id);
    Reinsert(&state->proxy);
    settings->controller = 0;
}
