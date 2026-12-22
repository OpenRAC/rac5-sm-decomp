/* RAC5 role
 * Symbol: func_175908
 * Name: UpdateRiddenActor
 * Kind: descriptive
 * Subsystem: Vehicle / Player attachment
 * Confidence: medium
 * Behavior: Runs one frame of the actor stored at 0x59C of the player: calls
 *   the attached controller through its method table, decrements a countdown,
 *   runs the motion steps, copies the actor transform to the player and
 *   refreshes the collision proxy of the actor. The player transform and the
 *   proxy record are changed; nothing is returned.
 * Evidence: The 16 floats are copied from the actor to the player,
 *   func_0823F0 yields the two box corners passed to func_0958E0, and
 *   func_1743F0 receives the state chosen by the controller. The meaning of
 *   the actor and the gameplay name of the controller are still unknown.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x175908; one complete USA placement
 */

/* LEVEL_10.REL:0x175908 */
typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;
typedef struct { char pad00[0x68]; } Region;
typedef struct {
    char pad00[0xC];
    int shape[3];
    char pad18[0x1C];
} ModelEntry;
typedef struct {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x37];
    unsigned char group;
} Model;
typedef struct Sub Sub;
typedef struct {
    short adjust;
    short pad02;
    void (*call)(void *, Sub *);
} Method;
typedef struct {
    short adjust;
    short pad02;
    int (*choose)(void *, Sub *);
} Choice;
typedef struct {
    Method entries[5];
    Choice choose;
    Method finish;
} ControllerTable;
typedef struct { ControllerTable *table; } Controller;
struct Sub {
    char pad00[0x34];
    float countdown;
    char pad38[0x10];
    Controller *controller;
    char pad4C[0x24];
    unsigned char changed;
    char pad71[0x5B];
    Vec3 reset;
    char padD8[0x9C];
};
typedef struct Proxy Proxy;
struct Proxy {
    Proxy *next;
    char pad04[0xB];
    unsigned char region;
    void *target;
    Proxy *prev;
};
typedef struct {
    char pad00[0x50];
    Sub sub;
    Proxy proxy;
} Body;
typedef struct {
    float transform[16];
    Model *model;
    unsigned char index;
    char pad45[0x13];
    Body *body;
    char pad5C[8];
    unsigned int flags;
} Actor;
typedef struct {
    float transform[16];
    char pad40[0x55C];
    Actor *actor;
} Player;

extern Region D_00238AF8[];
extern const Vec3 D_00220DF8;
extern void func_0CB458(unsigned char value);
extern void func_173440(Sub *sub);
extern void func_174468(Sub *sub);
extern void func_1743F0(Sub *sub, int index);
extern void func_173F40(Actor *actor, int mode);
extern void func_174570(Sub *sub);
extern void func_174C08(Sub *sub);
extern void func_175110(Sub *sub);
extern void func_175358(Sub *sub);
extern int func_0823F0(Vec4 *lo, Vec4 *hi, void *target);
extern void func_0958E0(Region *region, Proxy *proxy, Vec4 *lo, Vec4 *hi,
                       unsigned int flags);
extern void func_173568(Sub *sub);
extern void func_1735A0(Sub *sub);
extern void func_173BF0(Sub *sub);

static __inline__ void CopyTransform(float *dst, const float *src)
{
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
}

static __inline__ void Copy3(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ unsigned int ProxyFlags(const Model *model, unsigned int index, unsigned int flags)
{
    const ModelEntry *entry = &model->entries[index];
    unsigned int base = flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int mask = base | 0x81;

    if (entry->shape[0] == 0)
        mask = plain;
    if (entry->shape[1] != 0)
        mask |= 0x100;
    if (entry->shape[2] != 0)
        mask |= 0x200;
    if (model->group == 1)
        mask |= 0x800;
    if ((flags >> 3) & 1)
        mask |= 0x400;
    return mask;
}

static __inline__ int IsFar(const Vec4 *a, const Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Unlink(Proxy *proxy)
{
    if (proxy->prev != 0) {
        proxy->prev->next = proxy->next;
        if (proxy->next != 0)
            proxy->next->prev = proxy->prev;
        proxy->prev = 0;
    }
}

static __inline__ void Link(Proxy *proxy, Vec4 *lo, Vec4 *hi, int region, unsigned int flags)
{
    Unlink(proxy);
    proxy->region = region;
    func_0958E0(&D_00238AF8[region], proxy, lo, hi, flags);
}

static __inline__ void UpdateProxy(Proxy *proxy, unsigned int flags)
{
    Vec4 lo;
    Vec4 hi;

    if (func_0823F0(&lo, &hi, proxy->target)) {
        Link(proxy, &lo, &hi, IsFar(&lo, &hi), flags);
    } else {
        Unlink(proxy);
    }
}

static __inline__ void RunController(Sub *sub)
{
    int i = 0;
    int next;

    sub->changed = 0;
    do {
        if (i >= 2)
            break;
        next = sub->controller->table->choose.choose((char *)sub->controller + sub->controller->table->choose.adjust, sub);
        if (next == -1)
            break;
        func_1743F0(sub, next);
        i++;
    } while (sub->changed == 0);
}

void func_175908(Player *player)
{
    Actor *actor = player->actor;
    Body *body = actor->body;
    Sub *sub;

    func_0CB458(0x14);
    Copy3(&body->sub.reset, &D_00220DF8);
    sub = &body->sub;
    func_173440(sub);
    func_174468(sub);
    RunController(sub);
    if (sub->countdown > 0.0f)
        sub->countdown -= 1.0f;
    func_173F40(actor, 0);
    func_174570(sub);
    func_174C08(sub);
    func_175110(sub);
    func_175358(sub);
    CopyTransform(player->transform, actor->transform);
    UpdateProxy(&body->proxy, ProxyFlags(actor->model, actor->index, actor->flags) | 0x10);
    sub->controller->table->finish.call((char *)sub->controller + sub->controller->table->finish.adjust, sub);
    func_173568(sub);
    func_1735A0(sub);
    func_173BF0(sub);
}
