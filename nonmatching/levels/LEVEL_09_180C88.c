/* USA LEVEL_09.REL at 0x180C88. pinned linked 1268/1264 bytes.
 * 198 differing words. First difference at +0xAC.
 * Use the paired piston initializer to test how the timer and collision bounds were kept live.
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
typedef struct Piston Piston;
typedef struct Proxy Proxy;
struct Proxy {
    Proxy *next;
    char pad04[0xB];
    unsigned char region;
    Piston *owner;
    Proxy *prev;
};
struct Piston {
    float transform[16];
    Model *model;
    unsigned char index;
    unsigned char mode;
    char pad46[0x12];
    Proxy *proxy;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};

extern Region D_00216E78[];
extern int func_07E810(Vec4 *lo, Vec4 *hi, Piston *owner);
extern void func_091CC8(Region *region, Proxy *proxy, Vec4 *lo, Vec4 *hi,
                       unsigned int flags);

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
    return mask | 0x2000;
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

static __inline__ float Travel(float t, float start, float end, float delta)
{
    float square;

    if (t <= 0.0001f)
        return start;
    if (t >= 0.999f)
        return end;
    square = t * t;
    return ((square * -2.0f) * t + square * 3.0f) * delta + start;
}

static __inline__ void RefreshProxy(Piston *object, Proxy *proxy)
{
    Vec4 lo, hi;
    unsigned int mask = ProxyFlags(object->model, object->index, object->flags);

    if (func_07E810(&lo, &hi, proxy->owner)) {
        int far = hi.x - lo.x > 8.0f || hi.z - lo.z > 8.0f;
        Unlink(proxy);
        proxy->region = far;
        func_091CC8(&D_00216E78[far], proxy, &lo, &hi, mask);
    } else {
        Unlink(proxy);
    }
}

void func_180C88(Piston *object)
{
    Proxy *proxy = object->proxy;
    float phase;

    if (object->mode == 0) {
        object->timer += 1.0f / 30.0f;
        if (object->timer >= 6.0f) {
            object->timer = 0.0f;
            object->mode = 1;
        }
    } else if (object->mode == 1) {
        phase = object->timer + 1.0f / 30.0f;
        object->timer = phase;
        if (phase > 1.0f) {
            object->timer = 0.0f;
            object->mode = 2;
            return;
        }
        object->transform[13] = Travel(phase, 3.0f, 1.234f, -1.766f);
        RefreshProxy(object, proxy);
    }

    if (object->mode == 2) {
        object->timer += 1.0f / 30.0f;
        if (object->timer >= 2.0f) {
            object->timer = 0.0f;
            object->mode = 3;
        }
    } else if (object->mode == 3) {
        phase = object->timer + 1.0f / 30.0f;
        object->timer = phase;
        if (phase > 1.0f) {
            object->timer = 0.0f;
            object->mode = 0;
            return;
        }
        object->transform[13] = Travel(phase, 1.234f, 3.0f, 1.766f);
        RefreshProxy(object, proxy);
    }
}
