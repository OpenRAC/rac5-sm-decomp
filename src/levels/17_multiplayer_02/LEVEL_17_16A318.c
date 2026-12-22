/* RAC5 role
 * Symbol: func_16A318
 * Name: ActivateSpawnBuilding
 * Kind: descriptive
 * Subsystem: Objects / SpawnBuilding
 * Confidence: high
 * Behavior: Activation of a spawn building. When func_112590 is not 0 it
 *   runs func_16ABE0 and returns -1. Otherwise the state is cleared, team and
 *   mode are chosen from the asset id (four ids), the five spawn links and, in
 *   the second mode, the target link are turned from offsets into object
 *   pointers or cleared when the object has no class. It returns 0 when the
 *   needed target link is missing; else it claims a slot with func_11D478,
 *   registers the bounds of the building in the near or far pool with flags
 *   taken from the asset record, sets the height to 125 and returns 1.
 * Evidence: The class table names this callback SpawnBuilding::activate.
 *   func_074FD0 gives the two corners and func_086898 receives the pool, the
 *   proxy record, both corners and the flags. The meaning of the slot kept at
 *   offset 0x28 of the state is not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x16A318; one complete USA placement
 */

/* LEVEL_17.REL:0x16A318 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Obj Obj;

typedef struct {
    Obj *spawns[5];
    Obj *target;
} Params;

typedef struct {
    char pad00[0xC];
    int f0C;
    int f10;
    int f14;
    char pad18[8];
    unsigned int id;
    char pad24[0x10];
} Rec;

typedef struct {
    int f00;
    Rec *recs;
    char pad08[0x37];
    unsigned char f3F;
} Class;

typedef struct {
    unsigned short handle;
    unsigned char kind;
    unsigned char far;
    Obj *owner;
} Proxy;

typedef struct {
    int team;
    char pad04[8];
    Proxy proxy;
    float height;
    char pad18[4];
    unsigned char linked;
    unsigned char wasLinked;
    char pad1E[0xA];
    int icon;
} State;

struct Obj {
    char pad00[0x40];
    Class *class;
    unsigned char idx;
    char pad45[0xF];
    Params *params;
    State *state;
    char pad5C[8];
    unsigned int flags;
};

typedef struct {
    char pad00[0x68];
} Pool;

extern char *D_001A7EA4;
extern Pool D_001CF6F8[];

extern void *memset(void *p, int c, unsigned int n);
extern unsigned int func_112590(void);
extern void func_16ABE0(void);
extern int func_11D478(unsigned int team, unsigned int kind);
extern int func_074FD0(void *min, void *max, void *owner);
extern void func_086898(Pool *pool, Proxy *proxy, Vec4 *min, Vec4 *max, unsigned int flags);

static inline int Resolve(Obj **link)
{
    Obj *obj;

    if (*link == 0)
        return 0;
    obj = (Obj *)(D_001A7EA4 + (int)*link);
    if (obj->class == 0) {
        *link = 0;
        return 0;
    }
    *link = obj;
    return 1;
}

static inline unsigned int ProxyFlags(Obj *o)
{
    Class *class = o->class;
    Rec *rec = &class->recs[o->idx];
    unsigned int fl = (o->flags & 0x1420) | 1;

    if (rec->f0C != 0)
        fl |= 0x80;
    if (rec->f10 != 0)
        fl |= 0x100;
    if (rec->f14 != 0)
        fl |= 0x200;
    if (class->f3F == 1)
        fl |= 0x800;
    if ((o->flags >> 3) & 1)
        fl |= 0x400;
    return fl;
}

static inline int IsFar(const Vec4 *a, const Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static inline void InitProxy(Proxy *proxy, Obj *o, int kind)
{
    proxy->kind = kind;
    proxy->owner = o;
    proxy->handle = 0xFFFF;
}

static inline void AddProxy(Proxy *proxy, unsigned int flags)
{
    Vec4 min;
    Vec4 max;

    if (func_074FD0(&min, &max, proxy->owner) != 0) {
        int far = IsFar(&min, &max);

        proxy->far = far;
        func_086898(&D_001CF6F8[far], proxy, &min, &max, flags);
    }
}

int func_16A318(Obj *obj)
{
    State *state;
    Params *params;
    Proxy *proxy;
    unsigned int i;

    if (func_112590()) {
        func_16ABE0();
        return -1;
    }
    state = obj->state;
    params = obj->params;
    memset(state, 0, sizeof(State));
    switch (obj->class->recs[obj->idx].id) {
    case 0x6CC61D05:
        state->team = 0;
        state->linked = 0;
        break;
    case 0xA8A32700:
        state->team = 1;
        state->linked = 0;
        break;
    case 0x7339BD7A:
        state->team = 0;
        state->linked = 1;
        break;
    case 0xE998B445:
        state->team = 1;
        state->linked = 1;
        break;
    }
    for (i = 0; i < 5; i++)
        Resolve(&params->spawns[i]);
    if (state->linked && !Resolve(&params->target))
        return 0;
    state->icon = func_11D478(state->team, state->linked == 0);
    state->wasLinked = state->linked;
    proxy = &state->proxy;
    InitProxy(proxy, obj, 2);
    AddProxy(proxy, ProxyFlags(obj));
    state->height = 125.0f;
    return 1;
}
