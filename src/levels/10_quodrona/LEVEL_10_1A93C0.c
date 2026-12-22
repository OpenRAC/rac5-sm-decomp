/* RAC5 role
 * Symbol: func_1A93C0
 * Name: ChooseSteeringAction
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: medium
 * Behavior: Picks the next action code of an actor from the horizontal
 *   direction and distance to the point returned by func_019968. It returns 19
 *   or 18 when the actor faces that point closely enough to test a clear line
 *   and 10 when func_1E2ED0 fails. Otherwise it moves the goal point away from
 *   that point, or in front of the view position returned by func_003200, and
 *   returns 17.
 * Evidence: func_026618 is called with the collision proxy flag bit 3 of the
 *   D_00238AF8 pool set and cleared around it, func_1A9270 may already have
 *   chosen a goal, and a caller in the same class uses the returned code as a
 *   movement mode. The names of the action codes are unknown.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1A93C0; one complete USA placement
 */

/* LEVEL_10.REL:0x1A93C0 */
typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Vec2 {
    float x;
    float z;
} Vec2;

typedef struct Proxy {
    char pad0[8];
    unsigned short flags;
    char padA[6];
} Proxy;

typedef struct ProxyPool {
    char pad0[0x64];
    Proxy *proxies;
} ProxyPool;

typedef struct ProxyHandle {
    unsigned short index;
    char pad2;
    unsigned char pool;
} ProxyHandle;

typedef struct Brain {
    char pad0[4];
    ProxyHandle proxy;
    char pad8[0x7C - 8];
    unsigned char busy;
    char pad7D;
    unsigned char close;
    unsigned char ranged;
} Brain;

typedef struct Actor {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    char pad40[0x14];
    Vec2 *goal;
    Brain *brain;
} Actor;

extern char D_0022F468[];
extern ProxyPool D_00238AF8[];

extern int func_1E2ED0(Actor *o);
extern int func_1A9270(Actor *o);
extern Vec4 *func_019968(void);
extern void func_0199D8(Vec4 *out);
extern void func_123D68(Vec4 *out, Actor *o, char *offset);
extern int func_026618(Vec4 *from, Vec4 *to);
extern Actor *func_003200(void);
extern float func_0037C8(void);
extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float SetLen(Vec2 *v, float want)
{
    float s = v->x * v->x + v->z * v->z;
    float len;

    if (s < 2.384185791015625e-07f) {
        return 0.0f;
    }
    len = Sqrt(s);
    s = want / len;
    v->x = s * v->x;
    v->z = s * v->z;
    return len;
}

static __inline__ float Direction(Vec2 *out, Vec4 *from)
{
    Vec4 *to = func_019968();
    out->x = to->x - from->x;
    out->z = to->z - from->z;
    return SetLen(out, 1.0f);
}

static __inline__ void Transform(Vec4 *out, Actor *o, char *offset)
{
    func_123D68(out, o, offset);
}

static __inline__ void HideProxy(ProxyHandle *h)
{
    if (h->index != 0xFFFF) {
        Proxy *p = &D_00238AF8[h->pool].proxies[h->index];
        p->flags |= 8;
    }
}

static __inline__ void ShowProxy(ProxyHandle *h)
{
    if (h->index != 0xFFFF) {
        Proxy *p = &D_00238AF8[h->pool].proxies[h->index];
        p->flags &= 0xFFF7;
    }
}

static __inline__ unsigned char LineClear(Brain *b, Vec4 *from, Vec4 *to)
{
    int seen;

    HideProxy(&b->proxy);
    seen = func_026618(from, to);
    ShowProxy(&b->proxy);
    return seen;
}

static __inline__ unsigned char CanSee(Actor *o, Vec4 *target)
{
    Vec4 eye;
    Brain *b = o->brain;

    Transform(&eye, o, D_0022F468);
    return LineClear(b, &eye, target);
}

static __inline__ void SetLength(Vec2 *out, Vec4 *v, float len)
{
    float s = v->x * v->x + v->z * v->z;

    if (!(s < 2.384185791015625e-07f)) {
        s = len / Sqrt(s);
        out->x = s * v->x;
        out->z = s * v->z;
    }
}

int func_1A93C0(Actor *o)
{
    Vec2 *goal;
    Brain *brain;
    Actor *view;
    Vec2 dir;
    Vec4 target;
    float distance;
    float dot;
    int ready;

    goal = o->goal;
    brain = o->brain;
    if (!func_1E2ED0(o)) {
        return 10;
    }
    if (func_1A9270(o)) {
        return 17;
    }
    distance = Direction(&dir, &o->position);
    dot = dir.x * o->forward.x + dir.z * o->forward.z;
    ready = 0;
    if (dot >= 0.99f) {
        ready = !brain->busy;
    }
    if (ready && (distance < 3.5f || brain->close || !brain->ranged)) {
        func_0199D8(&target);
        return !CanSee(o, &target) ? 18 : 19;
    }
    if (distance < 5.0f) {
        goal->x += dir.x * -5.0f;
        goal->z += dir.z * -5.0f;
        return 17;
    }
    if (distance <= 15.0f && ready) {
        return 19;
    }
    if (distance > 15.0f) {
        goal->x += dir.x * -15.0f;
        goal->z += dir.z * -15.0f;
        return 17;
    }
    view = func_003200();
    SetLength(goal, &view->forward, func_0037C8() + 10.0f);
    goal->x += view->position.x;
    goal->z += view->position.z;
    return 17;
}
