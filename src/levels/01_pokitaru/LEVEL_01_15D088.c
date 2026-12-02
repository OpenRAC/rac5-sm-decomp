/* Beam callback with state at offset 0x20 of the beam.
 * Adapted from src/levels/02_rykan_v/LEVEL_02_1B5548.c using the measured
 * layout and local pool bindings. The pool type follows the local unlink helper.
 * USA Pokitaru, Crab descriptor callback at +0x28.
 * Pinned GNU EE links all 392 bytes at 0x15D088 with zero differences.
 * The registration helper writes and retains the address of the handle.
 * The complete USA level link remains pending.
 */
typedef struct {
    float v[2];
    unsigned short pad8;
    unsigned short fA;
    unsigned short *next;
} Node;

typedef struct {
    unsigned short f0;
    unsigned short f2;
    unsigned short f4;
    unsigned short f6;
} Entry;

typedef struct {
    char pad60[0x60];
    Entry *entries;
    Node *nodes;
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
    unsigned short handle;
    char pad_02;
    unsigned char pool_slot;
    Owner *owner;
    float a[3];
    float b[3];
    unsigned char next_pool_slot;
    char pad_21;
    unsigned short style_flags;
} State;

typedef struct {
    char pad0[0x20];
    State state;
} Beam;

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

void func_15D088(struct Part *o)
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
    h = &b->state;
    p = h->owner;
    Vec3_Add(a, b->state.a, p->pos);
    Vec3_Add(c, b->state.b, p->pos);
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
    style = f | h->style_flags;
    nidx = h->next_pool_slot;
    oa = h->pool_slot * 0x68;
    oa += (int)D_0022F6F8;
    old = (Obj *)oa;
    if (b->state.handle != 0xFFFF) {
        func_095858(old, b->state.handle);
        b->state.handle = 0xFFFF;
    }
    h->pool_slot = nidx;
    func_095270(&D_0022F6F8[nidx], &h->handle, a, c, style);
}
