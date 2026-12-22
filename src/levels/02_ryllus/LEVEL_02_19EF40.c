/* RAC5 role
 * Symbol: func_19EF40
 * Name: ActivateLevel02Button
 * Kind: descriptive
 * Subsystem: Objects / Level02Button
 * Confidence: high
 * Behavior: Activates a button. It turns the two stored references into
 *   object pointers, clearing one whose target is empty, and returns 0 when
 *   the first does not resolve. It records whether the button faces up. A
 *   floor button gets scale 1 and a red tint and is registered with its bounds
 *   in the near or far collision pool; any other button is enlarged by 1.75
 *   and gets a lighter red tint. It returns 1.
 * Evidence: Slot activate of the original class Level02Button. func_12BD50
 *   is VEC_MultiplyMatrix4By3, func_088610 gives the bounds and func_09BC40
 *   adds the entry to D_00246BF8; D_0022CE08 holds the up vector (0, 1, 0).
 *   What the two references point at is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x19EF40; one complete USA placement
 */

/* LEVEL_02.REL:0x19EF40 */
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
    char pad_04[8];
    float f_0C;
    int ref_10;
    float f_14;
    unsigned int color_18;
    char pad_1C;
    unsigned char b_1D;
} Ref;

typedef struct {
    char pad_00[0x40];
    int v_40;
} Slot;

typedef struct Obj Obj;

typedef struct {
    int w_00;
    char pad_04[0xA];
    unsigned char kind_0E;
    unsigned char far_0F;
    Obj *owner_10;
    int w_14;
} Node;

struct Obj {
    float f_00[8];
    float dir[3];
    char pad_2C[8];
    float f_34;
    char pad_38[8];
    Cfg *cfg_40;
    unsigned char idx_44;
    unsigned char b_45;
    char pad_46[0xE];
    Ref *ref_54;
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
    unsigned int color_68;
    char pad_6C[0xA];
    unsigned char b_76;
    unsigned char b_77;
};

typedef struct {
    char pad_00[0x68];
} Entry;

extern int D_0021BD54;
extern float D_0022CE08[3];
extern Entry D_00246BF8[];
extern void func_12BD50(Obj *a, Obj *b, float *tmp);
extern int func_088610(Vec4 *a, Vec4 *b, Obj *o);
extern void func_09BC40(Entry *e, Node *n, Vec4 *a, Vec4 *b, unsigned int fl);

static __inline__ int Resolve0(Ref *r)
{
    Slot *slot;

    if (r->ref_00 == 0) {
        return 0;
    }
    slot = (Slot *)(D_0021BD54 + r->ref_00);
    if (slot->v_40 == 0) {
        r->ref_00 = 0;
        return 0;
    }
    r->ref_00 = (int)slot;
    return 1;
}

static __inline__ void Resolve1(Ref *r)
{
    Slot *slot;

    if (r->ref_10 != 0) {
        slot = (Slot *)(D_0021BD54 + r->ref_10);
        if (slot->v_40 == 0) {
            r->ref_10 = 0;
        } else {
            r->ref_10 = (int)slot;
        }
    }
}

static __inline__ float Dot(float *a, float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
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

static __inline__ void Register(Obj *o, Node *n)
{
    Vec4 p0;
    Vec4 p1;
    Rec *rec;
    unsigned int fl;

    n->owner_10 = o;
    n->kind_0E = 2;
    n->w_14 = 0;
    n->w_00 = 0;
    rec = &o->cfg_40->recs_04[o->idx_44];
    fl = (o->flags_64 & 0x1420) | 1;
    if (rec->a_0C != 0) {
        fl |= 0x80;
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
    if (func_088610(&p0, &p1, o)) {
        int far = isFar(&p0, &p1);

        n->far_0F = far;
        func_09BC40(&D_00246BF8[far], n, &p0, &p1, fl);
    }
}

static __inline__ void ScaleBy(Obj *o, float diagonal, float rest)
{
    float m[9];

    m[0] = m[4] = m[8] = diagonal;
    m[1] = m[2] = m[3] = m[5] = m[6] = m[7] = rest;
    func_12BD50(o, o, m);
}

int func_19EF40(Obj *o)
{
    Ref *ref = o->ref_54;
    Node *n = o->node_58;

    o->b_45 = 0;
    if (Resolve0(ref) == 0) {
        return 0;
    }
    Resolve1(ref);
    o->b_76 = 0x20;
    o->b_77 = 0x20;
    ref->b_1D = Dot(o->dir, D_0022CE08) > 0.9f;
    ref->f_0C = o->f_34;
    o->flags_64 |= 0x40;
    if (ref->b_1D == 0) {
        float scale = 1.75f;
        float zero = 0.0f;

        ScaleBy(o, scale, zero);
        ref->color_18 = 0xFF3535FF;
        o->color_68 = 0xFF3535FF;
        ref->f_14 = 1.75f;
    } else {
        ref->color_18 = 0xFF0000FF;
        o->color_68 = 0xFF0000FF;
        ref->f_14 = 1.0f;
        Register(o, n);
    }
    return 1;
}
