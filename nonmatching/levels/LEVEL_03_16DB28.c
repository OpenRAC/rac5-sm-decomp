/* 648 of 636 bytes in USA LEVEL_03, first difference +0x34.
 * Revisit the model search and the callback/proxy local lifetimes.
 */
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
    unsigned int result = base | 0x81;

    if (!record->occupied_0C)
        result = base | 1;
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
    if (proxy->handle != 0xFFFF)
        D_0024A578[proxy->pool].entries[proxy->handle].flags |= 0x10;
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

extern unsigned int D_0023A1B8;
extern void func_07C938(Object *, float, unsigned int);
extern void func_16E4D0(Object *);

int func_16DB28(Object *object)
{
    Settings *settings = object->settings;
    Proxy *proxy;
    Vec4 start, end;
    unsigned int flags;
    unsigned int i;

    func_07C938(object, 0.0f, 1);
    if (settings->optional)
        settings->optional += D_0021F414;
    if (!resolve_resource(&settings->required))
        return 0;

    object->model->entries[object->model_index].response = 0.75f;
    object->pose->update = func_16E4D0;
    settings->state = 0;

    /* Each retail iteration compares the same identifier. */
    for (i = 0; i < 4; i++) {
        if (object->model->entries[object->model_index].id == D_0023A1B8) {
            settings->variant = i;
            break;
        }
    }

    proxy = object->proxy;
    proxy->kind = 2;
    proxy->handle = 0xFFFF;
    proxy->owner = object;
    flags = proxy_flags(object->model, object->model_index, object->flags);
    if (func_081B70(&start, &end, object))
        register_proxy(proxy, &start, &end, flags, is_far(&start, &end));
    mark_proxy(proxy);
    return 1;
}
