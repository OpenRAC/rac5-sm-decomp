/* RAC5 role
 * Symbol: func_1557C0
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
 * Evidence: It is the activate callback of class BoltCrankBolt; func_0286F0
 *   tests a key saved earlier, func_12A068 finds a sound by signature and
 *   func_095270 registers two points in a pool of D_0022F6F8. The unit of the
 *   timer is unknown.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1557C0; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1557C0 */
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

extern Pool D_0022F6F8[];
extern int D_0020740C[1];
extern int func_12A068(unsigned int signature);
extern int func_0286F0(int key);
extern void func_0133E8(Bounds *bounds, Bolt *bolt, int mode, int value);
extern void func_095270(Pool *pool, unsigned short *slot, Vec3 *low, Vec3 *high, unsigned int flags);

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

int func_1557C0(Bolt *bolt)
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
    if (D_0020740C[0] == 0)
        D_0020740C[0] = func_12A068(0x49209707);
    if (func_0286F0(bolt->key)) {
        bolt->state = 2;
        bolt->height += -0.25f;
    } else {
        bolt->timer = 10.0001993f;
        bolt->height += 0.25f;
    }

    bounds = bolt->bounds;
    func_0133E8(bounds, bolt, 1, 0);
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
    func_095270(&D_0022F6F8[pool], &bounds->slot, &low, &high, flags | bounds->extra_flags);
    return 1;
}
