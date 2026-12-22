/* RAC5 role
 * Symbol: func_16A0E0
 * Name: UpdateActorOnPathNode
 * Kind: descriptive
 * Subsystem: Actors / Path nodes
 * Confidence: medium
 * Behavior: Per-frame update of an actor bound to a path node and a target.
 *   When the target's flag bit 3 is set it switches action through func_1698B8
 *   and releases its slot. When the node's switch no longer agrees with the
 *   actor's flag bit 1 it refreshes the target with func_169F30 and stops.
 *   Otherwise it moves toward the node point unless its slot is marked, and,
 *   while the record is in state 0xC, advances the tick counter and registers
 *   the bounding box of its record again in the small or large pool.
 * Evidence: The node, slot and target fields are the ones used by
 *   func_169F30 and func_16BF78; func_1D9670 copies the node point that goes
 *   to func_033F80 with the object position. func_088610 returns the box and
 *   func_09BC40 adds the record to a pool of D_00246BF8. The names of the
 *   states are unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x16A0E0; one complete USA placement
 */

/* LEVEL_02.REL:0x16A0E0 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Obj Obj;

typedef struct Node {
    char pad_00[4];
    float x;
    float z;
    unsigned char on;
    char pad_0D[3];
} Node;

typedef struct NodeTable {
    char pad_00[0x54];
    Node *nodes;
} NodeTable;

typedef struct Slot {
    char pad_00[0x18];
    unsigned char flags;
    char pad_19[3];
} Slot;

typedef struct SlotTable {
    char pad_00[0x54];
    Slot *slots;
} SlotTable;

typedef struct Target {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[0x28];
    unsigned int flags;
} Target;

typedef struct Cfg {
    char pad_00[0x10];
    SlotTable *slots;
    void *groups;
    NodeTable *nodes;
    Target *target;
    unsigned char mover[0x38];
    unsigned char slot;
    unsigned char flags;
    unsigned char node;
    char pad_5B[2];
    unsigned char ticks;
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

typedef struct Outer {
    char pad_00[4];
    Reg reg;
    char pad_1C[0x20];
    int w3C;
} Outer;

typedef struct Pool {
    char pad_00[0x68];
} Pool;

struct Obj {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[4];
    Model *model;
    unsigned char part;
    unsigned char mode;
    char pad_46[0xE];
    Cfg *cfg;
    Outer *rec;
    char pad_5C[8];
    unsigned int flags;
};

extern char D_00234A40[];
extern char D_00234A80[];
extern Pool D_00246BF8[];

extern void func_01AB40(Vec3 *pos);
extern void func_1698B8(Obj *o, int mode, int action);
extern void func_16BF78(SlotTable *slots, unsigned char index);
extern void func_169F30(Obj *o);
extern void func_1D9670(NodeTable *nodes, unsigned int index, float *out);
extern unsigned char func_033F80(unsigned char *mover, float *goal, Vec3 *pos, int flags);
extern int func_16AEA8(Obj *o);
extern int func_16AF28(Obj *o, char *data);
extern int func_088610(Vec4 *lo, Vec4 *hi, Obj *o);
extern void func_09BC40(Pool *pool, Reg *reg, Vec4 *lo, Vec4 *hi, unsigned int flags);

static __inline__ Node *GetNode(NodeTable *table, unsigned char index)
{
    Node *node = table->nodes;

    node += index;
    return node;
}

static __inline__ Slot *GetSlot(SlotTable *table, unsigned char index)
{
    Slot *slot = table->slots;

    slot += index;
    return slot;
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

static __inline__ int GetBounds(Reg *reg, Vec4 *lo, Vec4 *hi)
{
    return func_088610(lo, hi, reg->owner);
}

void func_16A0E0(Obj *o)
{
    Cfg *cfg;
    Outer *out;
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
    Vec4 goal;
    Vec4 lo;
    Vec4 hi;

    cfg = o->cfg;
    func_01AB40(&cfg->target->pos);
    if (cfg->target->flags & 8) {
        func_1698B8(o, o->mode, 0xB);
        func_16BF78(cfg->slots, cfg->slot);
        return;
    }
    if (cfg->flags & 2) {
        if (GetNode(cfg->nodes, cfg->node)->on) {
            func_169F30(o);
            return;
        }
    } else {
        if (!GetNode(cfg->nodes, cfg->node)->on) {
            func_169F30(o);
            return;
        }
    }
    if ((GetSlot(cfg->slots, cfg->slot)->flags & 1) == 0) {
        func_1D9670(cfg->nodes, cfg->node, &goal.x);
        func_033F80(cfg->mover, &goal.x, &o->pos, 0);
    }
    if (func_16AEA8(o) != 0xC)
        return;
    if ((cfg->flags & 4) == 0) {
        func_16AF28(o, D_00234A40);
        cfg->ticks = 0;
        o->rec->w3C = 0;
    } else {
        func_16AF28(o, D_00234A80);
        if (++cfg->ticks == 0xFF)
            func_1698B8(o, o->mode, 0x17);
    }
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
    out = o->rec;
    reg = &out->reg;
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
