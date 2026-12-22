/* RAC5 role
 * Symbol: func_154F40
 * Name: JumpPadActivate
 * Kind: descriptive
 * Subsystem: Moby / Jump pad
 * Confidence: medium
 * Behavior: Runs once when a jump pad becomes active. It clears three words
 *   of the pad data, sets the enabled byte when func_111BB8 reports a nonzero
 *   value, and returns -1 when the option test func_111840 rejects the pad. It
 *   then multiplies the two strengths of the pad by 1/30. A disabled pad gets
 *   the hidden flag 0x20; an enabled pad has its bounds registered in the
 *   small or large collision pool, with flags taken from its model record.
 *   Returns 1.
 * Evidence: The method table of the class JumpPad has this body in its
 *   activate slot. func_073F50 computes the two corners of the bounds, the
 *   pool in D_001DE778 is the second one when a side is larger than 8, and
 *   func_0857A0 receives the handle and the flags. What func_111BB8 and the
 *   three option bytes stand for is unknown.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x154F40; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x154F40 */
typedef struct {
    char pad_00[0x0C];
    int w0C;
    int w10;
    int w14;
    char pad_18[0x34 - 0x18];
} Rec;

typedef struct {
    char pad_00[0x68];
} Rec68;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[4];
    Rec *recs;
    char pad_08[0x37];
    unsigned char b3F;
} Table;

typedef struct {
    float f0;
    float f4;
    unsigned char b8;
    unsigned char b9;
    unsigned char bA;
} Owner;

typedef struct Obj Obj;

typedef struct {
    unsigned short id;
    unsigned char b2;
    unsigned char kind;
    Obj *obj;
    int w8;
    int wC;
    int w10;
} Pool;

struct Obj {
    char pad_00[0x40];
    Table *table;
    unsigned char idx;
    unsigned char b45;
    char pad_46[0x54 - 0x46];
    Owner *owner;
    Pool *pool;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[0x77 - 0x68];
    unsigned char b77;
};

extern Rec68 D_001DE778[];

extern int func_111BB8(void);
extern int func_111840(int a, int b, int c);
extern int func_073F50(Vec4 *a, Vec4 *b, Obj *o);
extern void func_0857A0(Rec68 *r, Pool *p, Vec4 *a, Vec4 *b, unsigned int flags);

static __inline__ int Bounds(Obj *o, Vec4 *a, Vec4 *b)
{
    return func_073F50(a, b, o);
}

int func_154F40(Obj *o)
{
    Pool *pl = o->pool;
    Owner *ow = o->owner;
    Vec4 a;
    Vec4 b;
    Rec *rec;
    unsigned int keep;
    unsigned int bits;
    int big;
    float dx;
    float dz;

    pl->w8 = 0;
    pl->wC = 0;
    pl->w10 = 0;
    if (func_111BB8() != 0)
        o->b45 = 1;
    if (func_111840(ow->b8, ow->b9, ow->bA) != 0)
        return -1;
    ow->f0 = ow->f0 * 0.03333333507180214f;
    ow->f4 = ow->f4 * 0.03333333507180214f;
    if (o->b45 == 0) {
        o->flags |= 0x20;
    } else {
        pl->b2 = 2;
        pl->id = 0xFFFF;
        pl->obj = o;
        keep = o->flags & 0x1420;
        rec = o->table->recs + o->idx;
        bits = keep | 1;
        if (rec->w0C != 0)
            bits = keep | 0x81;
        if (rec->w10 != 0)
            bits |= 0x100;
        if (rec->w14 != 0)
            bits |= 0x200;
        if (o->table->b3F == 1)
            bits |= 0x800;
        if ((o->flags >> 3) & 1)
            bits |= 0x400;
        if (Bounds(o, &a, &b) != 0) {
            dx = b.x - a.x;
            dz = b.z - a.z;
            if (8.0f < dx || 8.0f < dz)
                big = 1;
            else
                big = 0;
            pl->kind = big;
            func_0857A0(&D_001DE778[big], pl, &a, &b, bits);
        }
    }
    o->b77 = 0x40;
    return 1;
}
