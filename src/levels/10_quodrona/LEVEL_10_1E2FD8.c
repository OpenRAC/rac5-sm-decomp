/* USA LEVEL_10.REL [0x1E2FD8, 0x1E3160).
 * The RatchetCloneBlaster and RatchetCloneWrench descriptors share this callback.
 * It translates the two bounds by the linked owner's position and registers
 * them in the selected pool slot, releasing the old handle when necessary.
 * Adapted from src/levels/02_rykan_v/LEVEL_02_1C0BF0.c with the clone's +0x04
 * state layout and Quodrona pool and call bindings.
 *
 * The pinned -O2 -G0 link reproduces all 392 bytes, with zero differences.
 * Review descriptor ownership and the local bindings in the program gate
 * before promoting this layout. Related callbacks use different state offsets.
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

typedef struct {
    char pad0[4];
    State beam;
} Beam;

struct Part {
    char pad0[0x58];
    Beam *beam;
};

extern Obj D_00238AF8[];

extern void func_095BC8(Obj *o, unsigned int index);
extern void func_0955E0(Obj *o, unsigned short *handle, float *a, float *b, unsigned int flags);

static __inline__ void Vec3_Add(float *r, float *a, float *b)
{
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
    r[2] = a[2] + b[2];
}

void func_1E2FD8(struct Part *o)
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
    h = &b->beam;
    p = h->owner;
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
    oa += (int)D_00238AF8;
    old = (Obj *)oa;
    if (h->id != 0xFFFF) {
        func_095BC8(old, h->id);
        h->id = 0xFFFF;
    }
    h->f3 = nidx;
    func_0955E0(&D_00238AF8[nidx], &h->id, a, c, style);
}
