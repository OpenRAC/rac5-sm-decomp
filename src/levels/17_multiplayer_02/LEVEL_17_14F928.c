/* RAC5 role
 * Symbol: func_14F928
 * Name: UpdateHoverMine
 * Kind: descriptive
 * Subsystem: Objects / HoverMine
 * Confidence: high
 * Behavior: Updates a hover mine. In state 1 it picks a target every call
 *   and gives up after 10 seconds: target and mark are cleared and func_1505B8
 *   changes the state. In states 0 and 2 it picks a target every 0.5 or 0.8
 *   seconds. State 3 only runs func_06FF78, which removes the object.
 *   Otherwise the mine moves; if its speed is not 0 or it is in state 1 it
 *   refreshes its query flags, tests for contact, and when nothing was hit
 *   updates its look and registers its bounds. It returns nothing.
 * Evidence: It is the update code of the original class HoverMine, called
 *   from LEVEL_17:0x14F848. func_14FC58 chooses the target, func_150628 moves
 *   the object by the time step, func_1501B0 looks for objects in contact,
 *   func_074FD0 and func_086B98 compute and register the bounds. The work of
 *   func_1503C0 and func_150D08 was not studied in detail.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x14F928; one complete USA placement
 */

/* LEVEL_17.REL:0x14F928 */
typedef struct Obj Obj;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[0xC];
    int w_0C;
    int w_10;
    int w_14;
    char pad_18[0x1C];
} Variant;

typedef struct {
    char pad_00[4];
    Variant *variants_04;
    char pad_08[0x37];
    unsigned char kind_3F;
} ObjClass;

typedef struct Node {
    struct Node *next_00;
    char pad_04[8];
    unsigned short flags_0C;
    char pad_0E;
    unsigned char region_0F;
    Obj *object_10;
    struct Node *back_14;
} Node;

typedef struct {
    Obj *target_00;
    char pad_04[4];
    float speed_08;
    char pad_0C[0x28];
    Node node_34;
    char pad_4C[0x18];
    unsigned char marked_64;
} Mine;

struct Obj {
    char pad_00[0x40];
    ObjClass *class_40;
    unsigned char variant_44;
    unsigned char state_45;
    char pad_46[0x12];
    Mine *mine_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[8];
    float timer_70;
};

typedef struct {
    char pad_00[0x68];
} Region;

extern Region D_001CF6F8[];

extern void func_06FF78(Obj *o, int a);
extern int func_074FD0(Vec4 *lo, Vec4 *hi, Obj *o);
extern void func_086B98(Region *region, Node *node, Vec4 *lo, Vec4 *hi, unsigned int flags);
extern void func_14FC58(Obj *o);
extern int func_1501B0(Obj *o);
extern void func_1503C0(Obj *o);
extern void func_1505B8(Obj *o);
extern void func_150628(Obj *o, float dt);
extern void func_150D08(Obj *o);

static __inline__ unsigned int GetFlags(Obj *o)
{
    ObjClass *c = o->class_40;
    Variant *v = &c->variants_04[o->variant_44];
    unsigned int flags = o->flags_64;
    unsigned int base = flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int bits = base | 0x81;

    if (v->w_0C == 0) {
        bits = plain;
    }
    if (v->w_10 != 0) {
        bits |= 0x100;
    }
    if (v->w_14 != 0) {
        bits |= 0x200;
    }
    if (c->kind_3F == 1) {
        bits |= 0x800;
    }
    if ((flags >> 3) & 1) {
        bits |= 0x400;
    }
    return bits;
}

static __inline__ int IsLarge(float dx, float dz)
{
    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void Unlink(Node *n)
{
    if (n->back_14 != 0) {
        n->back_14->next_00 = n->next_00;
        if (n->next_00 != 0) {
            n->next_00->back_14 = n->back_14;
        }
        n->back_14 = 0;
    }
}

static __inline__ void Attach(Node *node, int index, Vec4 *lo, Vec4 *hi, unsigned int flags)
{
    int region = index;

    Unlink(node);
    node->region_0F = index;
    func_086B98(&D_001CF6F8[region], node, lo, hi, flags);
}

static __inline__ void UpdateBounds(Node *node, unsigned int flags)
{
    Vec4 lo;
    Vec4 hi;

    if (func_074FD0(&lo, &hi, node->object_10)) {
        float dx = hi.x - lo.x;
        float dz = hi.z - lo.z;
        int region = IsLarge(dx, dz);

        Attach(node, region, &lo, &hi, flags);
    } else {
        Unlink(node);
    }
}

static __inline__ int IsMoving(Obj *o)
{
    return o->mine_58->speed_08 != 0.0f;
}

void func_14F928(Obj *o, float dt)
{
    Mine *mine = o->mine_58;
    Node *node;
    unsigned char moving;

    if (o->state_45 == 1) {
        func_14FC58(o);
        if (o->timer_70 > 10.0f) {
            mine->marked_64 = 0;
            mine->target_00 = 0;
            func_1505B8(o);
            return;
        }
    } else if (o->state_45 == 0) {
        if (o->timer_70 > 0.5f) {
            func_14FC58(o);
            o->timer_70 -= 0.5f;
        }
    } else if (o->state_45 == 2) {
        if (o->timer_70 > 0.8f) {
            func_14FC58(o);
            o->timer_70 -= 0.8f;
        }
    } else if (o->state_45 == 3) {
        func_06FF78(o, 1);
        return;
    }
    func_150628(o, dt);
    moving = IsMoving(o);
    if (!moving && o->state_45 != 1) {
        return;
    }
    node = &mine->node_34;
    node->flags_0C = GetFlags(o) | 0x1008;
    if (func_1501B0(o)) {
        return;
    }
    func_1503C0(o);
    func_150D08(o);
    UpdateBounds(node, GetFlags(o) | 0x1010);
}
