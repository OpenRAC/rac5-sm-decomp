/* RAC5 role
 * Symbol: func_15B440
 * Name: UpdateGuardedSegment
 * Kind: inferred
 * Subsystem: Objects / Update
 * Confidence: medium
 * Behavior: Runs one frame of an object with a limited life. It counts its
 *   time down and raises event 5 when a global position lies in its inner
 *   volume, outside its excluded volume and within 25 units of the object.
 *   Otherwise it raises event 4 when the time is over or the spring step
 *   reports the end, and then places both end points of its bounds segment
 *   from the owner position and registers the segment again with fresh flags.
 * Evidence: func_01A2A0 and func_15D3D0 copy a global position, func_084708
 *   tests a point in a volume, func_0307B0 steps a spring with the constants
 *   of D_0021E9C8, func_15C260 receives the event and func_095858 with
 *   func_095270 move the segment in the grid of D_0022F6F8. The object class
 *   and whose position it is are not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x15B440; one complete USA placement
 */

/* LEVEL_01.REL:0x15B440 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    int pad_00[3];
    int w0C;
    int w10;
    int w14;
    char pad_18[0x34 - 0x18];
} Rec;

typedef struct {
    char pad_00[4];
    Rec *recs;
    char pad_08[0x37];
    unsigned char b3F;
} Table;

typedef struct {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[4];
    Table *table;
    unsigned char idx;
    char pad_45[0x1F];
    unsigned int flags;
} Owner;

typedef struct {
    unsigned short slot;
    char pad_02;
    unsigned char set;
    Owner *owner;
    Vec3 a;
    Vec3 b;
    unsigned char b20;
    char pad_21;
    unsigned short h22;
} Slot;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad_00[0x10];
    Vec4 force;
    Slot sl;
    char pad_44[0x1C];
    int time;
} State;

typedef struct {
    char pad_00[0x2C];
    void *inside;
    char pad_30[0x18];
    void *outside;
} Body;

typedef struct {
    char pad_00[0x30];
    Vec4 pos;
    char pad_40[5];
    unsigned char id;
    char pad_46[0xE];
    Body *body;
    State *state;
} Actor;

typedef struct {
    char pad60[0x60];
    void *entries;
    void *nodes;
} Obj;

extern Obj D_0022F6F8[];
extern char D_0021E9C8[];
extern void func_15D3D0(Vec4 *out);
extern void func_01A2A0(Vec4 *out);
extern int func_084708(const void *volume, const Vec4 *point);
extern int func_0307B0(Body *body, Actor *actor, void *spring, Vec4 *force, int mode);
extern void func_15C260(Actor *actor, unsigned char id, int event);
extern void func_095858(Obj *o, unsigned int index);
extern void func_095270(Obj *o, unsigned short *handle, Vec3 *a, Vec3 *b, unsigned int flags);

static __inline__ void Release(Obj *pool, unsigned short *h)
{
    if (*h != 0xFFFF) {
        func_095858(pool, *h);
        *h = 0xFFFF;
    }
}

static __inline__ void Add(Vec3 *out, Vec3 *p, Vec3 *q)
{
    out->x = p->x + q->x;
    out->y = p->y + q->y;
    out->z = p->z + q->z;
}

static __inline__ void Sub(Vec3 *out, Vec4 *p, Vec4 *q)
{
    out->x = p->x - q->x;
    out->y = p->y - q->y;
    out->z = p->z - q->z;
}

static __inline__ void Copy4(Vec4 *out, Vec4 *p)
{
    out->x = p->x;
    out->y = p->y;
    out->z = p->z;
    out->w = p->w;
}

static __inline__ float Dot(Vec3 *p, Vec3 *q)
{
    return p->x * q->x + p->y * q->y + p->z * q->z;
}

static __inline__ float DistSq(Vec4 *p, Vec4 *q)
{
    Vec3 d;

    Sub(&d, p, q);
    return Dot(&d, &d);
}

static __inline__ unsigned char IsPlayerNear(Actor *a)
{
    Body *body = a->body;
    Vec4 eye;
    Vec4 player;

    if (body->inside == 0)
        return 0;
    func_15D3D0(&eye);
    if (func_084708(body->inside, &eye) == 0)
        return 0;
    if (body->outside != 0 && func_084708(body->outside, &eye) != 0)
        return 0;
    func_01A2A0(&player);
    if (DistSq(&player, &a->pos) <= 625.0f)
        return 1;
    return 0;
}

static __inline__ void Register(Slot *sl, Vec3 *lo, Vec3 *hi, int set, unsigned int u)
{
    Release(&D_0022F6F8[sl->set], &sl->slot);
    sl->set = set;
    func_095270(&D_0022F6F8[set], &sl->slot, lo, hi, u);
}

static __inline__ void Attach(Slot *sl)
{
    Owner *o;
    Rec *r;
    Vec3 p0;
    Vec3 p1;
    unsigned int f;
    unsigned int v;
    unsigned int plain;

    o = sl->owner;
    Add(&p0, &sl->a, &o->pos);
    Add(&p1, &sl->b, &o->pos);
    r = &o->table->recs[o->idx];
    f = o->flags & 0x1420;
    plain = f | 1;
    v = f | 0x81;
    if (r->w0C == 0)
        v = plain;
    if (r->w10 != 0)
        v |= 0x100;
    if (r->w14 != 0)
        v |= 0x200;
    if (o->table->b3F == 1)
        v |= 0x800;
    if (o->flags >> 3 & 1)
        v |= 0x400;
    Register(sl, &p0, &p1, sl->b20, v | sl->h22);
}

void func_15B440(Actor *a)
{
    State *s = a->state;
    Body *body = a->body;

    s->time--;
    if (IsPlayerNear(a)) {
        func_15C260(a, a->id, 5);
        return;
    }
    {
        Vec4 pos;

        Copy4(&pos, &a->pos);
        if (s->time <= 0)
            func_15C260(a, a->id, 4);
        else if (func_0307B0(body, a, D_0021E9C8, &s->force, 0) != 0)
            func_15C260(a, a->id, 4);
        Attach(&s->sl);
    }
}
