/* RAC5 role
 * Symbol: func_1CEAD0
 * Name: TMRobotHeadB_Start
 * Kind: inferred
 * Subsystem: Robots / TMRobotHeadB
 * Confidence: medium
 * Behavior: Starts an actor for an arena. It stores the actor's x and z
 *   position and direction in the state, installs func_1CE800 as the model
 *   callback and enters mode 6. It stores the arena and the given value in the
 *   settings, copies three words from the source record, clears flag bits 4
 *   and 5, takes a slot in the arena, runs the two set-up functions for the
 *   settings and the proxy, adds the actor's collision proxy to the grid and
 *   transforms D_00242CB0 by the actor's matrix into the state.
 * Evidence: The function lies between the TMRobotHeadB and TMRobotTorsoB
 *   class slots of LEVEL_01. func_177C68 returns a free arena slot,
 *   func_013200 fills the two-point proxy and func_098368 inserts it into the
 *   grid table D_00249EF8. The meaning of mode 6 and of the copied words is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1CEAD0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1CEAD0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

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
    char pad00[0x10];
    int w10;
    int w14;
    int w18;
} Source;

typedef struct Arena Arena;

typedef struct {
    char pad00[0x10];
    int w10;
    int w14;
    int w18;
    char pad1C[0x10];
    Arena *arena;
    char pad30[4];
    int w34;
} Settings;

typedef struct Actor Actor;

typedef struct {
    unsigned short id;
    char pad02;
    unsigned char grid;
    Actor *owner;
    Vec3 low;
    Vec3 high;
    unsigned char next_grid;
    char pad21;
    unsigned short flags;
} Proxy;

typedef struct {
    float x, z;
    float direction_x, direction_z;
} Heading;

typedef struct {
    Proxy proxy;
    char pad24[0xC];
    Heading heading;
    char pad40[4];
    Vec3 offset;
    char pad50[0x10];
    unsigned char slot;
    char pad61[2];
    unsigned char b63;
} State;

typedef struct {
    char pad00[0xDC];
    void (*update)(Actor *actor);
} Callbacks;

struct Actor {
    char pad00[0x20];
    Vec4 direction;
    Vec4 position;
    Model *model;
    unsigned char part;
    char pad45[3];
    Callbacks *callbacks;
    char pad4C[8];
    Settings *settings;
    State *state;
    char pad5C[8];
    int flags;
};

typedef struct {
    char data[0x68];
} Grid;

extern Grid D_00249EF8[];
extern Vec3 D_00242CB0;

extern void func_013200(Proxy *proxy, Actor *owner, int mode, int flags);
extern int func_02F5D0(unsigned char *settings, void *owner);
extern void func_098368(Grid *grid, unsigned short *handle, const Vec3 *low, const Vec3 *high, unsigned int flags);
extern void func_131F20(Vec3 *out, Actor *matrix, const Vec3 *in);
extern int func_177C68(Arena *arena, Actor *actor, int extra, float near, float far);
extern void func_1CDCA0(Actor *actor, int mode);
extern void func_1CE800(Actor *actor);

static __inline__ void SetHeading(Heading *heading, float x, float z, float direction_x, float direction_z)
{
    heading->x = x;
    heading->z = z;
    heading->direction_x = direction_x;
    heading->direction_z = direction_z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ unsigned int ProxyFlags(Actor *actor)
{
    Part *part = &actor->model->parts[actor->part];
    unsigned int flags = actor->flags;
    unsigned int base = flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int bits = base | 0x81;

    if (part->w0C == 0)
        bits = plain;
    if (part->w10 != 0)
        bits |= 0x100;
    if (part->w14 != 0)
        bits |= 0x200;
    if (actor->model->kind == 1)
        bits |= 0x800;
    if ((flags >> 3) & 1)
        bits |= 0x400;
    return bits;
}

static __inline__ void Register(Proxy *proxy, Vec3 *low, Vec3 *high, unsigned int grid, unsigned int flags)
{
    proxy->grid = grid;
    func_098368(&D_00249EF8[grid], &proxy->id, low, high, flags);
}

static __inline__ void AddProxy(Proxy *proxy)
{
    Actor *owner = proxy->owner;
    Vec3 low;
    Vec3 high;

    Add(&low, &proxy->low, (Vec3 *)&owner->position);
    Add(&high, &proxy->high, (Vec3 *)&owner->position);
    Register(proxy, &low, &high, proxy->next_grid, ProxyFlags(owner) | proxy->flags);
}

void func_1CEAD0(Actor *actor, Arena *arena, int value, Source *source)
{
    State *state = actor->state;
    Settings *settings = actor->settings;

    SetHeading(&state->heading, actor->position.x, actor->position.z, actor->direction.x, actor->direction.z);
    state->b63 = 15;
    actor->callbacks->update = func_1CE800;
    func_1CDCA0(actor, 6);
    settings->arena = arena;
    settings->w34 = value;
    settings->w10 = source->w10;
    settings->w14 = source->w14;
    settings->w18 = source->w18;
    actor->flags &= ~0x20;
    actor->flags &= ~0x10;
    state->slot = func_177C68(settings->arena, actor, (int)settings, 0.7f, 1.2f);
    func_02F5D0((unsigned char *)settings, actor);
    func_013200(&state->proxy, actor, 0, 0x1010);
    AddProxy(&state->proxy);
    func_131F20(&state->offset, actor, &D_00242CB0);
}
