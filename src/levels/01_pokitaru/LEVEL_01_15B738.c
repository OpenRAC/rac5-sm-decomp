/* RAC5 role
 * Symbol: func_15B738
 * Name: UpdateTimedBeam
 * Kind: descriptive
 * Subsystem: Effects / Beam
 * Confidence: medium
 * Behavior: Counts the lifetime of a beam object down once per call. When
 *   the hero position is inside the object's first trigger volume, outside the
 *   second one and within 25 units, it changes to state 5. Otherwise, while
 *   time remains, it tests the beam with func_0300D8 and moves its bounding
 *   box to the box between the two end points. It changes to state 4 when the
 *   time is over or the test does not return 1.
 * Evidence: func_01A2A0 copies the shared position vector, taken here to be
 *   the hero position, func_084708 is a point in volume test, and func_095858
 *   and func_095270 remove and add a node of the D_0022F6F8 tables. That the
 *   object is a beam is inferred from the two offset end points.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x15B738; one complete USA placement
 */

/* LEVEL_01.REL:0x15B738 */
typedef struct Slot {
    char pad0[0x68];
} Slot;

typedef struct Rec {
    char pad0[0xC];
    int fC;
    int f10;
    int f14;
    char pad18[0x1C];
} Rec;

typedef struct Info {
    char pad0[4];
    Rec *recs;
    char pad8[0x37];
    unsigned char f3F;
} Info;

typedef struct Owner {
    char pad0[0x30];
    float pos[3];
    char pad3C[4];
    Info *info;
    unsigned char f44;
    char pad45[0x1F];
    unsigned int flags;
} Owner;

typedef struct State {
    unsigned short id;
    char pad2;
    unsigned char f3;
    Owner *owner;
    float a[3];
    float b[3];
    unsigned char f20;
    char pad21;
    unsigned short f22;
} State;

typedef struct Inner {
    char pad0[0x20];
    State st;
    char pad44[0x1C];
    int f60;
    char pad64[0x1A];
    unsigned char f7E;
} Inner;

typedef struct Vec4 {
    float v[4];
} Vec4;

typedef struct Cfg {
    char pad0[0x2C];
    int f2C;
    char pad30[0x18];
    int f48;
} Cfg;

struct Obj {
    char pad0[0x30];
    float pos[4];
    char pad40[5];
    unsigned char f45;
    char pad46[0xE];
    Cfg *cfg;
    Inner *inner;
};

extern float D_0020D840;
extern char D_0021E9C8[];
extern Slot D_0022F6F8[];

extern void func_15D3D0(Vec4 *a0);
extern int func_084708(int a, float *b);
extern void func_01A2A0(Vec4 *a0);
extern void func_0300D8(float, char *out, char *actor, float *other, unsigned long flags);
extern void func_095858(Slot *o, unsigned int index);
extern void func_095270(Slot *o, unsigned short *handle, float *a, float *b, unsigned int flags);
extern void func_15C260(struct Obj *o, int a, int b);
extern void func_07CD28(struct Obj *o, unsigned int index, float blend, int first, int second, float rate);

static __inline__ void Vec3_Add(float *r, float *a, float *b)
{
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
    r[2] = a[2] + b[2];
}

static __inline__ void Vec3_Sub(float *r, float *a, float *b)
{
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
    r[2] = a[2] - b[2];
}

static __inline__ void Vec4_Copy(float *dst, float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

static __inline__ unsigned char Visible(Cfg *cfg, struct Obj *o, float *buf, float *a, float *c)
{
    if (cfg->f2C == 0) {
        return 0;
    }
    func_15D3D0((Vec4 *)buf);
    if (func_084708(cfg->f2C, buf) == 0) {
        return 0;
    }
    if (cfg->f48 != 0 && func_084708(cfg->f48, buf) != 0) {
        return 0;
    }
    func_01A2A0((Vec4 *)a);
    Vec3_Sub(c, a, o->pos);
    if (c[0] * c[0] + c[1] * c[1] + c[2] * c[2] <= 625.0f) {
        return 1;
    }
    return 0;
}

void func_15B738(struct Obj *o)
{
    float buf[4];
    float a[4];
    float c[3];
    float *lp;
    char *info;
    Cfg *cfg;
    Inner *in;
    State *h;
    Owner *p;
    Rec *rec;
    Slot *old;
    int r;
    unsigned int f;
    unsigned int flags;
    unsigned int nidx;
    unsigned int style;
    unsigned int alt;
    int oa;

    in = o->inner;
    info = (char *)o->cfg;
    in->f60 = in->f60 - 1;
    cfg = o->cfg;
    if (Visible(cfg, o, buf, a, c)) {
        func_15C260(o, o->f45, 5);
        return;
    }
    if (in->f60 > 0) {
        Vec4_Copy(buf, o->pos);
        r = ((int (*)(float amount, char *out, char *actor, float *other, unsigned long flags))func_0300D8)(D_0020D840, info, (char *)o, (float *)D_0021E9C8, 0);
        h = &in->st;
        p = h->owner;
        lp = a;
        Vec3_Add(a, h->a, p->pos);
        Vec3_Add(c, h->b, p->pos);
        flags = p->flags & 0x1420;
        rec = p->info->recs + p->f44;
        alt = flags | 1;
        f = flags | 0x81;
        if (rec->fC == 0) {
            f = alt;
        }
        if (rec->f10 != 0) {
            f |= 0x100;
        }
        if (rec->f14 != 0) {
            f |= 0x200;
        }
        if (p->info->f3F == 1) {
            f |= 0x800;
        }
        if (((p->flags >> 3) & 1) != 0) {
            f |= 0x400;
        }
        style = f | h->f22;
        nidx = h->f20;
        oa = h->f3 * 0x68;
        oa += (int)D_0022F6F8;
        old = (Slot *)oa;
        if (in->st.id != 0xFFFF) {
            func_095858(old, in->st.id);
            in->st.id = -1;
        }
        h->f3 = nidx;
        func_095270(&D_0022F6F8[nidx], &h->id, lp, c, style);
        if (r == 1) {
            goto r1;
        }
    }
    func_15C260(o, o->f45, 4);
    return;
r1:
    if (in->f7E != 0) {
        in->f7E = 0;
        func_07CD28(o, 0x12, 0.15f, 0, 1, 0.0f);
    }
}
