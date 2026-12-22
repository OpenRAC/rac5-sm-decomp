/* RAC5 role
 * Symbol: func_154C50
 * Name: ActivateBoltCrankBolt
 * Kind: descriptive
 * Subsystem: Objects / Bolt crank
 * Confidence: high
 * Behavior: Marks the bolt as active and looks up its sound once. If the
 *   bolt's key is already recorded it enters state 2 and is lowered by 0.25,
 *   otherwise its timer is set to 10 and it is raised by 0.25. It then
 *   attaches its bounds record, offsets the two bound points by the owner's
 *   position and registers them in the pool with the owner's collision flags;
 *   it returns 1.
 * Evidence: It is the activate callback of class BoltCrankBolt; func_0285D0
 *   tests a key saved earlier, func_1282D0 finds a sound by signature and
 *   func_094EA0 registers two points in a pool of D_0024A578. The unit of the
 *   timer is unknown.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x154C50; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x154C50 */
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

typedef struct {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[4];
    Class *class_data;
    unsigned char model;
    char pad_45[0x1F];
    unsigned int flags;
} Owner;

typedef struct {
    unsigned short slot;
    char pad_02;
    unsigned char active_pool;
    Owner *owner;
    Vec3 low;
    Vec3 high;
    unsigned char pool;
    char pad_21;
    unsigned short extra_flags;
} Bounds;

typedef struct {
    char pad_00[0x34];
    float height;
    char pad_38[0x0D];
    unsigned char state;
    char pad_46[0x12];
    Bounds *bounds;
    int key;
    char pad_60[4];
    unsigned int flags;
    char pad_68[8];
    float timer;
} Bolt;

typedef struct {
    char pad_00[0x68];
} Pool;

extern Pool D_0024A578[];
extern int D_0021FAAC[1];
extern int func_1282D0(unsigned int signature);
extern int func_0285D0(int key);
extern void func_013408(Bounds *bounds, Bolt *bolt, int mode, int value);
extern void func_094EA0(Pool *pool, unsigned short *slot, Vec3 *low, Vec3 *high, unsigned int flags);

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

int func_154C50(Bolt *bolt)
{
    Bounds *bounds;
    Owner *owner;
    Model *model;
    Vec3 low;
    Vec3 high;
    unsigned int base;
    unsigned int plain;
    unsigned int flags;
    unsigned char pool;

    bolt->flags |= 0x1000;
    if (D_0021FAAC[0] == 0)
        D_0021FAAC[0] = func_1282D0(0x49209707);
    if (func_0285D0(bolt->key)) {
        bolt->state = 2;
        bolt->height += -0.25f;
    } else {
        bolt->timer = 10.0001993f;
        bolt->height += 0.25f;
    }

    bounds = bolt->bounds;
    func_013408(bounds, bolt, 1, 0);
    owner = bounds->owner;
    Add(&low, &bounds->low, &owner->position);
    Add(&high, &bounds->high, &owner->position);
    model = &owner->class_data->models[owner->model];
    base = owner->flags & 0x1420;
    plain = base | 1;
    flags = base | 0x81;
    if (model->option_0C == 0)
        flags = plain;
    if (model->option_10)
        flags |= 0x100;
    if (model->option_14)
        flags |= 0x200;
    if (owner->class_data->kind == 1)
        flags |= 0x800;
    if ((owner->flags >> 3) & 1)
        flags |= 0x400;
    pool = bounds->pool;
    bounds->active_pool = pool;
    func_094EA0(&D_0024A578[pool], &bounds->slot, &low, &high, flags | bounds->extra_flags);
    return 1;
}
