/* RAC5 role
 * Symbol: func_15BA58
 * Name: StepGuardAlongPath
 * Kind: inferred
 * Subsystem: Guard actors / Movement
 * Confidence: medium
 * Behavior: Requests event 5 when the player is inside the watched volume
 *   and within 25 units. Otherwise it takes the current point of the path,
 *   shifts it by a fixed offset along the right and forward axes of the actor,
 *   stores x and z as the goal, moves the actor and registers its bounds
 *   segment again. Result 0 of the move requests event 0x13, result 2 requests
 *   event 4.
 * Evidence: func_084708 tests the two trigger volumes, func_0300D8 is the
 *   shared steering step with the step length D_0020D840, and func_095858 and
 *   func_095270 remove and insert the segment in D_0022F6F8. What the event
 *   numbers mean is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x15BA58; one complete USA placement
 */

/* LEVEL_01.REL:0x15BA58 */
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
    char pad_00[0x20];
    Slot sl;
    char pad_44[0x38];
    signed char point;
} State;

typedef struct {
    char pad_00[0x30];
    Vec4 pos;
} Point;

typedef struct {
    char pad_00[0x54];
    Point **points;
} Path;

typedef struct {
    float x;
    float z;
    char pad_08[0x24];
    void *inside;
    char pad_30[4];
    Path *path;
    char pad_38[0x10];
    void *outside;
} Body;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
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
extern const Vec3 D_0021E9F8;
extern float D_0020D840;
extern void func_15D3D0(Vec4 *out);
extern void func_01A2A0(Vec4 *out);
extern int func_084708(const void *volume, const Vec4 *point);
extern int func_0300D8(float amount, Body *body, Actor *actor, char *spring, unsigned int flags);
extern void func_15C260(Actor *actor, unsigned char id, int event);
extern void func_095858(Obj *o, unsigned int index);
extern void func_095270(Obj *o, unsigned short *handle, Vec3 *a, Vec3 *b, unsigned int flags);

static inline void Release(Obj *pool, unsigned short *h)
{
    if (*h != 0xFFFF) {
        func_095858(pool, *h);
        *h = 0xFFFF;
    }
}

static inline void Add(Vec3 *out, Vec3 *p, Vec3 *q)
{
    out->x = p->x + q->x;
    out->y = p->y + q->y;
    out->z = p->z + q->z;
}

static inline void Sub(Vec3 *out, Vec4 *p, Vec4 *q)
{
    out->x = p->x - q->x;
    out->y = p->y - q->y;
    out->z = p->z - q->z;
}

static inline void AddScaled(Vec4 *out, const Vec4 *p, const Vec4 *q, float k)
{
    out->x = p->x + q->x * k;
    out->y = p->y + q->y * k;
    out->z = p->z + q->z * k;
}

static inline void Copy4(Vec4 *out, Vec4 *p)
{
    out->x = p->x;
    out->y = p->y;
    out->z = p->z;
    out->w = p->w;
}

static inline float Dot(Vec3 *p, Vec3 *q)
{
    return p->x * q->x + p->y * q->y + p->z * q->z;
}

static inline float DistSq(Vec4 *p, Vec4 *q)
{
    Vec3 d;

    Sub(&d, p, q);
    return Dot(&d, &d);
}

static inline unsigned char IsPlayerNear(Actor *a)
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

static inline void Register(Slot *sl, Vec3 *lo, Vec3 *hi, int set, unsigned int u)
{
    Release(&D_0022F6F8[sl->set], &sl->slot);
    sl->set = set;
    func_095270(&D_0022F6F8[set], &sl->slot, lo, hi, u);
}

static inline void Attach(Slot *sl)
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

static inline Point **PointAt(Path *path, int index)
{
    return &path->points[index];
}

void func_15BA58(Actor *a)
{
    State *s = a->state;
    Body *body = a->body;
    int result;

    if (IsPlayerNear(a)) {
        func_15C260(a, a->id, 5);
        return;
    }
    {
        Vec4 pos;

        Copy4(&pos, &(*PointAt(body->path, s->point))->pos);
        AddScaled(&pos, &pos, &a->right, -D_0021E9F8.x);
        AddScaled(&pos, &pos, &a->forward, -D_0021E9F8.z);
        body->x = pos.x;
        body->z = pos.z;
        result = func_0300D8(D_0020D840, body, a, D_0021E9C8, 0);
        Attach(&s->sl);
        if (result == 0)
            func_15C260(a, a->id, 0x13);
        else if (result == 2)
            func_15C260(a, a->id, 4);
    }
}
