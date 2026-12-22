/* RAC5 role
 * Symbol: func_16D938
 * Name: RefreshBoundsRegistration
 * Kind: descriptive
 * Subsystem: Collision / Object pools
 * Confidence: medium
 * Behavior: Registers the bounds of a linked owner again. It builds a flag
 *   word from the object flags and the current model record, asks for the
 *   bounds of the owner, releases the old pool entry and registers the new
 *   bounds in pool 1 when they are wider than 8 units in x or z, otherwise in
 *   pool 0. When no bounds are available the old entry is only released.
 * Evidence: func_081B70 fills two corner vectors and returns zero when it
 *   fails. func_095488 removes an entry by index and func_094EA0 receives the
 *   pool, the state record, both corners and the flags. The meaning of the
 *   flag bits is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x16D938, LEVEL_03.REL + 0x16E760; 3
 *   complete USA placements share this behavior
 */

/* LEVEL_03.REL:0x16D938 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0xC];
    int record_0C;
    int record_10;
    int record_14;
    char pad_18[0x1C];
} Rec;

typedef struct {
    char pad_00[4];
    Rec *records;
    char pad_08[0x37];
    unsigned char mode_3F;
} Cfg;

typedef struct Actor Actor;

typedef struct {
    unsigned short id;
    char pad2;
    unsigned char pool_index;
    Actor *owner;
} State;

struct Actor {
    char pad_00[0x40];
    Cfg *model;
    unsigned char model_index;
    char pad_45[0x13];
    State *proxy;
    char pad_5C[8];
    unsigned int flags;
};

typedef struct {
    char pad_00[0x68];
} Entry;

extern Entry D_0024A578[];
extern int func_081B70(void *low, void *high, void *object);
extern void func_095488(Entry *pool, unsigned int index);
extern void func_094EA0(Entry *pool, State *state, Vec3 *low, Vec3 *high, unsigned int flags);

static __inline__ int SelectPool(Vec3 *a, Vec3 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void Release(Entry *pool, unsigned short *id)
{
    if (*id != 0xFFFF) {
        func_095488(pool, *id);
        *id = 0xFFFF;
    }
}

void func_16D938(Actor *o)
{
    State *n;
    Rec *rec;
    Vec3 p0;
    Vec3 p1;
    unsigned int fl;
    unsigned int fl2;
    unsigned int base;
    unsigned int alt;

    rec = &o->model->records[o->model_index];
    n = o->proxy;
    base = o->flags & 0x1420;
    alt = base | 1;
    fl = base | 0x81;
    if (rec->record_0C == 0) {
        fl = alt;
    }
    if (rec->record_10 != 0) {
        fl |= 0x100;
    }
    if (rec->record_14 != 0) {
        fl |= 0x200;
    }
    if (o->model->mode_3F == 1) {
        fl |= 0x800;
    }
    if ((o->flags >> 3) & 1) {
        fl |= 0x400;
    }
    fl2 = fl | 0x1010;
    if (func_081B70(&p0, &p1, n->owner) != 0) {
        int far = SelectPool(&p0, &p1);

        Release(&D_0024A578[n->pool_index], &n->id);
        n->pool_index = far;
        func_094EA0(&D_0024A578[far], n, &p0, &p1, fl2);
    } else {
        Release(&D_0024A578[n->pool_index], &n->id);
    }
}
