/* RAC5 role
 * Symbol: func_1845C0
 * Name: ActivateExplodeSprout
 * Kind: descriptive
 * Subsystem: Actors / Explode sprout
 * Confidence: high
 * Behavior: Activation callback of the ExplodeSprout class. It swaps the
 *   object's two horizontal axes with the second one negated, which turns the
 *   object by a quarter, starts animation 0 at time zero with speed value 0.5,
 *   and sets object flag 0x400. It then resets the collision record, derives
 *   its flag word from the class entry and the object flags, and registers it
 *   in the near or far grid of D_00246BF8 when func_088610 yields bounds.
 *   Finally it loads a 16-bit counter from D_0021C944 and a time from
 *   D_0023FB48 and returns 1.
 * Evidence: The class table names this slot ExplodeSprout::activate.
 *   func_09BC40 receives the grid, the record, two bounds and the flags; the
 *   far grid is chosen when the x or z extent exceeds 8. The use of the
 *   counter and the time is not reviewed here.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1845C0; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1845C0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0xC];
    int w0C;
    int w10;
    int w14;
    char pad18[0x34 - 0x18];
} Rec;

typedef struct {
    char pad00[4];
    Rec *recs;
    char pad08[0x3F - 8];
    unsigned char mode;
} Type;

typedef struct Obj Obj;

typedef struct {
    int w00;
    char pad04[0xE - 4];
    unsigned char kind;
    unsigned char far;
    Obj *owner;
    int w14;
} Proxy;

typedef struct {
    char pad00[8];
    float f08;
} Anim;

struct Obj {
    Vec3 right;
    char pad0C[0x14];
    Vec3 forward;
    char pad2C[0x14];
    Type *type;
    unsigned char b44;
    char pad45[3];
    Anim *anim;
    char pad4C[0xC];
    Proxy *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float f70;
    unsigned short h74;
    char pad76;
    unsigned char b77;
};

typedef struct {
    char pad[0x68];
} Grid;

extern unsigned short D_0021C944;
extern float D_0023FB48;
extern Grid D_00246BF8[];

extern void func_083428(Obj *o, float t, unsigned int index);
extern int func_088610(Vec4 *a, Vec4 *b, Obj *o);
extern void func_09BC40(Grid *grid, Proxy *proxy, Vec4 *a, Vec4 *b, unsigned int flags);

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Negate(Vec3 *d, const Vec3 *s)
{
    d->x = -s->x;
    d->y = -s->y;
    d->z = -s->z;
}

static __inline__ unsigned int ProxyFlags(Obj *o)
{
    Type *type = o->type;
    Rec *rec = &type->recs[o->b44];
    unsigned int base = o->flags & 0x1420;
    unsigned int alt = base | 1;
    unsigned int fl = base | 0x81;

    if (rec->w0C == 0)
        fl = alt;
    if (rec->w10 != 0)
        fl |= 0x100;
    if (rec->w14 != 0)
        fl |= 0x200;
    if (type->mode == 1)
        fl |= 0x800;
    if ((o->flags >> 3) & 1)
        fl |= 0x400;
    return fl;
}

static __inline__ int IsFar(const Vec4 *a, const Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void AddProxy(Proxy *proxy, Obj *o, unsigned int flags)
{
    Vec4 a;
    Vec4 b;

    if (func_088610(&a, &b, o) != 0) {
        int far = IsFar(&a, &b);

        proxy->far = far;
        func_09BC40(&D_00246BF8[far], proxy, &a, &b, flags);
    }
}

int func_1845C0(Obj *o)
{
    Proxy *st;
    Vec3 t;

    st = o->state;
    o->b77 = 0x28;
    Copy(&t, &o->forward);
    Negate(&o->forward, &o->right);
    Copy(&o->right, &t);
    func_083428(o, 0.0f, 0);
    o->anim->f08 = 0.5f;
    o->flags |= 0x400;
    st->kind = 2;
    st->owner = o;
    st->w14 = 0;
    st->w00 = 0;
    AddProxy(st, o, ProxyFlags(o) | 0x10);
    o->h74 = D_0021C944;
    o->f70 = D_0023FB48;
    return 1;
}
