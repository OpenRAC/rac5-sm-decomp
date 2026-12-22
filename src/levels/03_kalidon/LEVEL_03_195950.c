/* RAC5 role
 * Symbol: func_195950
 * Name: ActivateShowcase
 * Kind: descriptive
 * Subsystem: Actors / Showcase activation
 * Confidence: medium
 * Behavior: Activation method of the showcase object. It converts the
 *   offsets in the object's resource record into addresses and returns 0 when
 *   the first one is missing. It then clears the object's part flags and proxy
 *   links, starts the optional animation with a follow-up callback, prepares
 *   the collision proxy with its owner and flag word and registers it with the
 *   near or far sweep entry when two probe points are available. It returns 1.
 * Evidence: The class callback Lvl3Showcase::activate points here;
 *   D_0021F414 is added to three stored offsets, func_16AE70 stores the object
 *   and the callback in the animation record, and func_081B70 and func_094EA0
 *   probe and register the proxy as in the other platform objects. The meaning
 *   of the individual flag bits is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x195950; one complete USA placement
 */

/* LEVEL_03.REL:0x195950 */
typedef struct { char pad00[0x0C]; int w0C; int w10; int w14; char pad18[0x34 - 0x18]; } Rec34;
typedef struct { char pad00[4]; Rec34 *recs; char pad08[0x3F - 8]; unsigned char b3F; } Type;

typedef struct Part {
    char pad00[0x61];
    unsigned char b61;
} Part;

typedef struct Res {
    Part *w0;
    int w4;
    struct Res *w8;
    char pad0C[0x34];
    int w40;
} Res;

typedef struct Obj Obj;

typedef struct {
    unsigned short id;
    unsigned char b2;
    unsigned char b3;
    Obj *owner;
    int w8;
    int wC;
} State;

struct Obj {
    char pad00[0x40];
    Type *type;
    unsigned char b44;
    char pad45[0x54 - 0x45];
    Res *res;
    State *state;
    char pad5C[8];
    int flags;
    char pad68[0xE];
    unsigned char b76;
    unsigned char b77;
};

struct Tab {
    char pad00[0x68];
};

extern char *D_0021F414;
extern struct Tab D_0024A578[];

extern int func_081B70(float *a, float *b, Obj *o);
extern void func_094EA0(struct Tab *t, State *seg, float *a, float *b, unsigned int flags);
extern void func_16AE70(Res *r, Obj *o, void (*cb)(Obj *));
extern void func_196020(Obj *o);

static __inline__ int Fix(int *p)
{
    if (*p == 0) {
        return 0;
    }
    *p = (int)D_0021F414 + *p;
    return 1;
}

static __inline__ int FixRes(Res **p)
{
    Res *r;

    if (*p == 0) {
        return 0;
    }
    r = (Res *)(D_0021F414 + (int)*p);
    if (r->w40 == 0) {
        *p = 0;
        return 0;
    }
    *p = r;
    return 1;
}

static __inline__ int IsFar(float *a, float *b)
{
    float dx = b[0] - a[0];
    float dz = b[2] - a[2];

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

int func_195950(Obj *obj)
{
    Res *res;
    State *st;
    Type *type;
    Rec34 *rec;
    float a[4];
    float b[4];
    unsigned int base;
    unsigned int fl;
    unsigned int flags;
    int far;

    res = obj->res;
    st = obj->state;
    if (!Fix((int *)&res->w0)) {
        return 0;
    }
    res->w0->b61 = res->w0->b61 & 0xFE;
    Fix(&res->w4);
    obj->b77 = 0x20;
    obj->b76 = 0x20;
    st->w8 = 0;
    st->wC = 0;
    obj->flags |= 0x400;
    if (FixRes(&res->w8)) {
        func_16AE70(res->w8, obj, func_196020);
        obj->flags &= ~0x20;
    }
    st->b2 = 2;
    st->owner = obj;
    st->id = 0xFFFF;
    type = obj->type;
    rec = &type->recs[obj->b44];
    flags = obj->flags;
    base = flags & 0x1420;
    fl = base | 1;
    if (rec->w0C != 0) {
        fl = base | 0x81;
    }
    if (rec->w10 != 0) {
        fl |= 0x100;
    }
    if (rec->w14 != 0) {
        fl |= 0x200;
    }
    if (type->b3F == 1) {
        fl |= 0x800;
    }
    if ((flags >> 3) & 1) {
        fl |= 0x400;
    }
    if (func_081B70(a, b, obj) != 0) {
        far = IsFar(a, b);
        st->b3 = far;
        func_094EA0(&D_0024A578[far], st, a, b, fl);
    }
    return 1;
}
