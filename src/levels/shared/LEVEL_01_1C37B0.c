/*
 * USA LEVEL_01.REL:0x1C37B0, pinned -O2 -G0.
 * 392/392 bytes exact in this placement.
 * The same literal symbols produce four relocation-word differences in
 * LEVEL_16.
 * Reopen when evidence can establish placement-specific bindings for the
 * two local calls and the pool symbol.
 */

/* Adapted from the repository's LEVEL_02_1B5548.c (GPL-3.0).
 * This object embeds its beam descriptor at state offset 0x10.
 */
typedef struct {
    char pad0[0x68];
} Obj;

typedef struct {
    char pad0[0xC];
    int fC;
    int f10;
    int f14;
    char pad18[0x1C];
} Rec;

typedef struct {
    char pad0[4];
    Rec *recs;
    char pad8[0x37];
    unsigned char f3F;
} Info;

typedef struct {
    char pad0[0x30];
    float pos[3];
    char pad3C[4];
    Info *info;
    unsigned char f44;
    char pad45[0x1F];
    unsigned int flags;
} Owner;

typedef struct {
    char pad0[0x10];
    unsigned short handle;
    char pad12;
    unsigned char pool;
    Owner *owner;
    float a[3];
    float b[3];
    unsigned char next_pool;
    char pad31;
    unsigned short style;
} Beam;

typedef struct {
    unsigned short id;
    char pad2;
    unsigned char f3;
    Owner *owner;
    char pad8[0x18];
    unsigned char f20;
    char pad21;
    unsigned short f22;
} State;

struct Part {
    char pad0[0x58];
    Beam *beam;
};

extern Obj D_0022F6F8[];

extern void func_095858(Obj *o, unsigned int index);
extern void func_095270(Obj *o, unsigned short *handle, float *a, float *b, unsigned int flags);

static __inline__ void Vec3_Add(float *r, float *a, float *b)
{
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
    r[2] = a[2] + b[2];
}

void func_1C37B0(struct Part *o)
{
    float a[3];
    float c[3];
    Beam *b;
    State *h;
    Owner *p;
    Rec *rec;
    Obj *old;
    unsigned int f;
    unsigned int flags;
    unsigned int nidx;
    unsigned int style;
    unsigned int alt;
    int oa;

    b = o->beam;
    h = (State *)&b->handle;
    p = h->owner;
    Vec3_Add(a, b->a, p->pos);
    Vec3_Add(c, b->b, p->pos);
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
    old = (Obj *)oa;
    if (b->handle != 0xFFFF) {
        func_095858(old, b->handle);
        b->handle = 0xFFFF;
    }
    h->f3 = nidx;
    func_095270(&D_0022F6F8[nidx], &h->id, a, c, style);
}
