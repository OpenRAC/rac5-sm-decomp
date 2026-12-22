/* RAC5 role
 * Symbol: func_15D888
 * Name: UpdateCollisionSlot
 * Kind: descriptive
 * Subsystem: Multiplayer / Collision pools
 * Confidence: high
 * Behavior: Refreshes the object transform with func_159C68 and func_15DB58
 *   and builds the collision flags from the object flags, three fields of its
 *   current part and the kind of its definition. When func_073F50 delivers a
 *   box, the slot is removed from its current pool and registered again in
 *   pool 1 if the box is wider or deeper than 8 units, or in pool 0 otherwise.
 *   Without a box the slot is only removed.
 * Evidence: func_085D88 receives the pool and the stored id, after which the
 *   id is set to 0xFFFF, and func_0857A0 receives the pool, the slot, both box
 *   corners and the flags. The meaning of the individual flag bits is unknown.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x15D888; one complete USA placement
 */

/* LEVEL_18.REL:0x15D888 */
typedef struct Slot {
    unsigned short id;
    unsigned char pad2;
    unsigned char pool;
    void *shape;
} Slot;

typedef struct Part {
    char pad00[0xC];
    int f0C;
    int f10;
    int f14;
    char pad18[0x1C];
} Part;

typedef struct Def {
    char pad00[4];
    Part *parts;
    char pad08[0x37];
    unsigned char kind;
} Def;

typedef struct Body {
    char pad00[0x20];
    Slot slot;
} Body;

typedef struct Obj {
    char pad00[0x20];
    float forward[4];
    float pos[4];
    Def *def;
    unsigned char part;
    char pad45[0xF];
    unsigned char **owner;
    Body *body;
    char pad5C[8];
    unsigned int flags;
} Obj;

typedef struct Pool {
    char data[0x68];
} Pool;

extern Pool D_001DE778[];

extern void func_159C68(unsigned char *a0, void *a1, float *a2);
extern void func_15DB58(Obj *o);
extern int func_073F50(void *a, void *b, void *c);
extern void func_085D88(Pool *pool, unsigned int index);
extern void func_0857A0(Pool *pool, Slot *slot, float *lo, float *hi, unsigned int flags);

static __inline__ void Remove(Pool *pool, Slot *slot)
{
    if (slot->id != 0xFFFF) {
        func_085D88(pool, slot->id);
        slot->id = 0xFFFF;
    }
}

static __inline__ void Insert(Slot *slot, int index, float *lo, float *hi, unsigned int flags)
{
    slot->pool = index;
    func_0857A0(&D_001DE778[index], slot, lo, hi, flags);
}

static __inline__ unsigned int CollisionFlags(const Obj *o)
{
    const Part *part = &o->def->parts[o->part];
    unsigned int base = o->flags & 0x1420;
    unsigned int flags = base | 0x81;

    base |= 1;
    if (part->f0C == 0)
        flags = base;

    if (part->f10)
        flags |= 0x100;
    if (part->f14)
        flags |= 0x200;
    if (o->def->kind == 1)
        flags |= 0x800;
    if ((o->flags >> 3) & 1)
        flags |= 0x400;
    return flags | 0x1010;
}

void func_15D888(Obj *o)
{
    float lo[4];
    float hi[4];
    Body *body = o->body;
    Slot *slot = &body->slot;
    unsigned int flags;

    func_159C68(*o->owner, o->pos, o->forward);
    func_15DB58(o);
    flags = CollisionFlags(o);
    if (func_073F50(lo, hi, slot->shape)) {
        float width = hi[0] - lo[0];
        float depth = hi[2] - lo[2];
        int index;

        if (width > 8.0f || depth > 8.0f)
            index = 1;
        else
            index = 0;
        Remove(&D_001DE778[slot->pool], slot);
        Insert(slot, index, lo, hi, flags);
    } else {
        Remove(&D_001DE778[slot->pool], &body->slot);
    }
}
