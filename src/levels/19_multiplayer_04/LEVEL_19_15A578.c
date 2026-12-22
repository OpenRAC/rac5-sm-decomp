/* RAC5 role
 * Symbol: func_15A578
 * Name: SetActorState
 * Kind: descriptive
 * Subsystem: Multiplayer / Actor states
 * Confidence: medium
 * Behavior: Leaving state 4 clears the actor's entry in the slot table.
 *   States 1, 2 and 5 set two flags and mean unlinked and inactive. State 3
 *   sets a random timer of 5 to 10; state 4 sets a timer of 3, picks a random
 *   spot within ten units of the home point and moves the target there. Both
 *   mean linked and active and call func_15A980. When the linked or active
 *   mark changes, the actor's grid proxy is registered or unlinked and the
 *   companion effect is started or stopped. Then the state number is stored.
 * Evidence: func_086608 registers a proxy in one of the two pools of
 *   D_001DE578, chosen by the box size from func_0749E8. func_02E600 receives
 *   the target position and the actor's place record, whose two values are
 *   then overwritten with x and z. The caller at 0x1598C0 picks the state.
 *   What the actor is and what func_118E70 starts is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x15A578; one complete USA placement
 */

/* LEVEL_19.REL:0x15A578 */
typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad00[0xC];
    int w0C;
    int w10;
    int w14;
    char pad18[0x1C];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
    char pad08[0x37];
    unsigned char kind;
} Model;

typedef struct Actor Actor;

typedef struct Proxy {
    struct Proxy *next;
    char pad04[0xB];
    unsigned char pool;
    Actor *owner;
    struct Proxy **link;
} Proxy;

typedef struct {
    char pad00[0x2C];
    Proxy proxy;
    char pad44[0x80];
    Vec4 target;
    Vec3 home;
    char padE0[8];
    int slot;
    unsigned char linked;
    unsigned char active;
} Data;

struct Actor {
    char pad00[0x40];
    Model *model;
    unsigned char part;
    unsigned char state;
    char pad46[0xE];
    Vec2 *place;
    Data *data;
    char pad5C[8];
    int flags;
    char pad68[8];
    float timer;
};

typedef struct {
    char pad00[0x68];
} Pool;

extern int D_002E57A8[];
extern Pool D_001DE578[];

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern int func_02E600(Vec2 *place, float *pos, int flag);
extern int func_0749E8(Vec4 *low, Vec4 *high, Actor *actor);
extern void func_086608(Pool *pool, Proxy *proxy, Vec4 *low, Vec4 *high, int bits);
extern void func_118E70(char *actor, int a, unsigned int b, int c, int d);
extern void func_118F28(Actor *actor);
extern void func_15A980(Actor *actor, int mode, float blend);

static __inline__ float Rand01(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static __inline__ float RandRange(float low, float high)
{
    float range = high - low;

    return (float)rand() * 4.656612873077393e-10f * range + low;
}

static __inline__ float RandAngle(void)
{
    return Rand01() * 2.0f * 3.1415927f;
}

static __inline__ void Scale(Vec4 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static __inline__ void Add(Vec4 *v, const Vec3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

static __inline__ void SetPlace(Vec2 *place, float x, float y)
{
    place->x = x;
    place->y = y;
}

static __inline__ void Unlink(Proxy *p)
{
    if (p->link != 0) {
        *p->link = p->next;
        if (p->next != 0)
            p->next->link = p->link;
        p->link = 0;
    }
}

static __inline__ unsigned int ProxyFlags(Actor *o)
{
    unsigned int bits;
    unsigned int keep;
    unsigned int plain;
    Part *part;

    part = &o->model->parts[o->part];
    keep = o->flags & 0x1420;
    plain = keep | 1;
    bits = keep | 0x81;
    if (part->w0C == 0)
        bits = plain;
    if (part->w10 != 0)
        bits |= 0x100;
    if (part->w14 != 0)
        bits |= 0x200;
    if (o->model->kind == 1)
        bits |= 0x800;
    if (((unsigned int)o->flags >> 3) & 1)
        bits |= 0x400;
    return bits;
}

static __inline__ void Register(Actor *o, Proxy *p)
{
    Vec4 low;
    Vec4 high;
    unsigned int bits = ProxyFlags(o) | 0x10;

    if (func_0749E8(&low, &high, p->owner)) {
        float dx = high.x - low.x;
        float dz = high.z - low.z;
        int far;

        if (dx > 8.0f || dz > 8.0f)
            far = 1;
        else
            far = 0;
        p->pool = far;
        func_086608(&D_001DE578[far], p, &low, &high, bits);
    }
}

void func_15A578(Actor *actor, int requested, int unused)
{
    unsigned char state = requested;
    int linked = 0;
    int active = 0;
    Vec2 *place = actor->place;
    Data *data = actor->data;

    if (actor->state == 4)
        D_002E57A8[data->slot] = 0;
    switch (state) {
    case 1:
    case 2:
    case 5:
        actor->flags |= 0x420;
        linked = 0;
        active = 0;
        break;
    case 3:
        actor->flags &= ~0x20;
        actor->flags &= ~0x400;
        linked = 1;
        active = 1;
        actor->timer = RandRange(5.0f, 10.0f);
        func_15A980(actor, 0, 0.15f);
        break;
    case 4: {
        Vec4 *target = &data->target;
        float reach = 10.0f;
        float angle;

        actor->flags &= ~0x20;
        actor->flags &= ~0x400;
        actor->timer = 3.0f;
        linked = 1;
        active = 1;
        angle = RandAngle();
        data->target.x = cosf(angle);
        data->target.z = sinf(angle);
        data->target.y = 0.0f;
        data->target.w = 1.0f;
        Scale(target, Rand01() * reach);
        Add(target, &data->home);
        func_02E600(place, &target->x, 0);
        SetPlace(place, data->target.x, data->target.z);
        func_15A980(actor, 2, 0.15f);
        break;
    }
    }
    if (linked != data->linked) {
        if (linked)
            Register(actor, &data->proxy);
        else
            Unlink(&data->proxy);
        data->linked = linked;
    }
    if (active != data->active) {
        if (active)
            func_118E70((char *)actor, 0x49, 0xFFFFFFFF, 6, 6);
        else
            func_118F28(actor);
        data->active = active;
    }
    actor->state = state;
}
