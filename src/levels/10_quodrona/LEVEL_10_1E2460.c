/* RAC5 role
 * Symbol: func_1E2460
 * Name: UpdatePathActorState
 * Kind: inferred
 * Subsystem: Actors / Movement
 * Confidence: medium
 * Behavior: Updates one state of an actor: moves it one step along its path
 *   with func_02FEE8, registers the bounds of its linked owner again in the
 *   collision pool and, when the move returned 0, asks the first function of
 *   the state table for the next state and passes it to the second one.
 * Evidence: func_02FEE8 returns the result code of the path step and
 *   receives flag 2. func_095BC8 and func_0955E0 remove and add a node of the
 *   pools at D_00238AF8. The state numbers and the class are not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1E2460; one complete USA placement
 */

/* LEVEL_10.REL:0x1E2460 */
typedef struct { float x, y, z; } Vec3;
typedef struct { char pad00[0x0C]; int w0C; int w10; int w14; char pad18[0x34 - 0x18]; } Rec34;
typedef struct { char pad00[4]; Rec34 *recs; char pad08[0x3F - 8]; unsigned char b3F; } Type;
typedef struct {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[4];
    Type *type;
    unsigned char b44;
    char pad45[0x64 - 0x45];
    int flags;
} Target;
typedef struct {
    unsigned short id;
    unsigned char pad2;
    unsigned char b3;
    Target *target;
    float lo[3];
    float hi[3];
    unsigned char b20;
    char pad21;
    unsigned short u22;
} Proxy;
typedef struct Obj Obj;
typedef struct {
    int (*f0)(Obj *o);
    void (*f1)(Obj *o, int v);
} VT;
typedef struct {
    VT *vt;
    Proxy proxy;
} State;
typedef struct {
    char pad00[0x38];
    int w38;
} Owner;
struct Obj {
    char pad00[0x54];
    Owner *owner;
    State *state;
};
typedef struct { char pad[0x68]; } Rec68;

extern Rec68 D_00238AF8[];
extern char D_00234310[];

extern float D_002167C0;
extern int func_02FEE8(float, Owner *, Obj *, char *, unsigned int);
extern void func_095BC8(Rec68 *r, unsigned int idx);
extern void func_0955E0(Rec68 *r, Proxy *p, Vec3 *lo, Vec3 *hi, unsigned int bits);

static __inline__ void Add3(Vec3 *d, float *a, float *b)
{
    d->x = a[0] + b[0];
    d->y = a[1] + b[1];
    d->z = a[2] + b[2];
}

static __inline__ void UpdateProxy(State *st)
{
    Proxy *p;
    Target *t;
    Rec34 *rec;
    Rec68 *old;
    Vec3 lo;
    Vec3 hi;
    int base;
    int alt;
    int f;
    unsigned int nb;
    unsigned int fl;

    p = &st->proxy;
    t = p->target;
    Add3(&lo, st->proxy.lo, &t->pos.x);
    Add3(&hi, st->proxy.hi, &t->pos.x);
    base = t->flags & 0x1420;
    rec = t->type->recs + t->b44;
    old = (Rec68 *)(p->b3 * 0x68);
    old = (Rec68 *)((char *)D_00238AF8 + (int)old);
    alt = base | 1;
    f = base | 0x81;
    if (rec->w0C == 0)
        f = alt;
    if (rec->w10 != 0)
        f |= 0x100;
    if (rec->w14 != 0)
        f |= 0x200;
    if (t->type->b3F == 1)
        f |= 0x800;
    if (((unsigned int)t->flags >> 3) & 1)
        f |= 0x400;
    nb = p->b20;
    fl = f | p->u22;
    if (st->proxy.id != 0xFFFF) {
        func_095BC8(old, st->proxy.id);
        st->proxy.id = 0xFFFF;
    }
    p->b3 = nb;
    func_0955E0(&D_00238AF8[nb], p, &lo, &hi, fl);
}

void func_1E2460(Obj *obj)
{
    State *st;
    Owner *owner;
    VT *vt;
    int r;
    int res;

    owner = obj->owner;
    st = obj->state;
    res = func_02FEE8(D_002167C0, owner, obj, D_00234310, 2);
    UpdateProxy(st);
    if (res == 0) {
        vt = st->vt;
        r = vt->f0(obj);
        vt->f1(obj, r);
    }
}
