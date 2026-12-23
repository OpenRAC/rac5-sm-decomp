/* RAC5 role
 * Symbol: func_1D4D00
 * Name: LeaveCarrier
 * Kind: inferred
 * Subsystem: Enemies / Carried riders
 * Confidence: medium
 * Behavior: Lets a carried object go on its own: it registers its bounds
 *   again, asks func_168260 for a route from its leader, stores a target point
 *   7.5 units ahead in the horizontal plane, changes state with func_1D3088
 *   and value 0x1C, and clears its carrier.
 * Evidence: The bounds are entered in the pool D_0024A578 with func_094EA0.
 *   The carrier field is cleared last, which suggests that this is the
 *   callback used when the carrier drops the rider. The names of the objects
 *   are not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1D4D00; one complete USA placement
 */

/* LEVEL_03.REL:0x1D4D00 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0xC];
    int option_0C;
    int option_10;
    int option_14;
    char pad_18[0x34 - 0x18];
} Model;

typedef struct {
    char pad_00[4];
    Model *models;
    char pad_08[0x37];
    unsigned char kind;
} Class;

typedef struct Moby Moby;

typedef struct {
    unsigned short slot;
    char pad_02;
    unsigned char active_pool;
    Moby *owner;
    Vec3 low;
    Vec3 high;
    unsigned char pool;
    char pad_21;
    unsigned short extra_flags;
} Bounds;

typedef struct {
    Bounds bounds;
    char pad_24[0x56];
    unsigned char route;
} State;

typedef struct {
    float x, z;
    char pad_08[0x24];
    Moby *leader;
    char pad_30[8];
    void *carrier;
} Setup;

struct Moby {
    char pad_00[0x20];
    Vec3 forward;
    char pad_2C[4];
    Vec3 position;
    char pad_3C[4];
    Class *class_data;
    unsigned char model;
    char pad_45[0xF];
    Setup *setup;
    State *state;
    char pad_5C[8];
    unsigned int flags;
};

typedef struct {
    char pad_00[0x68];
} Pool;

extern Pool D_0024A578[];
extern void func_094EA0(Pool *pool, unsigned short *slot, Vec3 *low, Vec3 *high, unsigned int flags);
extern int func_168260(Moby *leader, Moby *moby, Setup *setup, float low, float high);
extern void func_1D3088(Moby *moby, int state);

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ unsigned int GetGridFlags(const Moby *moby)
{
    const Model *model = &moby->class_data->models[moby->model];
    unsigned int flags = (moby->flags & 0x1420) | 1 | (model->option_0C ? 0x80 : 0);

    if (model->option_10)
        flags |= 0x100;
    if (model->option_14)
        flags |= 0x200;
    if (moby->class_data->kind == 1)
        flags |= 0x800;
    if ((moby->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static __inline__ void Register(Bounds *bounds)
{
    const Moby *owner = bounds->owner;
    Vec3 low;
    Vec3 high;
    unsigned int flags;
    unsigned int pool;

    Add(&low, &bounds->low, &owner->position);
    Add(&high, &bounds->high, &owner->position);
    flags = GetGridFlags(owner);
    pool = bounds->pool;
    bounds->active_pool = pool;
    func_094EA0(&D_0024A578[pool], &bounds->slot, &low, &high, flags | bounds->extra_flags);
}

void func_1D4D00(Moby *moby)
{
    State *state = moby->state;
    Setup *setup = moby->setup;

    Register(&state->bounds);
    state->route = func_168260(setup->leader, moby, setup, 0.5f, 1.0f);
    setup->x = moby->position.x + moby->forward.x * 7.5f;
    setup->z = moby->position.z + moby->forward.z * 7.5f;
    func_1D3088(moby, 0x1C);
    setup->carrier = 0;
}
