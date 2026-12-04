/* USA LEVEL_10.REL at 0x175908. pinned linked 836/824 bytes.
 * 187 differing words. First difference +0x18.
 * Compare the controller loop termination paths and the live proxy region values after the four motion calls.
 */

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
    float reset[3];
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
extern float D_00220DF8[3];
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

static __inline__ unsigned int ProxyFlags(const Model *model, unsigned int index,
                                          unsigned int flags)
{
    const ModelEntry *entry = &model->entries[index];
    unsigned int base = flags & 0x1420;
    unsigned int mask = base | 0x81;

    if (entry->shape[0] == 0)
        mask = base | 1;
    if (entry->shape[1] != 0)
        mask |= 0x100;
    if (entry->shape[2] != 0)
        mask |= 0x200;
    if (model->group == 1)
        mask |= 0x800;
    if ((flags >> 3) & 1)
        mask |= 0x400;
    return mask | 0x10;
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

void func_175908(Player *player)
{
    Actor *actor = player->actor;
    Body *body = actor->body;
    Sub *sub;
    Proxy *proxy;
    unsigned int flags;
    Vec4 lo, hi;
    int far;
    int i;
    Controller *controller;
    Method *finish;

    func_0CB458(0x14);
    sub = &body->sub;
    sub->reset[0] = D_00220DF8[0];
    sub->reset[1] = D_00220DF8[1];
    sub->reset[2] = D_00220DF8[2];
    func_173440(sub);
    func_174468(sub);
    sub->changed = 0;
    for (i = 0; i < 2; ++i) {
        int next;
        Choice *choose;

        controller = sub->controller;
        choose = &controller->table->choose;
        next = choose->choose((char *)controller + choose->adjust, sub);
        if (next == -1)
            break;
        func_1743F0(sub, next);
        if (sub->changed)
            break;
    }
    if (sub->countdown > 0.0f)
        sub->countdown -= 1.0f;
    func_173F40(actor, 0);
    proxy = &body->proxy;
    func_174570(sub);
    func_174C08(sub);
    func_175110(sub);
    func_175358(sub);

    CopyTransform(player->transform, actor->transform);
    flags = ProxyFlags(actor->model, actor->index, actor->flags);
    if (func_0823F0(&lo, &hi, proxy->target)) {
        far = hi.x - lo.x > 8.0f || hi.z - lo.z > 8.0f;
        Unlink(proxy);
        proxy->region = far;
        func_0958E0(&D_00238AF8[far], proxy, &lo, &hi, flags);
    } else {
        Unlink(proxy);
    }

    controller = sub->controller;
    finish = &controller->table->finish;
    finish->call((char *)controller + finish->adjust, sub);
    func_173568(sub);
    func_1735A0(sub);
    func_173BF0(sub);
}
