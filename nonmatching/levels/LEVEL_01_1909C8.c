/* USA LEVEL_01.REL:0x1909C8. 836 of 848 bytes, 194 differing words from +0x24 with
 * gnu-ee-trial-divpad-blockmove.
 * Confirm the registration data role and recover the path endpoint load order.
 */
typedef struct { float x, y, z, w; } Vec4;
typedef struct Elevator Elevator;
typedef struct {
    char reserved[4];
    Vec4 *stops;
    char reserved_08[0xC];
    unsigned short count;
} Path;
typedef struct {
    Path *path;
    float travel_time;
    float progress, step;
    char reserved_10[4];
    float fallback;
    char reserved_18[8];
    float value;
    unsigned char check_global;
    unsigned char reserved_25, disabled, reserved_27;
    unsigned char check_disabled, use_fallback;
} Config;
typedef struct {
    char reserved[0xC];
    unsigned int solid, query, interaction;
    char reserved_18[8];
    unsigned int key;
    char reserved_24[0x34 - 0x24];
} ModelEntry;
typedef struct {
    char reserved[4];
    ModelEntry *entries;
    char reserved_08[0x3F - 8];
    unsigned char flags;
} Model;
typedef struct Proxy Proxy;
typedef struct Resource Resource;
struct Proxy {
    Proxy *next;
    char reserved[0xE - 4];
    unsigned char kind, far;
    Elevator *owner;
    Proxy **prev;
    float elapsed;
    Resource *resource;
    unsigned char active;
};
typedef struct { char reserved[0x68]; } Pool;
typedef struct {
    unsigned int key;
    void *value;
} ResourceEntry;
typedef struct { unsigned int key, index; } ResourceSelection;
typedef struct { float m[16]; } Matrix4;

struct Elevator {
    char reserved[0x30];
    Vec4 pos;
    Model *model;
    unsigned char index, state, direction;
    char reserved_47[0x54 - 0x47];
    Config *config;
    Proxy *proxy;
    char reserved_5c[8];
    unsigned int flags;
    char reserved_68[0x76 - 0x68];
    unsigned char color_lo, color_hi;
};

extern ResourceEntry D_00208738[4];
extern ResourceSelection D_002241D8[5];
extern Pool D_0022F6F8[2];
extern int func_027408(int index, unsigned char mask);
extern int func_018F38(Matrix4 *, Matrix4 *, unsigned short *, unsigned char *);
extern int func_081D90(Vec4 *, Vec4 *, Elevator *);
extern void func_095570(Pool *, Proxy *, Vec4 *, Vec4 *, unsigned int);

static __inline__ void CopyPosition(Vec4 *dst, const Vec4 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

int func_1909C8(Elevator *object)
{
    Config *config = object->config;
    Proxy *proxy = object->proxy;
    ModelEntry *entry;
    unsigned char global_value;
    unsigned int i, flags;
    Vec4 lo, hi;

    if (config->path == 0 || config->path->count != 2)
        return 0;
    if (config->check_disabled && config->disabled)
        return 0;

    config->progress = 0.0f;
    config->step = (1.0f / config->travel_time) * 0.03333333507180214f;
    if (object->state != 2)
        CopyPosition(&object->pos, &config->path->stops[0]);

    if (object->model->entries[object->index].key == 0x2A6C81F8U &&
        config->check_global && func_027408(0x1A, 0xFF) &&
        func_018F38(0, 0, 0, &global_value) && global_value) {
        CopyPosition(&object->pos, &config->path->stops[1]);
        object->state = 2;
    }

    proxy->resource = 0;
    for (i = 0; i < 5; i++) {
        if (D_002241D8[i].key == object->model->entries[object->index].key) {
            proxy->resource = (Resource *)&D_00208738[D_002241D8[i].index];
            break;
        }
    }
    object->color_hi = 0x32;
    object->flags |= 0x1000;
    object->color_lo = 0x3C;
    object->direction = 1;
    proxy->kind = 2;
    proxy->owner = object;
    proxy->prev = 0;
    proxy->next = 0;

    entry = &object->model->entries[object->index];
    flags = (object->flags & 0x1420) | 1;
    if (entry->solid)
        flags |= 0x80;
    if (entry->query)
        flags |= 0x100;
    if (entry->interaction)
        flags |= 0x200;
    if (object->model->flags == 1)
        flags |= 0x800;
    if ((object->flags >> 3) & 1)
        flags |= 0x400;

    if (func_081D90(&lo, &hi, object)) {
        int far = hi.x - lo.x > 8.0f || hi.z - lo.z > 8.0f;

        proxy->far = far;
        func_095570(&D_0022F6F8[far], proxy, &lo, &hi, flags | 0x2000);
    }
    proxy->active = 0;
    proxy->elapsed = 0.0f;
    if (__builtin_fabsf(config->value) <= 0.00001f && config->use_fallback)
        config->value = config->fallback;
    return 1;
}
