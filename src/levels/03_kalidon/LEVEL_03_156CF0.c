/* RAC5 role
 * Symbol: func_156CF0
 * Name: RefreshCollisionProxy
 * Kind: inferred
 * Subsystem: Actors / Collision list
 * Confidence: medium
 * Behavior: Builds a flag word from the object's own flags, the record of
 *   its current model, the configuration byte at 0x3F and the byte at 0x04 of
 *   its auxiliary block. When func_081B70 yields two bounding points for the
 *   node's owner, unlinks the node and hands it to func_0951A0 with one of two
 *   table entries, chosen by whether the box is larger than 8 units in x or z;
 *   otherwise it only unlinks the node.
 * Evidence: func_081B70 fills two points that are compared per axis, the
 *   previous and next links at 0x14 and 0x00 are removed, and func_0951A0
 *   receives an entry of D_0024A578 with the node, both points and the flag
 *   word. The meaning of the individual flag bits is still unknown.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x156CF0; one complete USA placement
 */

/* LEVEL_03.REL:0x156CF0 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[0xC];
    int a_0C;
    int b_10;
    int c_14;
    char pad_18[0x1C];
} Rec;

typedef struct {
    char pad_00[4];
    unsigned char b_04;
} Aux;

typedef struct {
    char pad_00[4];
    Rec *recs_04;
    char pad_08[0x37];
    unsigned char sel_3F;
} Cfg;

typedef struct Node {
    struct Node *next_00;
    char pad_04[0xB];
    unsigned char far_0F;
    void *owner_10;
    struct Node *prev_14;
    char pad_18[0xAB];
    unsigned char live_C3;
} Node;

typedef struct {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[0xF];
    Aux *aux_54;
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
} Obj;

typedef struct {
    char pad_00[0x68];
} Entry;

extern Entry D_0024A578[];
extern int func_081B70(void *a, void *b, void *c);
extern void func_0951A0(Entry *e, Node *n, Vec4 *a, Vec4 *b, unsigned int fl);

static __inline__ void unlinkNode(Node *n)
{
    if (n->prev_14 != 0) {
        n->prev_14->next_00 = n->next_00;
        if (n->next_00 != 0) {
            n->next_00->prev_14 = n->prev_14;
        }
        n->prev_14 = 0;
    }
}

static __inline__ void spawn(Node *n, Vec4 *a, Vec4 *b, unsigned int fl, int idx)
{
    unlinkNode(n);
    n->far_0F = idx;
    func_0951A0(&D_0024A578[idx], n, a, b, fl);
}

static __inline__ int isFar(Vec4 *a, Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ unsigned int buildFlags(Obj *o)
{
    Rec *rec;
    unsigned int base;
    unsigned int alt;
    unsigned int fl;
    int bit;

    rec = &o->cfg_40->recs_04[o->idx_44];
    base = o->flags_64 & 0x1420;
    alt = base | 1;
    fl = base | 0x81;
    if (rec->a_0C == 0) {
        fl = alt;
    }
    if (rec->b_10 != 0) {
        fl |= 0x100;
    }
    if (rec->c_14 != 0) {
        fl |= 0x200;
    }
    if (o->cfg_40->sel_3F == 1) {
        fl |= 0x800;
    }
    bit = (o->flags_64 >> 3) & 1;
    if (bit != 0) {
        fl |= 0x400;
    }
    return fl;
}

void func_156CF0(Obj *o)
{
    Node *n;
    Vec4 p0;
    Vec4 p1;
    unsigned int fl;
    unsigned int base;

    n = o->node_58;
    base = buildFlags(o);
    fl = base | (o->aux_54->b_04 == 0 ? 0x2010 : 0x2000);
    if (func_081B70(&p0, &p1, n->owner_10)) {
        spawn(n, &p0, &p1, fl, isFar(&p0, &p1));
    } else {
        unlinkNode(n);
    }
}
