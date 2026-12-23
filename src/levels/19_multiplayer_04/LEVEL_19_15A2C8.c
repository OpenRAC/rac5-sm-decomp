/* RAC5 role
 * Symbol: func_15A2C8
 * Name: UpdateActorByState
 * Kind: inferred
 * Subsystem: Actors / State update
 * Confidence: medium
 * Behavior: Per-frame update of an actor in one of three states. State 1
 *   waits until func_13B410 creates the helper object with callback
 *   func_15A9C8, then enters state 2. State 3 waits for func_06FBB8 and then
 *   starts action 1 or 3 with equal chance, or action 0 when a runtime field
 *   is set. State 4 moves the actor with func_02DAC0 and refreshes its
 *   collision node: the node is unlinked and, when the bounds are valid,
 *   inserted again in the pool chosen by their size. The frame time that it
 *   receives is not read.
 * Evidence: func_15A578 and func_15A980 are called with the actor and a
 *   state or action number as in accepted callers, func_0749E8 fills two
 *   bounds corners and func_086608 inserts the node in the table D_001DE578.
 *   The class of the actor and the meaning of the actions are not known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x15A2C8; one complete USA placement
 */

/* LEVEL_19.REL:0x15A2C8 */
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
    char pad_44[0x9C];
    int wE0;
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
};

typedef struct Slot {
    char pad[0x68];
} Slot;

extern float D_001C3A20;
extern char D_001D6060[];
extern Slot D_001DE578[];

extern int rand(void);
extern void func_15A9C8(Obj *o);
extern int func_13B410(Obj *o, int a, void (*done)(Obj *), Obj *owner);
extern void func_15A578(Obj *o, int state, int flags);
extern int func_06FBB8(Obj *o, int flag);
extern void func_15A980(Obj *o, int action, float time);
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

static inline float RandomUpTo(float max)
{
    return (float)rand() * 4.656613e-10f * max;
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

void func_15A2C8(Obj *o, float dt)
{
    void *p = o->params;
    Runtime *r = o->r;

    switch (o->state) {
    case 1:
        if (func_13B410(o, 0, func_15A9C8, o))
            func_15A578(o, 2, 0);
        break;
    case 3:
        if (func_06FBB8(o, 0)) {
            if (r->wE0 == 0) {
                if (RandomUpTo(100.0f) < 50.0f)
                    func_15A980(o, 1, 0.0f);
                else
                    func_15A980(o, 3, 0.0f);
            } else {
                func_15A980(o, 0, 0.0f);
            }
        }
        break;
    case 4:
        func_02DAC0(D_001C3A20, p, o, D_001D6060, 0);
        RefreshNode(&r->node, o, 0x10);
        break;
    }
}
