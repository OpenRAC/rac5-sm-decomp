/* RAC5 role
 * Symbol: func_18B358
 * Name: ActivateLvl3Door
 * Kind: descriptive
 * Subsystem: Objects / Lvl3Door
 * Confidence: high
 * Behavior: Activation of a sliding door. It turns the stored offsets of its
 *   two sides, its partner and two further links into pointers, dropping
 *   objects without a class record, and resolves the path, which must have two
 *   points. The door is placed on the first point, or on the second in mode 5,
 *   gets its step per frame from the duration and its description from a table
 *   of five class keys. For the first two descriptions it returns 0 when
 *   func_0272E8 reports flag 0x2F. Otherwise it registers the collision proxy
 *   and returns 1.
 * Evidence: Class callback Lvl3Door::activate. D_0021F414 is the base of the
 *   level data to which offsets are relative; func_081B70 returns the bounds
 *   and func_0951A0 adds the proxy to a grid. The meaning of the flag 0x2F and
 *   of the two unnamed links is not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x18B358; one complete USA placement
 */

/* LEVEL_03.REL:0x18B358 */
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
    char pad18[8];
    unsigned int key;
    char pad24[0x34 - 0x24];
} Rec;

typedef struct {
    char pad00[4];
    Rec *recs;
    char pad08[0x3F - 8];
    unsigned char mode;
} Type;

typedef struct {
    Vec3 pos;
    float w;
} Point;

typedef struct {
    char pad00[4];
    Point *points;
    char pad08[0x14 - 8];
    unsigned short count;
} Path;

typedef struct {
    unsigned int key;
    int sound;
    int handle;
} Look;

typedef struct Obj Obj;

typedef struct {
    Obj *partner_00;
    char *link_04;
    char *link_08;
    Path *path_0C;
    float duration_10;
    float step_14;
    Look *look_18;
    int w1C;
    char pad20[0x10];
    Obj *left_30;
    Obj *right_34;
} Door;

typedef struct {
    int w00;
    char pad04[0xE - 4];
    unsigned char kind;
    unsigned char far;
    Obj *owner;
    int w14;
} Proxy;

struct Obj {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[4];
    Type *type;
    unsigned char b44;
    unsigned char b45;
    unsigned char b46;
    char pad47[0x54 - 0x47];
    Door *door;
    Proxy *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float f70;
    char pad74[2];
    unsigned char b76;
    unsigned char b77;
};

typedef struct {
    char pad[0x68];
} Grid;

extern char *D_0021F414;
extern Look D_002211A0[5];
extern Grid D_0024A578[];

extern unsigned int func_0272E8(int index, int mask);
extern int func_081B70(Vec4 *a, Vec4 *b, Obj *o);
extern void func_0951A0(Grid *grid, Proxy *proxy, Vec4 *a, Vec4 *b, unsigned int flags);

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ int ResolveObject(Obj **slot)
{
    unsigned int offset = (unsigned int)*slot;
    Obj *o;

    if (offset == 0)
        return 0;
    o = (Obj *)(D_0021F414 + offset);
    if (o->type == 0) {
        *slot = 0;
        return 0;
    }
    *slot = o;
    return 1;
}

static __inline__ int Resolve(char **slot)
{
    unsigned int offset = (unsigned int)*slot;

    if (offset == 0)
        return 0;
    *slot = D_0021F414 + offset;
    return 1;
}

static __inline__ unsigned int ProxyFlags(Obj *o)
{
    Type *type = o->type;
    Rec *rec = &type->recs[o->b44];
    unsigned int base = o->flags & 0x1420, fl;

    fl = base | 1;
    if (rec->w0C != 0)
        fl |= 0x80;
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

    if (func_081B70(&a, &b, o) != 0) {
        int far = IsFar(&a, &b);

        proxy->far = far;
        func_0951A0(&D_0024A578[far], proxy, &a, &b, flags);
    }
}

static __inline__ void SetLook(Door *door, unsigned int key)
{
    unsigned int i;

    for (i = 0; i < 5; i++) {
        if (key == D_002211A0[i].key) {
            door->look_18 = &D_002211A0[i];
            break;
        }
    }
}

int func_18B358(Obj *o)
{
    Door *door = o->door;
    Proxy *st = o->state;
    Point *point;

    ResolveObject(&door->left_30);
    ResolveObject(&door->partner_00);
    ResolveObject(&door->right_34);
    Resolve(&door->link_04);
    Resolve(&door->link_08);
    if (!Resolve((char **)&door->path_0C))
        return 0;
    if (door->path_0C->count != 2)
        return 0;
    o->f70 = 0.0f;
    door->step_14 = 1.0f / door->duration_10 * 0.033333335f;
    point = door->path_0C->points;
    if (o->b45 == 5)
        point++;
    Copy(&o->pos, &point->pos);
    o->b77 = 80;
    o->b76 = door->link_08 != 0 ? 255 : 32;
    o->flags |= 0x400;
    o->b46 = 0;
    SetLook(door, o->type->recs[o->b44].key);
    if (door->look_18 == &D_002211A0[0] || door->look_18 == &D_002211A0[1]) {
        if (func_0272E8(0x2F, 0xFF) != 0)
            return 0;
    }
    st->kind = 2;
    st->owner = o;
    st->w14 = 0;
    st->w00 = 0;
    AddProxy(st, o, ProxyFlags(o));
    door->w1C = 0;
    return 1;
}
