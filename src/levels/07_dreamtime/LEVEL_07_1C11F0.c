/* RAC5 role
 * Symbol: func_1C11F0
 * Name: ShockSoldier02::activate
 * Kind: descriptive
 * Subsystem: Moby classes / ShockSoldier02
 * Confidence: high
 * Behavior: Clears the 0xB0-byte state of the soldier and returns 0 when its
 *   start state is 6 or more, func_02FC68 rejects its settings or a required
 *   link is missing. It attaches the soldier to its parent when it has one,
 *   registers its collision box in the small or large pool, and takes the
 *   first path state from func_177D80 or func_177A40. It then sets the timers,
 *   reads one value of the per-level tuning table, installs the callback
 *   D_001C3738, sets its scale and returns 1.
 * Evidence: The class table names this slot ShockSoldier02::activate.
 *   D_0022EB00 is indexed by the level D_0022F4F0 and by the slot from
 *   func_0285F0, and func_0970F8 inserts the box in D_00244FF8 as in other
 *   activation bodies of this level. The purpose of several cleared bytes is
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1C11F0; one complete USA placement
 */

/* LEVEL_07.REL:0x1C11F0 */
typedef struct {
    float x, y, z;
} V3;

typedef struct {
    char pad0[0xC];
    int wC;
    int w10;
    int w14;
    char pad1[0x10];
    float f28;
    char pad2[8];
} Row;

typedef struct {
    char pad0[4];
    Row *rows;
    char pad1[0x37];
    unsigned char b3F;
} Cls;

typedef struct {
    char pad[0xDC];
    void *wDC;
} Mod;

typedef struct {
    char pad0[0x29];
    unsigned char b29;
    char pad1[6];
    void *p30;
    int w34;
    void *p38;
    char pad2[1];
    unsigned char b3D;
    unsigned char b3E;
    unsigned char b3F;
} Cfg;

struct Ent;

typedef struct Obj {
    char pad0[0x20];
    V3 v20;
    char padA[4];
    V3 v30;
    char padB[4];
    Cls *cls;
    unsigned char b44;
    unsigned char b45;
    char pad1[2];
    Mod *mod;
    char pad2[8];
    Cfg *cfg;
    struct Ent *ent;
    char pad3[8];
    int w64;
    char pad4[0x0F];
    unsigned char b77;
    unsigned int w78;
} Obj;

typedef struct Ent {
    char pad0[3];
    unsigned char b3;
    Obj *owner;
    V3 a;
    V3 b;
    unsigned char b20;
    char pad21;
    unsigned short h22;
    char pad24[8];
    float f2C;
    char pad30[0x28];
    int w58[4];
    char pad68[0x30];
    float f98;
    V3 scale;
    unsigned char bA8;
    char padA9[2];
    unsigned char bAB;
    char padAC;
    unsigned char bAD;
    unsigned char bAE;
} Ent;

typedef struct {
    char pad[0x68];
} Pool;

typedef struct {
    float values[4][4][4];
} Table;

extern Pool D_00244FF8[];
extern char D_001C3398[];
extern char D_001C3738[];
extern char D_001C3910[];
extern Table D_0022EB00;
extern int D_0022F4F0;
extern void *memset(void *, int, unsigned);
extern int func_02FC68(Cfg *c, Obj *o);
extern void func_0133E8(Ent *e, Obj *o, int a, int b);
extern void func_178540(void *p, Obj *o, void *fn);
extern void func_0970F8(void *tab, Ent *e, V3 *a, V3 *b, unsigned flags);
extern int func_177D80(void *p, Obj *o, void *out);
extern unsigned char func_177A40(void *p, Obj *o, unsigned char k, V3 *p30, V3 *p20, void *d, int z);
extern int func_0285F0(void);
extern void func_1DC998(Obj *o, V3 *out);

static __inline__ void vadd(V3 *r, V3 *a, V3 *b)
{
    r->x = a->x + b->x;
    r->y = a->y + b->y;
    r->z = a->z + b->z;
}

static __inline__ float GetTuning(int column)
{
    return D_0022EB00.values[D_0022F4F0 - 1][func_0285F0()][column];
}

int func_1C11F0(Obj *o)
{
    Ent *e;
    Cfg *c;
    V3 *scale;
    void *path;
    V3 a;
    V3 b;
    unsigned int m;
    unsigned int alt;
    unsigned int flags;
    Cls *cls;
    Row *row;
    Obj *own;
    int pool;
    unsigned int i;

    o->w78 = (o->w78 & 0xFFF0FFFF) | 0x20000;
    e = o->ent;
    c = o->cfg;
    memset(e, 0, 0xB0);
    if (o->b45 >= 6) {
        return 0;
    }
    if (func_02FC68(c, o) == 0) {
        return 0;
    }
    if (c->w34 == 0) {
        return 0;
    }
    func_0133E8(e, o, 1, 0x1010);
    if (c->p30 != 0) {
        func_178540(c->p30, o, D_001C3398);
        if (c->b3F != 0) {
            o->w64 &= ~0x20;
        }
    }
    if (c->b3E == 0 && o->b45 != 0x11) {
        own = e->owner;
        vadd(&a, &e->a, &own->v30);
        vadd(&b, &e->b, &own->v30);
        cls = own->cls;
        row = &cls->rows[own->b44];
        m = own->w64 & 0x1420;
        alt = m | 1;
        flags = m | 0x81;
        if (row->wC == 0) {
            flags = alt;
        }
        if (row->w10 != 0) {
            flags |= 0x100;
        }
        if (row->w14 != 0) {
            flags |= 0x200;
        }
        if (cls->b3F == 1) {
            flags |= 0x800;
        }
        if (((unsigned int)own->w64 >> 3) & 1) {
            flags |= 0x400;
        }
        pool = e->b20;
        e->b3 = pool;
        func_0970F8(&D_00244FF8[pool], e, &a, &b, flags | e->h22);
    }
    path = c->p38;
    if (path != 0) {
        if (func_177D80(path, o, &e->bAE) == 0) {
            e->bAE = func_177A40(path, o, o->b45, &o->v30, &o->v20, D_001C3910, 0);
        }
    }
    o->b77 = 0x1E;
    o->cls->rows[o->b44].f28 = 0.6f;
    o->mod->wDC = D_001C3738;
    e->bAB = 0;
    e->bAD = 0;
    e->f98 = 3.0f;
    e->f2C = GetTuning(1);
    e->bA8 = 0xFF;
    scale = &e->scale;
    for (i = 0; i < 4; i++) {
        e->w58[i] = 0;
    }
    o->mod->wDC = D_001C3738;
    if (c->b3D != 0) {
        c->b29 = 3;
    }
    func_1DC998(o, scale);
    return 1;
}
