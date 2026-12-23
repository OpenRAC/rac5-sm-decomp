/* RAC5 role
 * Symbol: func_15A030
 * Name: UpdateCow
 * Kind: inferred
 * Subsystem: Multiplayer / Cows
 * Confidence: medium
 * Behavior: Per-frame step of the cow object. In state 3 it counts its wait
 *   down, in state 4 it moves with func_02DAC0 and goes to state 3 when the
 *   move or the time ends, then refreshes its grid node. The other paths end
 *   in func_15A2C8.
 * Evidence: func_15A578 changes the state. After the wait the code looks for
 *   a free entry in D_002E57A8, but the number of entries is 0 in this build,
 *   so the search never takes one. That the object is a cow rests on its
 *   address, which lies between the callbacks of the class MP04Cow and the
 *   next class.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x15A030; one complete USA placement
 */

/* LEVEL_19.REL:0x15A030 */
#define SLOT_COUNT 0

typedef struct Obj Obj;

typedef struct Ent {
    char pad_00[0xC];
    int solid;
    int mask1;
    int mask2;
    char pad_18[0x1C];
} Ent;

typedef struct Type {
    char pad_00[4];
    Ent *ents;
    char pad_08[0x37];
    unsigned char mode;
} Type;

typedef struct Node {
    struct Node *next;
    char pad_04[0xB];
    unsigned char pool;
    Obj *owner;
    struct Node *prev;
} Node;

typedef struct Runtime {
    char pad_00[0x2C];
    Node node;
    char pad_44[0xA4];
    int slot;
} Runtime;

struct Obj {
    char pad_00[0x40];
    Type *type;
    unsigned char idx;
    unsigned char state;
    char pad_46[0xE];
    void *params;
    Runtime *r;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float timer;
};

typedef struct Slot {
    char pad[0x68];
} Slot;

extern const float D_001C3A20;
extern char D_001D6060[];
extern Slot D_001DE578[];
extern Obj *D_002E57A8[];

extern void func_15A578(Obj *o, int state, int flags);
extern void func_15A2C8(Obj *o, float dt);
extern int func_02DAC0(float amount, void *params, Obj *o, void *table, unsigned int flags);
extern int func_0749E8(float *lo, float *hi, Obj *o);
extern void func_086608(Slot *slot, Node *node, float *lo, float *hi, unsigned int flags);

static inline unsigned int NodeFlags(Obj *o)
{
    Ent *e = &o->type->ents[o->idx];
    unsigned int flags;

    flags = (o->flags & 0x1420) | 1 | (e->solid ? 0x80 : 0);
    if (e->mask1 != 0)
        flags |= 0x100;
    if (e->mask2 != 0)
        flags |= 0x200;
    if (o->type->mode == 1)
        flags |= 0x800;
    if ((o->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static inline void Unlink(Node *n)
{
    if (n->prev != 0) {
        n->prev->next = n->next;
        if (n->next != 0)
            n->next->prev = n->prev;
        n->prev = 0;
    }
}

static inline int IsLarge(float *lo, float *hi)
{
    float dx = hi[0] - lo[0];
    float dz = hi[2] - lo[2];

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static inline void Relink(Node *n, float *lo, float *hi, int pool, unsigned int flags)
{
    Unlink(n);
    n->pool = pool;
    func_086608(&D_001DE578[pool], n, lo, hi, flags);
}

static inline void RefreshNode(Node *n, Obj *o, unsigned int extra)
{
    float lo[4];
    float hi[4];
    unsigned int flags;

    flags = NodeFlags(o) | extra;
    if (func_0749E8(lo, hi, n->owner)) {
        Relink(n, lo, hi, IsLarge(lo, hi), flags);
    } else {
        Unlink(n);
    }
}

void func_15A030(Obj *o, float dt)
{
    void *p = o->params;
    Runtime *r = o->r;
    int i;

    switch (o->state) {
    case 3:
        o->timer -= dt;
        if (o->timer <= 0.0f) {
            for (i = 0; i < SLOT_COUNT; i++) {
                if (D_002E57A8[i] == 0) {
                    D_002E57A8[i] = o;
                    r->slot = i;
                    func_15A578(o, 4, 0);
                    break;
                }
            }
        }
        break;
    case 4:
        o->timer -= dt;
        if (!func_02DAC0(D_001C3A20, p, o, D_001D6060, 0))
            func_15A578(o, 3, 0);
        else if (o->timer <= 0.0f)
            func_15A578(o, 3, 0);
        RefreshNode(&r->node, o, 0x10);
        return;
    }
    func_15A2C8(o, dt);
}
