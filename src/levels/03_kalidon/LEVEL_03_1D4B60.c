/* RAC5 role
 * Symbol: func_1D4B60
 * Name: WakeDormantCreature
 * Kind: inferred
 * Subsystem: Actors / Creature states
 * Confidence: medium
 * Behavior: Wakes a creature that waits in mode 8. It clears one object
 *   flag, files the bounds of its collision proxy at the owner's position with
 *   flags taken from the model part, starts state 0x1D, stores the given delay
 *   and takes a slot at the leader. Other modes are left alone.
 * Evidence: func_094EA0 is the collision grid insertion, D_0024A578 the
 *   array of grids, func_1D3088 the state change and func_168260 the slot
 *   request used by other creatures of the level. The names of the modes are
 *   not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1D4B60; one complete USA placement
 */

/* LEVEL_03.REL:0x1D4B60 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[0x0C];
    int solid;
    int hittable;
    int climbable;
    char pad18[0x34 - 0x18];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
    char pad08[0x3F - 0x08];
    unsigned char kind;
} Model;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[4];
    Model *model;
    unsigned char part;
    char pad45[0x64 - 0x45];
    unsigned int flags;
} Object;

typedef struct {
    char pad00[3];
    unsigned char grid;
    Object *owner;
    Vec3 low;
    Vec3 high;
    unsigned char homeGrid;
    char pad21;
    unsigned short extraFlags;
} Proxy;

typedef struct {
    Proxy proxy;
    char pad24[0x2C - 0x24];
    float delay;
    char pad30[0x7A - 0x30];
    unsigned char slot;
} State;

typedef struct {
    char pad00[0x2C];
    void *leader;
} Settings;

typedef struct {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0x54 - 0x46];
    Settings *settings;
    State *state;
    char pad5C[0x64 - 0x5C];
    int flags;
} Creature;

typedef struct {
    char pad00[0x68];
} Grid;

extern Grid D_0024A578[];

extern void func_094EA0(Grid *grid, Proxy *proxy, Vec3 *low, Vec3 *high, unsigned int flags);
extern int func_168260(void *leader, Creature *creature, Settings *settings, float low, float high);
extern void func_1D3088(Creature *creature, int mode);

static inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline unsigned int ProxyFlags(Object *o)
{
    unsigned int base;
    unsigned int plain;
    unsigned int bits;
    Part *part;

    part = &o->model->parts[o->part];
    base = o->flags & 0x1420;
    plain = base | 1;
    bits = base | 0x81;
    if (part->solid == 0)
        bits = plain;
    if (part->hittable != 0)
        bits |= 0x100;
    if (part->climbable != 0)
        bits |= 0x200;
    if (o->model->kind == 1)
        bits |= 0x800;
    if ((o->flags >> 3) & 1)
        bits |= 0x400;
    return bits;
}

static inline void Link(Proxy *proxy, Vec3 *low, Vec3 *high, int grid, unsigned int flags)
{
    proxy->grid = grid;
    func_094EA0(&D_0024A578[grid], proxy, low, high, flags);
}

static inline void FileProxy(Proxy *proxy)
{
    Vec3 low;
    Vec3 high;
    Object *owner = proxy->owner;

    Add(&low, &proxy->low, &owner->position);
    Add(&high, &proxy->high, &owner->position);
    Link(proxy, &low, &high, proxy->homeGrid, ProxyFlags(owner) | proxy->extraFlags);
}

void func_1D4B60(Creature *creature, float delay)
{
    Settings *settings = creature->settings;
    State *state = creature->state;

    if (creature->mode == 8) {
        creature->flags &= ~0x400;
        FileProxy(&state->proxy);
        func_1D3088(creature, 0x1D);
        state->delay = delay;
        state->slot = func_168260(settings->leader, creature, settings, 0.5f, 1.0f);
    }
}
