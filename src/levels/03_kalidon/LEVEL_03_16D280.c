/* RAC5 role
 * Symbol: func_16D280
 * Name: FactoryInspector_activate
 * Kind: descriptive
 * Subsystem: Moby / FactoryInspector
 * Confidence: high
 * Behavior: Resolves the linked records of the settings and turns two stored
 *   offsets into pointers; it returns 0 when either one has no loaded model.
 *   It obtains a slot for the object from the controller, fills a collision
 *   proxy with the object and its flag word, and registers it in the near or
 *   far pool depending on how large its bounds are. It marks the registered
 *   pool entry, stores 0.75 in the current model entry, sets a four-bit field
 *   of the object to 1 and returns 1.
 * Evidence: The class callback table names this function as
 *   FactoryInspector::activate. func_081B70 returns the object's bounds, and
 *   func_094EA0 registers a proxy with bounds and flags. The purpose of the
 *   stored 0.75 value is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x16D280; one complete USA placement
 */

/* LEVEL_03.REL:0x16D280 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad_00[0xC];
    int occupied_0C, occupied_10, occupied_14;
    char pad_18[8];
    unsigned int id;
    float field_24, response;
    char pad_2C[8];
} ModelEntry;

typedef struct {
    char pad_00[4];
    ModelEntry *entries;
    char pad_08[0x37];
    unsigned char category;
} Model;

typedef struct {
    char pad_00[0x40];
    void *model;
} Resource;

typedef struct Object Object;

typedef struct {
    unsigned short handle;
    unsigned char kind, pool;
    Object *owner;
} Proxy;

typedef struct {
    char pad_00[8];
    unsigned short flags;
    char pad_0A[6];
} PoolEntry;

typedef struct {
    char pad_00[0x64];
    PoolEntry *entries;
} Pool;

extern unsigned int D_0021F414;
extern Pool D_0024A578[];
extern int func_081B70(void *, void *, void *);
extern void func_094EA0(Pool *, Proxy *, Vec4 *, Vec4 *, unsigned int);

static __inline__ int resolve_resource(unsigned int *slot)
{
    unsigned int offset = *slot;
    Resource *resource;

    if (offset == 0)
        return 0;
    resource = (Resource *)(D_0021F414 + offset);
    if (resource->model == 0) {
        *slot = 0;
        return 0;
    }

    *slot = (unsigned int)resource;
    return 1;
}

static __inline__ int is_far(Vec4 *start, Vec4 *end)
{
    float dx = end->x - start->x;
    float dz = end->z - start->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void register_proxy(Proxy *proxy, Vec4 *a, Vec4 *b, unsigned int flags, int pool)
{
    proxy->pool = pool;
    func_094EA0(&D_0024A578[pool], proxy, a, b, flags);
}

static __inline__ unsigned int proxy_flags(Model *model, unsigned int entry, unsigned int flags)
{
    ModelEntry *record = &model->entries[entry];
    unsigned int base = flags & 0x1420;
    unsigned int alt = base | 1;
    unsigned int result = base | 0x81;

    if (!record->occupied_0C)
        result = alt;
    if (record->occupied_10)
        result |= 0x100;
    if (record->occupied_14)
        result |= 0x200;
    if (model->category == 1)
        result |= 0x800;
    if ((flags >> 3) & 1)
        result |= 0x400;
    return result | 0x1000;
}

static __inline__ void mark_proxy(Proxy *proxy)
{
    PoolEntry *entry;

    if (proxy->handle != 0xFFFF) {
        entry = D_0024A578[proxy->pool].entries;
        entry += proxy->handle;
        entry->flags |= 0x10;
    }
}

typedef struct {
    char pad_00[0x10];
    int link_10, link_14, link_18;
    char pad_1C[0xC];
    unsigned char b_28, b_29;
} Obj030090;

typedef struct {
    Obj030090 links;
    unsigned int controller;
    unsigned int secondary;
    int slot;
} Settings;

typedef struct {
    char pad_00[0x58];
    void *slots;
} Controller;

struct Object {
    char pad_00[0x40];
    Model *model;
    unsigned char model_index;
    char pad_45[0xF];
    Settings *settings;
    Proxy *proxy;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[0x10];
    unsigned int render_flags;
};

extern int func_02F6C0(Obj030090 *, Object *);
extern int func_168260(Controller *, Object *, int, float, float);

int func_16D280(Object *object)
{
    Settings *settings = object->settings;
    Proxy *proxy;
    Vec4 start, end;
    unsigned int flags;

    func_02F6C0(&settings->links, object);
    if (!resolve_resource(&settings->controller))
        return 0;

    settings->slot = func_168260((Controller *)settings->controller, object,
                                 (int)settings, 0.5f, 1.0f);
    if (!resolve_resource(&settings->secondary))
        return 0;

    proxy = object->proxy;
    proxy->kind = 2;
    proxy->handle = 0xFFFF;
    proxy->owner = object;
    flags = proxy_flags(object->model, object->model_index, object->flags);
    if (func_081B70(&start, &end, object))
        register_proxy(proxy, &start, &end, flags, is_far(&start, &end));
    mark_proxy(proxy);

    object->model->entries[object->model_index].response = 0.75f;
    object->render_flags = (object->render_flags & 0xFFF0FFFF) | 0x10000;
    return 1;
}
