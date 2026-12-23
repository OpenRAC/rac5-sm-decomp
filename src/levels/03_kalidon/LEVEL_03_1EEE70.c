/* RAC5 role
 * Symbol: func_1EEE70
 * Name: StartReleasedRobotTorso
 * Kind: descriptive
 * Subsystem: Moby classes / TMRobotTorsoA
 * Confidence: high
 * Behavior: Starts a robot torso that its carrier lets go. Only in state 8
 *   it enters the collision box into the grid, sets a walk target two units in
 *   front of the robot, enlarges the radius of the walk record by half, enters
 *   state 9 and clears two flags of the object.
 * Evidence: No direct call exists; the accepted update LEVEL_03:0x1EC568
 *   passes this address with the object to the carrier in state 5 and then
 *   waits in state 8. func_094EA0 is the accepted grid insert, and the way the
 *   box and the flag word are built is the same as in that update. The meaning
 *   of the flags 0x400 and 0x800 is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1EEE70; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1EEE70 */
typedef struct {
    float x, z;
} Vec2;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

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

typedef struct Object Object;

typedef struct {
    unsigned short slot;
    char pad_02;
    unsigned char active_pool;
    Object *owner;
    Vec3 low;
    Vec3 high;
    unsigned char pool;
    char pad_21;
    unsigned short extra_flags;
} Bounds;

typedef struct {
    Vec2 target;
    char pad_08[0x44];
    float radius;
} Walker;

typedef struct {
    Bounds bounds;
} Robot;

struct Object {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Class *class_data;
    unsigned char model;
    unsigned char state;
    char pad_46[0xE];
    Walker *walker;
    Robot *robot;
    char pad_5C[8];
    int flags;
};

typedef struct {
    char pad_00[0x68];
} Pool;

extern Pool D_0024A578[];

extern void func_094EA0(Pool *pool, unsigned short *slot, Vec3 *low, Vec3 *high, unsigned int flags);

static inline void Add(Vec3 *out, const Vec3 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline unsigned int GetGridFlags(const Object *o)
{
    const Model *model = &o->class_data->models[o->model];
    unsigned int flags = (o->flags & 0x1420) | 1 | (model->option_0C ? 0x80 : 0);

    if (model->option_10)
        flags |= 0x100;
    if (model->option_14)
        flags |= 0x200;
    if (o->class_data->kind == 1)
        flags |= 0x800;
    if (((unsigned int)o->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static inline void Register(Bounds *bounds)
{
    const Object *owner = bounds->owner;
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

void func_1EEE70(Object *o)
{
    Robot *robot = o->robot;
    Walker *walker;

    if (o->state == 8) {
        Register(&robot->bounds);
        walker = o->walker;
        walker->target.x = o->position.x + o->forward.x * 2.0f;
        walker->target.z = o->position.z + o->forward.z * 2.0f;
        walker->radius *= 1.5f;
        o->state = 9;
        o->flags &= ~0x400;
        o->flags &= ~0x800;
    }
}
