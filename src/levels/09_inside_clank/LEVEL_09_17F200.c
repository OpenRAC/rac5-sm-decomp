/* RAC5 role
 * Symbol: func_17F200
 * Name: Lvl09HeartPiece::activate
 * Kind: recovered
 * Subsystem: Inside Clank / Heart piece
 * Confidence: high
 * Behavior: Activates a piece of the heart. It resolves the stored offset of
 *   its target; without one it only sets the flags 0x430. Otherwise it stores
 *   its start values, registers its event handlers once for its model,
 *   prepares its collision node, builds the search mask from the flags of its
 *   model entry and files the node in the grid for small or for large boxes.
 *   Returns 1 in both cases.
 * Evidence: The class table of the module names this function as the
 *   activate callback of Lvl09HeartPiece. func_18DA50 enters the two handlers
 *   in a table of two models, func_17FBC8 handles the events of the carried
 *   piece, func_07E810 gives the bounds of the object and func_091CC8 files a
 *   node in a grid. D_001F0894 is the base of the stored offsets.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x17F200; one complete USA placement
 */

/* LEVEL_09.REL:0x17F200 */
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
    Rec *recs_04;
    char pad_08[0x37];
    unsigned char sel_3F;
} Cfg;

typedef struct {
    int ref_00;
} Ref;

typedef struct {
    char pad_00[0x40];
    int v_40;
} Slot;

typedef struct Obj Obj;

typedef struct {
    int w_00;
    char pad_04[6];
    unsigned char b_0A;
    unsigned char pad_0B;
    unsigned char pad_0C;
    unsigned char pad_0D;
    unsigned char kind_0E;
    unsigned char far_0F;
    Obj *owner_10;
    int w_14;
} Sub;

typedef struct {
    char pad_00[8];
    float f_08;
    char pad_0C[4];
    float f_10;
    float f_14;
    float f_18;
    char pad_1C[8];
    Sub sub_24;
    char pad_3C[0];
    int w_3C;
} Node;

struct Obj {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[0xF];
    Ref *ref_54;
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
};

typedef struct {
    char pad_00[0x68];
} Entry;

extern int D_001F0894;
extern float D_001F24C4;
extern Entry D_00216E78[];
extern int func_17FBC8(void *object, void *other, int event);
extern void *func_17FE60(void);
extern void func_18DA50(void *a, void *b, void *key, void *d);
extern int func_07E810(Vec4 *a, Vec4 *b, Obj *o);
extern void func_091CC8(Entry *e, Sub *s, Vec4 *a, Vec4 *b, unsigned int fl);

static __inline__ int Resolve(Ref *r)
{
    Slot *slot;

    if (r->ref_00 == 0) {
        return 0;
    }
    slot = (Slot *)(D_001F0894 + r->ref_00);
    if (slot->v_40 == 0) {
        r->ref_00 = 0;
        return 0;
    }
    r->ref_00 = (int)slot;
    return 1;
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

int func_17F200(Obj *o)
{
    Ref *ref;
    Node *n;
    Sub *sub;
    Rec *rec;
    Vec4 p0;
    Vec4 p1;
    unsigned int fl;
    int ok;
    int far;

    ref = o->ref_54;
    n = o->node_58;
    ok = Resolve(ref);
    if (ok == 0) {
        o->flags_64 |= 0x430;
        return 1;
    }
    n->f_08 = D_001F24C4;
    n->f_10 = 0.2f;
    n->f_14 = 0.2f;
    n->f_18 = 1000.0f;
    sub = &n->sub_24;
    func_18DA50(func_17FBC8, func_17FE60, o->cfg_40, 0);
    sub->owner_10 = o;
    sub->kind_0E = 2;
    sub->w_14 = 0;
    n->sub_24.w_00 = 0;
    rec = &o->cfg_40->recs_04[o->idx_44];
    fl = (o->flags_64 & 0x1420) | 1;
    if (rec->a_0C != 0) {
        fl = (o->flags_64 & 0x1420) | 0x81;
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
    if ((o->flags_64 >> 3) & 1) {
        fl |= 0x400;
    }
    if (func_07E810(&p0, &p1, sub->owner_10)) {
        far = isFar(&p0, &p1);
        sub->far_0F = far;
        func_091CC8(&D_00216E78[far], sub, &p0, &p1, fl);
    }
    n->w_3C = 0;
    return 1;
}
