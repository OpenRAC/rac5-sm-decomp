/* RAC5 role
 * Symbol: func_1B67C0
 * Name: UpdateGuardPatrol
 * Kind: descriptive
 * Subsystem: Enemies / Guard
 * Confidence: high
 * Behavior: Per-frame update of a guard that walks along its path. It
 *   changes to action 4 when one of seven registered targets is inside the
 *   guarded area and within 25 units, to action 1 when its timer is over, and
 *   to action 3 when its current path node has kind 1; otherwise it moves one
 *   step, refreshes the pooled bounding box of its record, changes to action 1
 *   when the step did not succeed, and starts animation 11 if it is not
 *   already playing. Returns nothing.
 * Evidence: func_1B5FC0 is called with the current mode and the new action,
 *   func_08B060 tests the area, func_030820 does the step, func_088610 and
 *   func_09BC40 handle the box, and func_0835F8 starts the animation index
 *   compared with func_083710. The meaning of the action numbers beyond these
 *   calls is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1B67C0; one complete USA placement
 */

/* LEVEL_02.REL:0x1B67C0 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Obj Obj;
typedef struct TriggerVolume TriggerVolume;

typedef struct Target {
    char pad_00[0x30];
    Vec4 pos;
    char pad_40[0x24];
    unsigned int flags;
} Target;

typedef struct Slot {
    Target *target;
    char pad_04[0xC];
} Slot;

typedef struct Group {
    char pad_00[0x54];
    Slot *slots;
} Group;

typedef struct Node {
    char pad_00[0x19];
    unsigned char kind;
    char pad_1A[2];
} Node;

typedef struct Path {
    char pad_00[0x58];
    Node *nodes;
} Path;

typedef struct Cfg {
    char pad_00[0x2C];
    TriggerVolume *area;
    char pad_30[0x1C];
    Path *path;
    char pad_50[0x10];
    Group *group;
    char pad_64[4];
    unsigned char node;
} Cfg;

typedef struct Model {
    char pad_00[4];
    char *ents;
    char pad_08[0x37];
    unsigned char kind;
} Model;

typedef struct Ent {
    char pad_00[0xC];
    int w0C;
    int w10;
    int w14;
} Ent;

typedef struct Reg Reg;
struct Reg {
    Reg *next;
    char pad_04[0xB];
    unsigned char pool;
    Obj *owner;
    Reg **prev;
};

typedef struct Pool {
    char pad_00[0x68];
} Pool;

struct Obj {
    char pad_00[0x30];
    Vec4 pos;
    Model *model;
    unsigned char part;
    unsigned char mode;
    char pad_46[0xE];
    Cfg *cfg;
    Reg *rec;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float timer;
};

extern char D_0023D938[];
extern float D_002227C0;
extern Pool D_00246BF8[];

extern int func_08B060(const TriggerVolume *volume, const float *point);
extern void func_1B5FC0(Obj *o, int mode, int action);
extern int func_030820(float amount, Cfg *out, Obj *actor, char *other, unsigned int flags);
extern int func_083710(Obj *o);
extern void func_0835F8(Obj *o, unsigned int index, float blend, int a, int b, float time);
extern int func_088610(Vec4 *lo, Vec4 *hi, Obj *o);
extern void func_09BC40(Pool *pool, Reg *reg, Vec4 *lo, Vec4 *hi, unsigned int flags);

static __inline__ Slot *GetSlot(Group *group, unsigned char index)
{
    Slot *slot = group->slots;

    slot += index;
    return slot;
}

static __inline__ int IsClear(const Target *target, unsigned int mask)
{
    return (target->flags & mask) == 0;
}

static __inline__ long HasTarget(Group *group, unsigned char index)
{
    long ok = 0;
    Target *target;

    if (index != 0xFF) {
        target = GetSlot(group, index)->target;
        if (target != 0)
            ok = IsClear(target, 0x20);
    }
    return ok;
}

static __inline__ void Copy4(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ float DistanceXZ(const Vec4 *a, const Vec4 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ unsigned char IsTargetNear(Obj *o, Cfg *cfg, Group *group)
{
    Vec4 pos;
    unsigned int i;

    for (i = 0; i < 7; i++) {
        if (HasTarget(group, i) & 0xFF) {
            Copy4(&pos, &GetSlot(group, i)->target->pos);
            if (func_08B060(cfg->area, &pos.x) && DistanceXZ(&o->pos, &pos) <= 625.0f)
                return 1;
        }
    }
    return 0;
}

static __inline__ int GetBounds(Reg *reg, Vec4 *lo, Vec4 *hi)
{
    return func_088610(lo, hi, reg->owner);
}

static __inline__ void Unlink(Reg *n)
{
    if (n->prev != 0) {
        *n->prev = n->next;
        if (n->next != 0)
            n->next->prev = n->prev;
        n->prev = 0;
    }
}

static __inline__ void RefreshBounds(Obj *o)
{
    Reg *reg;
    Model *model;
    Ent *ent;
    unsigned int f;
    unsigned int alt;
    unsigned int base;
    unsigned int flags;
    unsigned int idx;
    int big;
    int pool;
    Vec4 *lp;
    float dx;
    float dz;
    Vec4 lo;
    Vec4 hi;

    idx = o->part;
    model = o->model;
    ent = (Ent *)(model->ents + idx * 0x34);
    base = o->flags & 0x1420;
    alt = base | 1;
    f = base | 0x81;
    if (ent->w0C == 0)
        f = alt;
    if (ent->w10 != 0)
        f |= 0x100;
    if (ent->w14 != 0)
        f |= 0x200;
    if (model->kind == 1)
        f |= 0x800;
    reg = o->rec;
    if ((o->flags >> 3) & 1)
        f |= 0x400;
    flags = f | 0x10;
    if (GetBounds(reg, &lo, &hi) != 0) {
        dx = hi.x - lo.x;
        dz = hi.z - lo.z;
        if (dx > 8.0f || dz > 8.0f)
            big = 1;
        else
            big = 0;
        lp = &lo;
        pool = big;
        Unlink(reg);
        reg->pool = big;
        func_09BC40(&D_00246BF8[pool], reg, lp, &hi, flags);
    } else {
        Unlink(reg);
    }
}

static __inline__ Node *GetNode(Path *path, unsigned char index)
{
    Node *node = path->nodes;

    node += index;
    return node;
}

static __inline__ int Walk(Obj *o, Cfg *cfg)
{
    Vec4 pos;

    Copy4(&pos, &o->pos);
    return func_030820(D_002227C0, cfg, o, D_0023D938, 0);
}

void func_1B67C0(Obj *o)
{
    Cfg *cfg = o->cfg;
    int moved;

    if (IsTargetNear(o, cfg, cfg->group)) {
        func_1B5FC0(o, o->mode, 4);
        return;
    }
    if (o->timer <= 0.0f) {
        func_1B5FC0(o, o->mode, 1);
        return;
    }
    if (GetNode(cfg->path, cfg->node)->kind == 1) {
        func_1B5FC0(o, o->mode, 3);
        return;
    }
    moved = Walk(o, cfg);
    RefreshBounds(o);
    if (moved != 1) {
        func_1B5FC0(o, o->mode, 1);
        return;
    }
    if (func_083710(o) != 11)
        func_0835F8(o, 11, 0.15f, 0, 1, 0.0f);
}
