/* RAC5 role
 * Symbol: func_134F70
 * Name: ActivateCrankBolt
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Raises the multiplayer crank bolt by 0.25, sets its timer to 8.3335 and
 *   registers its bounds. Outside mode zero, runs shared setup once and returns -1.
 * Evidence: The class table assigns this callback to BoltCrankBoltMP. func_085E58
 *   receives both endpoints translated by the owner's position.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x136208
 */
typedef struct { float x, y, z; } V3;
typedef struct { char pad0[0xC]; int w0C; int w10; int w14; char pad18[0x34 - 0x18]; } E;
typedef struct { char pad0[4]; E *tab; char pad8[0x3F - 8]; unsigned char b3F; } D;
typedef struct {
    char pad0[0x30];
    V3 pos;
    char pad3C[0x40 - 0x3C];
    D *d;
    unsigned char idx;
    char pad45[0x64 - 0x45];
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
typedef struct { char pad0[0x68]; } T;
typedef struct {
    int w0;
    A a;
    int w28;
    char pad_2C[4];
    float f30;
} B;
typedef struct {
    char pad0[0x34];
    float f34;
    char pad38[0x20];
    B *b;
    char pad5C[0x14];
    float f70;
    char pad74[3];
    unsigned char b77;
} O;

extern unsigned char D_001BEB7C;
extern int D_001BEB84;
extern T D_001DE778[];
extern int func_111BB8(void);
extern void func_135840(void);
extern struct GDE_Sound *func_105B48(unsigned int key);
extern void func_012E40(A *a, O *o, int x, int y);
extern void func_0857A0(T *t, A *a, V3 *p, V3 *q, unsigned f);

static __inline__ void vadd(V3 *d, V3 *s, V3 *t)
{
    d->x = s->x + t->x;
    d->y = s->y + t->y;
    d->z = s->z + t->z;
}

int func_134F70(O *o)
{
    A *a;
    B *b;
    C *c;
    D *d;
    E *e;
    V3 p;
    V3 q;
    unsigned f;
    unsigned char k;

    if (func_111BB8() != 0) {
        if (D_001BEB7C == 0) {
            func_135840();
            D_001BEB7C = 1;
        }
        return -1;
    }
    if (D_001BEB84 == 0) {
        D_001BEB84 = ((int)func_105B48(0x49209707));
    }
    o->f34 += 0.25f;
    b = o->b;
    o->f70 = 8.3335f;
    a = &b->a;
    b->w28 = 0;
    b->w0 = 0;
    b->f30 = o->f34;
    func_012E40(a, o, 1, 0);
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
    func_0857A0(&D_001DE778[k], a, &p, &q, f | a->h22);
    o->b77 = 0x20;
    return 1;
}
