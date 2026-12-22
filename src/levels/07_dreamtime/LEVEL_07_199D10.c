/* RAC5 role
 * Symbol: func_199D10
 * Name: Lvl07ExplodeDoor_Activate
 * Kind: descriptive
 * Subsystem: Dreamtime / Exploding door
 * Confidence: high
 * Behavior: Turns the door's three reference offsets into addresses by
 *   adding D_0021B094 and returns 0 when one is missing or the referenced
 *   object has no model. It then sets flag 0x20 on the first referenced
 *   object, registers the door's collision proxy with flags derived from its
 *   model part, and tests a saved progress bit: when it is set the pair is
 *   switched through func_19A188 and -1 is returned, otherwise 1.
 * Evidence: Class callback Lvl07ExplodeDoor::activate. func_083F28 computes
 *   the bounding box, func_0973F8 links the proxy node into one of the two
 *   grids of D_00244FF8 and func_027810 reads a bit of the saved progress.
 *   That flag 0x20 hides an object is inferred from func_19A188 only.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x199D10; one complete USA placement
 */

/* LEVEL_07.REL:0x199D10 */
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

typedef struct Proxy {
    struct Proxy *next;
    char pad04[0xA];
    unsigned char kind;
    unsigned char pool;
    Object *owner;
    struct Proxy *previous;
} Proxy;

typedef struct {
    int first;
    int second;
    int link;
} References;

typedef struct {
    char bytes[0x68];
} Pool;

struct Object {
    char pad00[0x40];
    Model *model;
    unsigned char part;
    char pad45[0x54 - 0x45];
    References *references;
    Proxy *proxy;
    char pad5C[8];
    unsigned int flags;
};

extern int D_0021B094;
extern Pool D_00244FF8[];

extern int func_083F28(Vec4 *low, Vec4 *high, Object *object);
extern void func_0973F8(Pool *pool, Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags);
extern unsigned int func_027810(int index, unsigned int bit);
extern void func_19A188(Object *object);

static __inline__ int ResolveObject(int *reference)
{
    Object *object;

    if (*reference == 0)
        return 0;
    object = (Object *)(D_0021B094 + *reference);
    if (object->model == 0) {
        *reference = 0;
        return 0;
    }
    *reference = (int)object;
    return 1;
}

static __inline__ int ResolveReference(int *reference)
{
    if (*reference == 0)
        return 0;
    *reference = D_0021B094 + *reference;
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

static __inline__ void InitProxy(Proxy *proxy, Object *object, int kind)
{
    proxy->kind = kind;
    proxy->owner = object;
    proxy->previous = 0;
    proxy->next = 0;
}

static __inline__ void AddProxy(Proxy *proxy, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_083F28(&low, &high, proxy->owner) != 0) {
        int large = IsLarge(&low, &high);

        proxy->pool = large;
        func_0973F8(&D_00244FF8[large], proxy, &low, &high, flags);
    }
}

int func_199D10(Object *object)
{
    References *references = object->references;
    Proxy *proxy = object->proxy;

    if (!ResolveObject(&references->second))
        return 0;
    if (!ResolveObject(&references->first))
        return 0;
    if (!ResolveReference(&references->link))
        return 0;
    ((Object *)references->first)->flags |= 0x20;
    InitProxy(proxy, object, 2);
    AddProxy(proxy, ProxyFlags(object));
    if (func_027810(0x32, 1)) {
        func_19A188(object);
        return -1;
    }
    return 1;
}
