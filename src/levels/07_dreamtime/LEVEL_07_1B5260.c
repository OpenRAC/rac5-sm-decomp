/* RAC5 role
 * Symbol: func_1B5260
 * Name: ActivateRiotCar
 * Kind: descriptive
 * Subsystem: Vehicles / RiotCar
 * Confidence: high
 * Behavior: Activation of a riot car. It returns 0 when the placement record
 *   lacks its main item, the item of index 0 or the item of index 1. Otherwise
 *   it installs two animation callbacks, clears the velocity, stores the start
 *   position and the default directions, enters the path object if one is
 *   given, registers the collision proxy with flags from the class record and
 *   returns 1.
 * Evidence: Class callback RiotCar::activate. func_177D80 looks for the
 *   object on the path, func_177A40 adds it with func_1B75C0 as state
 *   callback, func_083F28 returns the bounds and func_0973F8 adds the proxy to
 *   a grid. The meaning of the three placement items is not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1B5260; one complete USA placement
 */

/* LEVEL_07.REL:0x1B5260 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, z;
} Vec2;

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
    char pad00[0xDC];
    void (*on_DC)(void);
    void (*on_E0)(void);
} Anim;

typedef struct {
    char pad00[0x10];
    int item_10;
    int item_14;
    int item_18;
    void *path_1C;
} Setup;

typedef struct {
    int w00;
    char pad04[0xE - 4];
    unsigned char kind;
    unsigned char far;
    Obj *owner;
    int w14;
    Vec3 start_18;
    Vec3 velocity_24;
    char pad30[0x3C - 0x30];
    Vec3 dir_3C;
    Vec2 dir_48;
    Vec2 dir_50;
    Vec2 dir_58;
    int w60;
    int w64;
    int w68;
    int w6C;
    unsigned char b70;
    unsigned char b71;
    unsigned char b72;
} Proxy;

struct Obj {
    char pad00[0x20];
    Vec3 forward;
    char pad2C[4];
    Vec3 pos;
    char pad3C[4];
    Type *type;
    unsigned char b44;
    unsigned char b45;
    unsigned char b46;
    char pad47;
    Anim *anim;
    char pad4C[8];
    Setup *setup;
    Proxy *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[0x10];
    unsigned int w78;
};

typedef struct {
    char pad[0x68];
} Grid;

extern Vec3 D_0022CB78;
extern Grid D_00244FF8[];

extern void func_1B7190(void);
extern void func_1B70F0(void);
extern void func_1B75C0(Obj *o, unsigned char state);
extern int func_177D80(void *path, Obj *o, unsigned char *out);
extern unsigned char func_177A40(void *path, Obj *o, unsigned char index, Vec3 *pos, Vec3 *forward, void (*callback)(Obj *, unsigned char), int g);
extern int func_083F28(Vec4 *a, Vec4 *b, Obj *o);
extern void func_0973F8(Grid *grid, Proxy *proxy, Vec4 *a, Vec4 *b, unsigned int flags);

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Clear(Vec3 *d)
{
    d->x = 0.0f;
    d->y = 0.0f;
    d->z = 0.0f;
}

static __inline__ void Flatten(Vec2 *d, const Vec3 *s)
{
    d->x = s->x;
    d->z = s->z;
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

    if (func_083F28(&a, &b, o) != 0) {
        int far = IsFar(&a, &b);

        proxy->far = far;
        func_0973F8(&D_00244FF8[far], proxy, &a, &b, flags);
    }
}

int func_1B5260(Obj *o)
{
    Setup *setup;
    Proxy *st;
    void *path;

    o->w78 = (o->w78 & 0xFFF0FFFF) | 0x20000;
    setup = o->setup;
    st = o->state;
    if (setup->item_14 == 0)
        return 0;
    if (setup->item_10 == 0 && o->b45 == 0)
        return 0;
    if (setup->item_18 == 0 && o->b45 == 1)
        return 0;
    o->b46 = 0;
    o->anim->on_DC = func_1B7190;
    o->anim->on_E0 = func_1B70F0;
    o->flags |= 0x1000000;
    Clear(&st->velocity_24);
    Copy(&st->start_18, &o->pos);
    Copy(&st->dir_3C, &D_0022CB78);
    Flatten(&st->dir_50, &D_0022CB78);
    Flatten(&st->dir_58, &D_0022CB78);
    Flatten(&st->dir_48, &D_0022CB78);
    st->w60 = 0;
    st->w64 = 0;
    st->w68 = 0;
    st->b70 = 1;
    st->w6C = 0;
    st->b72 = 1;
    path = setup->path_1C;
    if (path != 0) {
        if (func_177D80(path, o, 0) == 0)
            st->b71 = func_177A40(path, o, o->b45, &o->pos, &o->forward, func_1B75C0, 0);
    }
    st->kind = 2;
    st->owner = o;
    st->w14 = 0;
    st->w00 = 0;
    AddProxy(st, o, ProxyFlags(o) | 0x3800);
    return 1;
}
