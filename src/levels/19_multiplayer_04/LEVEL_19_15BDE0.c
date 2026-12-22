/* RAC5 role
 * Symbol: func_15BDE0
 * Name: MP04Cowverter_Activate
 * Kind: descriptive
 * Subsystem: Multiplayer / Cowverter
 * Confidence: high
 * Behavior: Turns the configuration's nonzero reference offset into an
 *   address by adding D_001B5A24, or returns 0 when it is zero. When
 *   func_1135A8 reports 1 or 2 it hands the reference to func_076500 and
 *   returns -1. Otherwise it initializes the object's collision proxy, derives
 *   the collision flags from the model part and the object flags, registers
 *   the proxy in one of two pools by its bounding box size, sets three start
 *   values and returns 1.
 * Evidence: Class callback MP04Cowverter::activate. func_0749E8 computes the
 *   bounding box and func_086308 adds a proxy to a pool of D_001DE578, as in
 *   the other proxy registrations. What the two modes of func_1135A8 stand for
 *   is only inferred from the refusal.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x15BDE0; one complete USA placement
 */

/* LEVEL_19.REL:0x15BDE0 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0xC];
    int shape0C;
    int shape10;
    int shape14;
    char pad18[0x34 - 0x18];
} ModelPart;

typedef struct {
    char pad00[4];
    ModelPart *parts;
    char pad08[0x3F - 8];
    unsigned char kind;
} Model;

typedef struct Object Object;

typedef struct {
    unsigned short index;
    unsigned char kind;
    unsigned char pool;
    Object *owner;
    int timer;
    unsigned char state;
} Proxy;

typedef struct {
    char pad00[4];
    int reference;
} Config;

typedef struct {
    char pad00[0x68];
} Pool;

struct Object {
    char pad00[0x40];
    Model *model;
    unsigned char part;
    char pad45[0x54 - 0x45];
    Config *config;
    Proxy *proxy;
    char pad5C[8];
    unsigned int flags;
    char pad68[0x77 - 0x68];
    unsigned char fade;
};

extern int D_001B5A24;
extern Pool D_001DE578[];

extern unsigned int func_1135A8(void);
extern void func_076500(int reference);
extern int func_0749E8(Vec4 *low, Vec4 *high, Object *object);
extern void func_086308(Pool *pool, Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags);

static __inline__ int ResolveReference(int *reference)
{
    if (*reference == 0)
        return 0;
    *reference = D_001B5A24 + *reference;
    return 1;
}

static __inline__ unsigned int ProxyFlags(Object *object)
{
    Model *model = object->model;
    ModelPart *part = &model->parts[object->part];
    unsigned int base = object->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

    if (part->shape0C == 0)
        flags = plain;
    if (part->shape10 != 0)
        flags |= 0x100;
    if (part->shape14 != 0)
        flags |= 0x200;
    if (model->kind == 1)
        flags |= 0x800;
    if ((object->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static __inline__ int IsLarge(const Vec4 *low, const Vec4 *high)
{
    float dx = high->x - low->x;
    float dz = high->z - low->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void InitProxy(Proxy *proxy, Object *object, int kind)
{
    proxy->kind = kind;
    proxy->index = 0xFFFF;
    proxy->owner = object;
}

static __inline__ void AddProxy(Proxy *proxy, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_0749E8(&low, &high, proxy->owner) != 0) {
        int large = IsLarge(&low, &high);

        proxy->pool = large;
        func_086308(&D_001DE578[large], proxy, &low, &high, flags);
    }
}

int func_15BDE0(Object *object)
{
    Config *config = object->config;
    Proxy *proxy;

    if (!ResolveReference(&config->reference))
        return 0;
    if (func_1135A8() - 1 < 2) {
        func_076500(config->reference);
        return -1;
    }
    proxy = object->proxy;
    InitProxy(proxy, object, 2);
    AddProxy(proxy, ProxyFlags(object) | 0x10);
    proxy->timer = 0;
    proxy->state = 3;
    object->fade = 0x60;
    return 1;
}
