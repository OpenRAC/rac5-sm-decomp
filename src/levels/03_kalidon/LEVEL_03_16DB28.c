/* RAC5 role
 * Symbol: func_16DB28
 * Name: ActivateFactoryWorker
 * Kind: descriptive
 * Subsystem: Factory worker / Activation
 * Confidence: high
 * Behavior: Activation of a FactoryWorker. Resets the object through
 *   func_07C938, turns an optional and a required stored reference into
 *   addresses, sets the model response to 0.75, installs func_16E4D0 as the
 *   pose callback and records the first loop index whose model id equals
 *   D_0023A1B8 (at most 0 in practice, the test does not use the index). Then
 *   it registers the collision proxy with the pool chosen by the size of the
 *   bounds and marks its pool entry. Returns 1, or 0 when the required
 *   reference is missing or has no model.
 * Evidence: The class callback table names FactoryWorker::activate.
 *   D_0021F414 is the base added to stored references in all siblings,
 *   func_081B70 fills the bounds and func_094EA0 inserts the proxy. The
 *   purpose of the variant byte is not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x16DB28; one complete USA placement
 */

/* LEVEL_03.REL:0x16DB28 */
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
    char pad_00[0xDC];
    void (*update)(Object *);
} Pose;

typedef struct {
    unsigned int optional, required;
    char pad_08[5];
    unsigned char variant;
    char pad_0E[0x1E];
    int state;
} Settings;

struct Object {
    char pad_00[0x40];
    Model *model;
    unsigned char model_index;
    char pad_45[3];
    Pose *pose;
    char pad_4C[8];
    Settings *settings;
    Proxy *proxy;
    char pad_5C[8];
    unsigned int flags;
};

extern unsigned int D_0023A1B8[1];
extern void func_07C938(Object *, float, unsigned int);
extern void func_16E4D0(Object *);

static __inline__ void insert_proxy(Proxy *proxy, Object *object)
{
    Vec4 start, end;
    unsigned int flags;

    proxy->kind = 2;
    proxy->handle = 0xFFFF;
    proxy->owner = object;
    flags = proxy_flags(object->model, object->model_index, object->flags);
    if (func_081B70(&start, &end, object)) {
        int pool = is_far(&start, &end);

        proxy->pool = pool;
        func_094EA0(&D_0024A578[pool], proxy, &start, &end, flags);
    }
}

int func_16DB28(Object *object)
{
    Settings *settings = object->settings;
    Proxy *proxy;
    unsigned int i;

    func_07C938(object, 0.0f, 1);
    if (settings->optional)
        settings->optional = D_0021F414 + settings->optional;
    if (!resolve_resource(&settings->required))
        return 0;

    object->model->entries[object->model_index].response = 0.75f;
    object->pose->update = func_16E4D0;
    settings->state = 0;

    for (i = 0; i < 4; i++) {
        if (D_0023A1B8[0] == object->model->entries[object->model_index].id) {
            settings->variant = i;
            break;
        }
    }

    proxy = object->proxy;
    insert_proxy(proxy, object);
    mark_proxy(proxy);
    return 1;
}
