/* RAC5 role
 * Symbol: func_1D49C0
 * Name: LaunchDormantCreature
 * Kind: inferred
 * Subsystem: Enemies / Activation
 * Confidence: medium
 * Behavior: Acts only in state 8. It moves the collision box of the creature
 *   to its owner, computes the collision flags and files the box in a grid,
 *   sets the start point two units in front of the creature, multiplies the
 *   range by 1.5, goes to state 9 and clears two flags so that the creature is
 *   active.
 * Evidence: func_094EA0 inserts a box into a grid of D_0024A578.
 *   LEVEL_03:0x1D4B60 makes the same insertion for the same state 8. The names
 *   of the states and of the two flags are not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1D49C0; one complete USA placement
 */

/* LEVEL_03.REL:0x1D49C0 */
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
    int flags;
} Object;

typedef struct {
    char pad00[3];
    unsigned char grid;
    Object *owner;
    Vec3 low;
    Vec3 high;
    unsigned char home;
    char pad21;
    unsigned short flags;
} Proxy;

typedef struct {
    float x;
    float z;
    char pad08[0x44];
    float range;
} Settings;

typedef struct {
    char pad00[0x20];
    Vec3 forward;
    char pad2C[4];
    Vec3 position;
    char pad3C[9];
    unsigned char mode;
    char pad46[0xE];
    Settings *settings;
    Proxy *proxy;
    char pad5C[8];
    int flags;
} Creature;

typedef struct {
    char pad00[0x68];
} Grid;

extern Grid D_0024A578[];

extern void func_094EA0(Grid *grid, Proxy *proxy, Vec3 *low, Vec3 *high, unsigned int flags);

static inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline unsigned int GetFlags(Object *object)
{
    Part *part = &object->model->parts[object->part];
    unsigned int base = (object->flags & 0x1420) | 1;
    unsigned int flags = part->solid ? base | 0x80 : base;

    if (part->hittable != 0) {
        flags |= 0x100;
    }
    if (part->climbable != 0) {
        flags |= 0x200;
    }
    if (object->model->kind == 1) {
        flags |= 0x800;
    }
    if (((unsigned int)object->flags >> 3) & 1) {
        flags |= 0x400;
    }
    return flags;
}

static inline void Insert(Proxy *proxy, Vec3 *low, Vec3 *high, unsigned int flags, int grid)
{
    proxy->grid = grid;
    func_094EA0(&D_0024A578[grid], proxy, low, high, flags);
}

static inline void Register(Proxy *proxy)
{
    Object *owner = proxy->owner;
    Vec3 low;
    Vec3 high;

    Add(&low, &proxy->low, &owner->position);
    Add(&high, &proxy->high, &owner->position);
    Insert(proxy, &low, &high, GetFlags(owner) | proxy->flags, proxy->home);
}

void func_1D49C0(Creature *creature)
{
    Proxy *proxy = creature->proxy;
    Settings *settings;

    if (creature->mode == 8) {
        Register(proxy);
        settings = creature->settings;
        settings->x = creature->position.x + creature->forward.x * 2.0f;
        settings->z = creature->position.z + creature->forward.z * 2.0f;
        settings->range *= 1.5f;
        creature->mode = 9;
        creature->flags &= ~0x400;
        creature->flags &= ~0x800;
    }
}
