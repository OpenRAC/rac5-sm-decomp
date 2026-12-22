/* RAC5 role
 * Symbol: func_131B70
 * Name: UpdateAttackTarget
 * Kind: inferred
 * Subsystem: Actors / Targeting
 * Confidence: medium
 * Behavior: Per-frame step of an actor that attacks a target. A target with
 *   one of the flags 0x40E is dropped; without a target the next mode from
 *   func_130A38 is entered. Otherwise the direction and distance to the target
 *   are refreshed and a timer counts down: when it ends, plan 2 enters mode 5,
 *   and plan 1 keeps aiming for 60 more frames if the target is within the
 *   range and angle of the descriptor from func_133CF8, else enters the next
 *   mode. When the actor follows a matrix, its frame, position and pooled
 *   bounds are updated.
 * Evidence: func_1345F8 is the accepted line-of-sight check of the target
 *   and returns direction and distance; func_133CF8 returns the range and
 *   cosine pair; func_07B530 and func_08E1C0 read the corners and insert the
 *   proxy in the near or far pool of D_0021C478. The meaning of the plan value
 *   and of mode 5 is not known.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x131B70; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x131B70 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Obj Obj;
typedef struct State State;

typedef struct {
    char pad00[0xC];
    int f0C;
    int f10;
    int f14;
    char pad18[0x1C];
} Rec;

typedef struct {
    int f00;
    Rec *recs;
    char pad08[0x37];
    unsigned char f3F;
} Class;

typedef struct Proxy {
    struct Proxy *next;
    char pad04[0xB];
    unsigned char far;
    void *owner;
    struct Proxy *prev;
} Proxy;

struct State {
    Proxy proxy;
    char pad18[0x54];
    Obj *target;
    int timer;
    Vec4 *follow;
    Vec3 position;
    char pad84[0x24];
    Vec4 frame;
    char padB8[0x28];
    int plan;
    char padE4[4];
    unsigned int proxyFlags;
    char padEC[8];
    unsigned char planned;
};

struct Obj {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
    Class *class;
    unsigned char idx;
    char pad45[0x13];
    State *state;
    char pad5C[8];
    unsigned int flags;
};

typedef struct {
    float range;
    float cosine;
} Reach;

typedef struct {
    char pad00[0x68];
} Pool;

extern Pool D_0021C478[];

extern void *memset(void *p, int c, unsigned int n);
extern int func_130A38(Obj *obj);
extern void func_130CA8(Obj *obj, unsigned char mode, int force);
extern int func_1345F8(Obj *obj, State *state, Vec3 *dir, float *distance);
extern Reach *func_133CF8(Obj *obj, State *state);
extern void func_11E9C0(Obj *obj, Vec4 *frame, Vec4 *follow);
extern void func_11A210(Vec3 *out, Vec4 *follow);
extern int func_07B530(void *min, void *max, void *owner);
extern void func_08E1C0(Pool *pool, Proxy *proxy, Vec4 *min, Vec4 *max, unsigned int flags);

static inline float Dot(const Vec3 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline unsigned int ProxyFlags(Obj *o)
{
    Class *class = o->class;
    Rec *rec = &class->recs[o->idx];
    unsigned int base = o->flags & 0x1420;
    unsigned int alt = base | 1;
    unsigned int fl = base | 0x81;

    if (rec->f0C == 0)
        fl = alt;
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

static inline void Unlink(Proxy *proxy)
{
    if (proxy->prev) {
        proxy->prev->next = proxy->next;
        if (proxy->next)
            proxy->next->prev = proxy->prev;
        proxy->prev = 0;
    }
}

static inline void InsertProxy(Proxy *proxy, Vec4 *min, Vec4 *max, int far, unsigned int flags)
{
    Unlink(proxy);
    proxy->far = far;
    func_08E1C0(&D_0021C478[far], proxy, min, max, flags);
}

static inline void MoveProxy(Proxy *proxy, unsigned int flags)
{
    Vec4 min;
    Vec4 max;

    if (func_07B530(&min, &max, proxy->owner) != 0) {
        InsertProxy(proxy, &min, &max, IsFar(&min, &max), flags);
    } else {
        Unlink(proxy);
    }
}

void func_131B70(Obj *obj)
{
    State *state = obj->state;
    Vec3 dir;
    float distance;
    Reach *reach;

    if (state->target && (state->target->flags & 0x40E))
        state->target = 0;
    if (!state->target) {
        func_130CA8(obj, func_130A38(obj), 0);
        return;
    }
    memset(&dir, 0, sizeof(dir));
    distance = 0.0f;
    func_1345F8(obj, state, &dir, &distance);
    if (--state->timer <= 0) {
        if (state->plan == 2) {
            func_130CA8(obj, 5, 0);
        } else if (state->plan == 1) {
            state->planned = 1;
            reach = func_133CF8(obj, state);
            if (distance <= reach->range && Dot(&dir, &obj->forward) > reach->cosine)
                state->timer = 60;
            else
                func_130CA8(obj, func_130A38(obj), 0);
        }
    }
    if (state->follow) {
        func_11E9C0(obj, &state->frame, state->follow);
        func_11A210(&state->position, state->follow);
        MoveProxy(&state->proxy, ProxyFlags(obj) | state->proxyFlags);
    }
}
