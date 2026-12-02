/* USA LEVEL_16.REL [0x139C70, 0x139DE4).
 * The pinned GNU EE -O2 -G0 route and SN linker reproduce all 372 bytes.
 * The pending actor transition resets the row, enters state 4, submits
 * the bounds, and selects a float from the mode table.
 * The registration passes this callback the original actor pointer.
 * Revisit with the typed producer and registrar in the complete USA gate.
 */
typedef struct {
    float x, y, z;
} V3;

typedef struct {
    char pad0[0xC];
    int w0C, w10, w14;
    char pad18[0x1C];
} E;

typedef struct {
    char pad0[4];
    E *tab;
    char pad8[0x37];
    unsigned char b3F;
} D;

typedef struct {
    char pad0[0x30];
    V3 pos;
    char pad3C[4];
    D *d;
    unsigned char idx;
    char pad45[0x1F];
    unsigned flags;
} C;

typedef struct {
    char pad0[3];
    unsigned char b3;
    C *c;
    V3 v8;
    V3 v14;
    unsigned char b20;
    char pad21;
    unsigned short h22;
} A;

typedef struct {
    char pad0[0x10];
    A a;
    char pad34[0x30];
    float selection;
    char pad68[8];
    unsigned char b70;
} Outer;

typedef struct {
    float f[16];
} Block;

typedef struct {
    char pad0[0x68];
} T;

typedef struct {
    Block b;
    char pad[16];
} Row;

typedef struct CrabActorConfig B;

typedef struct CrabActor {
    Row row;
    char pad50[4];
    B *b;
    Outer *out;
} CrabActor;

typedef struct {
    float selection;
    float values[7];
} Difficulty;

extern T D_001DE3F8[];
extern int D_001D04A0;
extern const Difficulty D_001CECD0[];
extern void func_016CE8(Row *dst);
extern void func_1394D0(CrabActor *actor, unsigned char old_state, unsigned char new_state);
extern void func_085E58(T *t, A *a, V3 *p, V3 *q, unsigned f);

static __inline__ void vadd(V3 *d, V3 *s, V3 *t)
{
    d->x = s->x + t->x;
    d->y = s->y + t->y;
    d->z = s->z + t->z;
}

void func_139C70(void *actor)
{
    CrabActor *o = actor;
    Outer *out = o->out;
    A *a;
    C *c;
    D *d;
    E *e;
    V3 p;
    V3 q;
    unsigned f;
    unsigned char k;

    func_016CE8(&o->row);
    func_1394D0(o, 0xff, 4);
    a = &out->a;
    c = a->c;
    vadd(&p, &a->v8, &c->pos);
    vadd(&q, &a->v14, &c->pos);
    d = c->d;
    e = &d->tab[c->idx];
    f = (c->flags & 0x1420) | 1 | (e->w0C ? 0x80 : 0);
    if (e->w10)
        f |= 0x100;
    if (e->w14)
        f |= 0x200;
    if (d->b3F == 1)
        f |= 0x800;
    if ((c->flags >> 3) & 1)
        f |= 0x400;
    k = a->b20;
    a->b3 = k;
    func_085E58(&D_001DE3F8[k], a, &p, &q, f | a->h22);
    out->selection = D_001CECD0[D_001D04A0 - 16].selection;
}
