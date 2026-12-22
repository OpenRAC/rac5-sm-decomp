/* RAC5 role
 * Symbol: func_160490
 * Name: Drone01::activate
 * Kind: descriptive
 * Subsystem: Actors / Drone
 * Confidence: high
 * Behavior: Clears the 0x6C-byte drone state and installs the update
 *   callback, then resolves the stored offsets of its leader, path and other
 *   linked data and returns 0 when a required one is missing or the mode byte
 *   is 5 or more. In mode 4 it attaches the drone to its carrier or runs
 *   func_162660 instead. It then initializes and registers its collision
 *   proxy, sets two 30-frame delays, reads a tuning value and returns 1.
 * Evidence: The class table names this slot Drone01::activate. func_1619C8
 *   is stored as the update callback, func_013408 and func_094EA0 set up the
 *   proxy in the D_0024A578 grid, and D_00232D00 is indexed by level and by
 *   the slot from func_028170. The purpose of three of the linked pointers is
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x160490; one complete USA placement
 */

/* LEVEL_03.REL:0x160490 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Part {
    char pad00[0xC];
    int w0C;
    int w10;
    int w14;
    char pad18[0x10];
    float scale;
    char pad2C[8];
} Part;

typedef struct Model {
    char pad00[4];
    Part *parts;
    char pad08[0x37];
    unsigned char kind;
} Model;

typedef struct Drone Drone;

typedef struct Hooks {
    char pad00[0xDC];
    void (*update)(Drone *o);
} Hooks;

typedef struct Setup {
    char pad00[0x29];
    unsigned char kind;
    char pad2A[2];
    Drone *leader;
    Drone *carrier;
    char *link34;
    char *path;
    char *link3C;
    char *link40;
} Setup;

typedef struct Proxy {
    unsigned short handle;
    unsigned char kind;
    unsigned char grid;
    Drone *owner;
    Vec3 low;
    Vec3 high;
    unsigned char next_grid;
    char pad21;
    unsigned short flags;
} Proxy;

typedef struct State {
    Proxy proxy;
    char pad24[0x1C];
    int route;
    char pad44[0x18];
    float tuning;
    unsigned char mode;
    char pad61[4];
    unsigned char marker;
    char pad66;
    unsigned char delay;
    char pad68[4];
} State;

struct Drone {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[4];
    Model *model;
    unsigned char part;
    unsigned char mode;
    char pad46[2];
    Hooks *hooks;
    char pad4C[8];
    Setup *setup;
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[0xE];
    unsigned char delay;
    char pad77;
    unsigned int kind_flags;
};

typedef struct Grid {
    char pad00[0x68];
} Grid;

typedef struct Tuning {
    float values[1][4][4];
} Tuning;

extern char *D_0021F414;
extern Tuning D_00232D00;
extern int D_002336F0;
extern Grid D_0024A578[];

extern void *memset(void *dest, int value, unsigned int size);
extern void func_1619C8(Drone *o);
extern void func_162660(Drone *o);
extern int func_02F7B8(Setup *setup, Drone *o);
extern int func_168260(Drone *leader, Drone *o, Setup *setup, float low, float high);
extern void func_16AE70(Drone *carrier, Drone *o, void (*release)(Drone *));
extern void func_013408(Proxy *proxy, Drone *o, int mode, int flags);
extern void func_094EA0(Grid *grid, Proxy *proxy, Vec3 *low, Vec3 *high, unsigned int flags);
extern int func_028170(void);

static __inline__ int ResolveObject(Drone **slot)
{
    unsigned int offset = (unsigned int)*slot;
    Drone *o;

    if (offset == 0)
        return 0;
    o = (Drone *)(D_0021F414 + offset);
    if (o->model == 0) {
        *slot = 0;
        return 0;
    }
    *slot = o;
    return 1;
}

static __inline__ int Resolve(char **slot)
{
    unsigned int offset = (unsigned int)*slot;

    if (offset == 0)
        return 0;
    *slot = D_0021F414 + offset;
    return 1;
}

static __inline__ void Attach(Drone **slot, Drone *o, void (*release)(Drone *))
{
    if (ResolveObject(slot)) {
        if ((*slot)->state->mode < 12)
            func_16AE70(*slot, o, release);
    } else if (release != 0) {
        release(o);
    }
}

static __inline__ void Add(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ unsigned int ProxyFlags(Drone *o)
{
    unsigned int bits;
    unsigned int keep;
    unsigned int plain;
    Part *part;

    part = &o->model->parts[o->part];
    keep = o->flags & 0x1420;
    plain = keep | 1;
    bits = keep | 0x81;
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

static __inline__ void Link(Proxy *proxy, int grid, Vec3 *low, Vec3 *high, unsigned int flags)
{
    proxy->grid = grid;
    func_094EA0(&D_0024A578[grid], proxy, low, high, flags);
}

static __inline__ void Register(Proxy *proxy)
{
    Drone *owner = proxy->owner;
    Vec3 low;
    Vec3 high;

    Add(&low, &proxy->low, &owner->pos);
    Add(&high, &proxy->high, &owner->pos);
    Link(proxy, proxy->next_grid, &low, &high, ProxyFlags(owner) | proxy->flags);
}

static __inline__ float GetTuning(int column)
{
    return D_00232D00.values[D_002336F0 - 1][func_028170()][column];
}

int func_160490(Drone *o)
{
    State *state = o->state;
    Setup *setup = o->setup;

    memset(state, 0, sizeof(State));
    o->kind_flags = (o->kind_flags & 0xFFF0FFFF) | 0x10000;
    if (o->mode >= 5)
        return 0;
    o->hooks->update = func_1619C8;
    o->flags |= 0x1001000;
    func_02F7B8(setup, o);
    if (!ResolveObject(&setup->leader))
        return 0;
    if (o->mode != 3 && o->mode != 4)
        state->route = func_168260(setup->leader, o, setup, 0.5f, 1.0f);
    if (!Resolve(&setup->path))
        return 0;
    Resolve(&setup->link34);
    Resolve(&setup->link3C);
    Resolve(&setup->link40);
    if (o->mode == 4) {
        o->flags |= 0x400;
        Attach(&setup->carrier, o, func_162660);
        setup->kind = 3;
        o->flags |= 0x10;
    }
    o->model->parts[o->part].scale = 1.0f;
    func_013408(&state->proxy, o, 1, 0x1010);
    if (o->mode != 3)
        Register(&state->proxy);
    state->delay = 30;
    state->marker = 51;
    o->delay = 30;
    state->tuning = GetTuning(0);
    return 1;
}
