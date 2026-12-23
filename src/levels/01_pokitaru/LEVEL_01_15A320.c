/* RAC5 role
 * Symbol: func_15A320
 * Name: AttachToHost
 * Kind: inferred
 * Subsystem: Actors / Host attachment
 * Confidence: medium
 * Behavior: Computes the two world corners of the object's shape from its
 *   owner's position, builds the shape's flag word from the owner's flags and
 *   class data, and adds the box to the grid selected by the shape's next set.
 *   When the settings name a host object, it claims one of the host's slots,
 *   stores the slot index and sets flag 4 of that slot while the state is 1 or
 *   2. State 2 then becomes state 8, and the word at 0x40 of the settings is
 *   cleared. Returns nothing.
 * Evidence: func_095270 is the accepted grid insertion routine that receives
 *   the pool D_0022F6F8, a handle, two corners and flags. func_16CDE8 searches
 *   the host's twelve 28-byte slots and returns the index. The accepted body
 *   at LEVEL_01:0x1597A0 passes this function on as an attachment callback;
 *   the meaning of slot flag 4 and of the states is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x15A320; one complete USA placement
 */

/* LEVEL_01.REL:0x15A320 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    int pad00[3];
    int first;
    int second;
    int third;
    char pad18[0x1C];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
    char pad08[0x37];
    unsigned char mode;
} Class;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[4];
    Class *class_data;
    unsigned char part;
    char pad45[0x1F];
    unsigned int flags;
} Owner;

typedef struct {
    unsigned short handle;
    char pad02;
    unsigned char set;
    Owner *owner;
    Vec3 low;
    Vec3 high;
    unsigned char next_set;
    char pad21;
    unsigned short flags;
} Shape;

typedef struct {
    char pad00[0x18];
    unsigned char flags;
    char pad19[3];
} Slot;

typedef struct {
    char pad00[0x58];
    Slot *slots;
} Host;

typedef struct {
    char pad00[0x20];
    Shape shape;
    char pad44[0x3C];
    unsigned char slot;
} Work;

typedef struct {
    char pad00[0x38];
    Host *host;
    char pad3C[4];
    int target;
} Settings;

typedef struct {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x0E];
    Settings *settings;
    Work *work;
} Actor;

typedef struct {
    char pad00[0x60];
    void *entries;
    void *nodes;
} Pool;

extern Pool D_0022F6F8[];
extern void func_095270(Pool *pool, unsigned short *handle, Vec3 *low, Vec3 *high, unsigned int flags);
extern int func_16CDE8(Host *host, Actor *actor, Settings *settings, float x, float y);

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ unsigned int DrawFlags(Owner *owner)
{
    Part *part = &owner->class_data->parts[owner->part];
    unsigned int base = owner->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

    if (part->first == 0)
        flags = plain;
    if (part->second != 0)
        flags |= 0x100;
    if (part->third != 0)
        flags |= 0x200;
    if (owner->class_data->mode == 1)
        flags |= 0x800;
    if (owner->flags >> 3 & 1)
        flags |= 0x400;
    return flags;
}

static __inline__ void Register(Shape *shape)
{
    Vec3 low;
    Vec3 high;
    Owner *owner = shape->owner;
    unsigned char set;
    unsigned int flags;

    Add(&low, &shape->low, &owner->position);
    Add(&high, &shape->high, &owner->position);
    flags = DrawFlags(owner);
    set = shape->next_set;
    flags |= shape->flags;
    shape->set = set;
    func_095270(&D_0022F6F8[set], &shape->handle, &low, &high, flags);
}

void func_15A320(Actor *actor)
{
    Settings *settings = actor->settings;
    Work *work = actor->work;

    Register(&work->shape);
    if (settings->host != 0) {
        work->slot = func_16CDE8(settings->host, actor, settings, 0.6f, 1.0f);
        if ((unsigned int)(actor->state - 1) < 2) {
            Slot *slot = settings->host->slots;

            slot += work->slot;
            slot->flags |= 4;
        }
    }
    if (actor->state == 2)
        actor->state = 8;
    settings->target = 0;
}
