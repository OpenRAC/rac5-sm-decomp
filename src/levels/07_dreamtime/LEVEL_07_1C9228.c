/* RAC5 role
 * Symbol: func_1C9228
 * Name: LockOntoTarget
 * Kind: descriptive
 * Subsystem: Object behavior / Targeting
 * Confidence: medium
 * Behavior: Accepts a new target that is not already locked and lies inside
 *   the configured volume. Releases the previous target, stores the new one,
 *   takes its position with an optional lead against its motion and runs the
 *   matching aim helper before changing state.
 * Evidence: Bit 1 of the target's byte at +0x46 is the lock and is cleared
 *   on the old target; the new one is not marked here. func_086800 is a
 *   point-in-volume test. The model key 0x9B63BF4D uses a factor of -1.25.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1C9228; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1C9228 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[0x20];
    unsigned int id_20;
    char pad_24[0x10];
} Rec;

typedef struct {
    char pad_00[4];
    Rec *recs_04;
} Tbl;

typedef struct Tgt {
    char pad_00[0x20];
    Vec3 vel_20;
    char pad_2C[4];
    Vec4 pos_30;
    char pad_40[6];
    unsigned char flags_46;
} Tgt;

typedef struct {
    char pad_00[0x164];
    Tgt *tgt_164;
} Sub;

typedef struct {
    char pad_00[0x2F];
    unsigned char b_2F;
    char pad_30[4];
    int w_34;
} Par;

typedef struct {
    char pad_00[0x30];
    Vec3 pos_30;
    char pad_3C[4];
    Tbl *tbl_40;
    unsigned char b_44;
    unsigned char b_45;
    char pad_46[0xE];
    Par *par_54;
    Sub *sub_58;
} Obj;

extern int func_086800(int a, Vec4 *p);
extern unsigned char func_032748(Par *p, Vec4 *loc, Vec3 *pos, int a);
extern int func_0312D8(Par *p, Vec4 *loc, Vec3 *pos);
extern void func_1C9998(Obj *o, int a, int b);

static __inline__ void VecMadd(Vec4 *d, Vec4 *a, Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

void func_1C9228(Obj *o, Tgt *t)
{
    Sub *sub;
    Par *par;
    Tgt *old;
    Vec4 *p;
    Vec4 loc;
    unsigned long fl;

    sub = o->sub_58;
    par = o->par_54;
    if (sub->tgt_164 == t) {
        return;
    }
    fl = t->flags_46;
    fl = (fl >> 1) & 1;
    if (fl != 0) {
        return;
    }
    p = &t->pos_30;
    if (func_086800(par->w_34, p) == 0) {
        return;
    }
    old = sub->tgt_164;
    if (old != 0) {
        old->flags_46 &= 0xFD;
    }
    sub->tgt_164 = t;
    loc.x = p->x;
    loc.y = p->y;
    loc.z = p->z;
    loc.w = p->w;
    if (o->tbl_40->recs_04[o->b_44].id_20 == 0x9B63BF4D) {
        VecMadd(&loc, p, &t->vel_20, -1.25f);
    }
    if (par->b_2F != 0) {
        func_032748(par, &loc, &o->pos_30, 0);
    } else {
        func_0312D8(par, &loc, &o->pos_30);
    }
    func_1C9998(o, o->b_45, 7);
}
