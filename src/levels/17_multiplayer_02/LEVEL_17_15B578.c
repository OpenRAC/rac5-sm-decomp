/* RAC5 role
 * Symbol: func_15B578
 * Name: ActivatePlayerTurret
 * Kind: descriptive
 * Subsystem: Weapons / Player turret
 * Confidence: high
 * Behavior: Activation callback of the PlayerTurret class. Clears the 0x4C
 *   byte record, sets a scale of 1 and a size of 200, looks up asset 0x39 of
 *   type 8 and stores its handle, and publishes the class configuration in
 *   D_001B1564 when that is still empty. It then fills the collision proxy,
 *   derives its flag word from the class entry and the object flags, and
 *   registers it in the near or far set of D_001CF6F8 when func_074FD0 yields
 *   bounds. Sets object flag 0x400 and returns 1.
 * Evidence: The class table names this slot PlayerTurret::activate.
 *   func_107580 searches the loaded assets by signature and type and returns a
 *   slot index, and func_086898 receives the proxy with its two bounds; the
 *   far set is chosen when the x or z extent exceeds 8.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x15B578; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x15B578 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad0[0xC];
    int a0C;
    int b10;
    int c14;
    char pad18[0x34 - 0x18];
} Rec;

typedef struct {
    char pad0[4];
    Rec *recs;
    char pad8[0x3F - 8];
    unsigned char sel3F;
} Cfg;

typedef struct Obj Obj;

typedef struct {
    unsigned short h0;
    unsigned char kind;
    unsigned char far;
    Obj *owner;
} Sub;

typedef struct {
    char pad0[0x18];
    float f18;
    char pad1C[8];
    int w24;
    char pad28[0x30 - 0x28];
    Sub sub;
    float f38;
    char pad3C[0x48 - 0x3C];
    unsigned char b48;
    char pad49[0x4C - 0x49];
} Node;

typedef struct {
    char pad[0x68];
} Entry;

struct Obj {
    char pad0[0x40];
    Cfg *cfg;
    unsigned char idx;
    char pad45[0x58 - 0x45];
    Node *node;
    char pad5C[8];
    unsigned int flags;
};

extern Cfg *D_001B1564;
extern Entry D_001CF6F8[];
extern void *memset(void *p, int c, unsigned int n);

extern int func_107580(unsigned int kind, int count);
extern int func_074FD0(Vec4 *a, Vec4 *b, Obj *o);
extern void func_086898(Entry *e, Sub *s, Vec4 *a, Vec4 *b, unsigned int flags);

static __inline__ unsigned int ProxyFlags(Obj *o)
{
    Cfg *cfg = o->cfg;
    Rec *rec = &cfg->recs[o->idx];
    unsigned int base = o->flags & 0x1420;
    unsigned int alt = base | 1;
    unsigned int fl = base | 0x81;

    if (rec->a0C == 0)
        fl = alt;
    if (rec->b10 != 0)
        fl |= 0x100;
    if (rec->c14 != 0)
        fl |= 0x200;
    if (cfg->sel3F == 1)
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

static __inline__ void InitProxy(Sub *sub, Obj *o, int kind)
{
    sub->kind = kind;
    sub->owner = o;
    sub->h0 = 0xFFFF;
}

static __inline__ void AddProxy(Sub *sub, unsigned int flags)
{
    Vec4 p0;
    Vec4 p1;

    if (func_074FD0(&p0, &p1, sub->owner) != 0) {
        int far = IsFar(&p0, &p1);

        sub->far = far;
        func_086898(&D_001CF6F8[far], sub, &p0, &p1, flags);
    }
}

static __inline__ void LoadAsset(int *asset, unsigned int kind, int count)
{
    *asset = func_107580(kind, count);
}

int func_15B578(Obj *o)
{
    Node *n = o->node;
    Sub *sub;

    memset(n, 0, sizeof(Node));
    n->f18 = 1.0f;
    n->f38 = 200.0f;
    LoadAsset(&n->w24, 0x39, 8);
    n->b48 = 0;
    if (D_001B1564 == 0)
        D_001B1564 = o->cfg;
    sub = &n->sub;
    InitProxy(sub, o, 2);
    AddProxy(sub, ProxyFlags(o) | 0x10);
    o->flags |= 0x400;
    return 1;
}
