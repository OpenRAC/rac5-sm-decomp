/* RAC5 role
 * Symbol: func_18DCD0
 * Name: FarmerBot_Place
 * Kind: inferred
 * Subsystem: Farmer robots / FarmerBot
 * Confidence: medium
 * Behavior: Registers a farmer bot with its arena, when the settings name
 *   one, and stores the member slot; clears the settings' link word. Then it
 *   adds the bot's two-point collision proxy, offset by the owner's position,
 *   to the grid chosen in the state, with flags built from the owner's model
 *   part. In mode 2 it also sets bit 4 in the flags of its arena member.
 * Evidence: The function follows the FarmerBot level_setup slot at
 *   LEVEL_08:0x18DCB0. func_183368 returns the arena slot for an actor and
 *   func_09D190 inserts a proxy into a grid of D_0027E978. The meaning of mode
 *   2 and of member bit 4 is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x18DCD0; one complete USA placement
 */

/* LEVEL_08.REL:0x18DCD0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0xC];
    int w0C;
    int w10;
    int w14;
    char pad18[0x1C];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
    char pad08[0x37];
    unsigned char kind;
} Model;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[4];
    Model *model;
    unsigned char part;
    char pad45[0x1F];
    unsigned int flags;
} Object;

typedef struct {
    char pad00[0x18];
    unsigned char flags;
    char pad19[3];
} Member;

typedef struct {
    char pad00[0x58];
    Member *members;
} Arena;

typedef struct {
    char pad00[0x2C];
    Arena *arena;
    char pad30[4];
    int link;
} Settings;

typedef struct {
    unsigned short id;
    char pad02;
    unsigned char grid;
    Object *owner;
    Vec3 low;
    Vec3 high;
    unsigned char next_grid;
    char pad21;
    unsigned short flags;
} Proxy;

typedef struct {
    Proxy proxy;
    char pad24[0x31];
    unsigned char slot;
} State;

typedef struct {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0xE];
    Settings *settings;
    State *state;
} Actor;

typedef struct {
    char data[0x68];
} Grid;

extern Grid D_0027E978[];

extern int func_183368(Arena *arena, Actor *actor, Settings *settings, float near, float far);
extern void func_09D190(Grid *grid, Proxy *proxy, Vec3 *low, Vec3 *high, unsigned int flags);

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ unsigned int ProxyFlags(Object *o)
{
    Part *part = &o->model->parts[o->part];
    unsigned int base = o->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int bits = base | 0x81;

    if (part->w0C == 0)
        bits = plain;
    if (part->w10 != 0)
        bits |= 0x100;
    if (part->w14 != 0)
        bits |= 0x200;
    if (o->model->kind == 1)
        bits |= 0x800;
    if ((o->flags >> 3) & 1)
        bits |= 0x400;
    return bits;
}

static __inline__ void Register(Proxy *proxy, Vec3 *low, Vec3 *high, unsigned int grid, unsigned int flags)
{
    proxy->grid = grid;
    func_09D190(&D_0027E978[grid], proxy, low, high, flags);
}

static __inline__ void AddProxy(Proxy *proxy)
{
    Object *owner = proxy->owner;
    Vec3 low;
    Vec3 high;

    Add(&low, &proxy->low, &owner->position);
    Add(&high, &proxy->high, &owner->position);
    Register(proxy, &low, &high, proxy->next_grid, ProxyFlags(owner) | proxy->flags);
}

static __inline__ Member *GetMember(Arena *arena, int slot)
{
    return &arena->members[slot];
}

void func_18DCD0(Actor *actor)
{
    Settings *settings = actor->settings;
    State *state = actor->state;

    if (settings->arena != 0)
        state->slot = func_183368(settings->arena, actor, settings, 1.0f, 1.0f);
    settings->link = 0;
    AddProxy(&state->proxy);
    if (actor->mode == 2)
        GetMember(settings->arena, state->slot)->flags |= 4;
}
