/* RAC5 role
 * Symbol: func_180210
 * Name: Electrosoil_Activate
 * Kind: descriptive
 * Subsystem: Ryllus / Electrosoil
 * Confidence: high
 * Behavior: Activate callback. It resolves the driver reference and fails
 *   without one, sets an object flag, converts the arc from degrees to radians
 *   and the two times from frames to half seconds, sets the fade value,
 *   initializes the collision proxy with kind 2 and strength 1.0, registers it
 *   in the pool for small or large bounds, and resolves the two links and the
 *   end link, clearing those whose object has no model. It returns 1.
 * Evidence: Class callback Electrosoil::activate. References are offsets
 *   added to D_0021BD54; func_088610 returns the bounds of the object and
 *   func_09B940 registers a proxy in one of the pools of D_00246BF8. The
 *   purpose of the third float of the proxy is inferred from its initial value
 *   only.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x180210; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x180210 */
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
    float strength;
} Proxy;

typedef struct {
    int links[2];
    int driver;
    float arc;
    float firstTime;
    float secondTime;
    int endLink;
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

extern int D_0021BD54;
extern Pool D_00246BF8[];

extern int func_088610(Vec4 *low, Vec4 *high, Object *object);
extern void func_09B940(Pool *pool, Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags);

static __inline__ int ResolveReference(int *reference)
{
    if (*reference == 0)
        return 0;
    *reference = D_0021BD54 + *reference;
    return 1;
}

static __inline__ int ResolveObject(int *reference)
{
    Object *object;

    if (*reference == 0)
        return 0;
    object = (Object *)(D_0021BD54 + *reference);
    if (object->model == 0) {
        *reference = 0;
        return 0;
    }
    *reference = (int)object;
    return 1;
}

static __inline__ unsigned int ProxyFlags(Object *object)
{
    Model *model = object->model;
    ModelPart *part = &model->parts[object->part];
    unsigned int base = object->flags & 0x1420;
    unsigned int flags = base | 1;
    unsigned int shaped = base | 0x81;

    if (part->shape0C != 0)
        flags = shaped;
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

static __inline__ void InitProxy(Proxy *proxy, Object *object, int kind, float strength)
{
    proxy->strength = strength;
    proxy->kind = kind;
    proxy->index = 0xFFFF;
    proxy->owner = object;
}

static __inline__ void AddProxy(Proxy *proxy, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_088610(&low, &high, proxy->owner) != 0) {
        int large = IsLarge(&low, &high);

        proxy->pool = large;
        func_09B940(&D_00246BF8[large], proxy, &low, &high, flags);
    }
}

int func_180210(Object *object)
{
    Config *config = object->config;
    Proxy *proxy = object->proxy;
    unsigned int i;

    if (!ResolveReference(&config->driver))
        return 0;
    object->flags |= 0x40;
    config->arc = config->arc * 3.1415927f / 180.0f;
    config->firstTime = config->firstTime * 0.033333335f * 0.5f;
    config->secondTime = config->secondTime * 0.033333335f * 0.5f;
    object->fade = 0x50;
    InitProxy(proxy, object, 2, 1.0f);
    AddProxy(proxy, ProxyFlags(object));
    for (i = 0; i < 2; i++)
        ResolveObject(&config->links[i]);
    ResolveObject(&config->endLink);
    return 1;
}
