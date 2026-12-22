/* RAC5 role
 * Symbol: func_180C88
 * Name: UpdatePiston
 * Kind: descriptive
 * Subsystem: Moby classes / Lvl09Piston
 * Confidence: high
 * Behavior: Per-frame update of a piston with four states. It waits 6
 *   seconds, moves from height 3.0 to 1.234 in one second along a cubic curve,
 *   waits 2 seconds, and moves up again. During both moves it recomputes its
 *   collision box and moves its record to the small or large region list; when
 *   no box is available it only removes the record.
 * Evidence: The class table names this slot Lvl09Piston::update. func_07E810
 *   fills the two box corners and func_091CC8 inserts the record in an entry
 *   of D_00216E78, as in the activation bodies. The timer advances by 1/30 per
 *   call; the mask 0x2000 passed with the box is not explained yet.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x180C88; one complete USA placement
 */

/* LEVEL_09.REL:0x180C88 */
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

static __inline__ void Unlink(Proxy *proxy)
{
    if (proxy->prev != 0) {
        proxy->prev->next = proxy->next;
        if (proxy->next != 0)
            proxy->next->prev = proxy->prev;
        proxy->prev = 0;
    }
}

static __inline__ float Blend(const float *from, const float *to, float t)
{
    if (t <= 0.0001f)
        return *from;
    if (t >= 0.999f)
        return *to;
    return *from + (t * t * -2.0f * t + t * t * 3.0f) * (*to - *from);
}

static __inline__ void Move(Piston *object, float from, float to)
{
    object->transform[13] = Blend(&from, &to, object->timer);
}

static __inline__ int IsFar(const Vec4 *lo, const Vec4 *hi)
{
    float dx = hi->x - lo->x;
    float dz = hi->z - lo->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Relink(Proxy *proxy, Vec4 *lo, Vec4 *hi, unsigned int region, unsigned int mask)
{
    Unlink(proxy);
    proxy->region = region;
    func_091CC8(&D_00216E78[region], proxy, lo, hi, mask);
}

static __inline__ void RefreshProxy(Piston *object, Proxy *proxy)
{
    ModelEntry *entry;
    unsigned int base;
    unsigned int plain;
    unsigned int flags;
    unsigned int mask;
    Vec4 lo;
    Vec4 hi;

    base = object->flags & 0x1420;
    entry = &object->model->entries[object->index];
    plain = base | 1;
    flags = base | 0x81;
    if (entry->shape[0] == 0)
        flags = plain;
    if (entry->shape[1] != 0)
        flags |= 0x100;
    if (entry->shape[2] != 0)
        flags |= 0x200;
    if (object->model->group == 1)
        flags |= 0x800;
    if ((object->flags >> 3) & 1)
        flags |= 0x400;
    mask = flags | 0x2000;
    if (func_07E810(&lo, &hi, proxy->owner)) {
        Relink(proxy, &lo, &hi, IsFar(&lo, &hi), mask);
    } else {
        Unlink(proxy);
    }
}

void func_180C88(Piston *object)
{
    Proxy *proxy;

    proxy = object->proxy;
    if (object->mode == 0) {
        object->timer += 1.0f / 30.0f;
        if (object->timer >= 6.0f) {
            object->timer = 0.0f;
            object->mode = 1;
        }
    } else if (object->mode == 1) {
        object->timer += 1.0f / 30.0f;
        if (object->timer > 1.0f) {
            object->timer = 0.0f;
            object->mode = 2;
            return;
        }
        Move(object, 3.0f, 1.234f);
        RefreshProxy(object, proxy);
    }

    if (object->mode == 2) {
        object->timer += 1.0f / 30.0f;
        if (object->timer >= 2.0f) {
            object->timer = 0.0f;
            object->mode = 3;
        }
    } else if (object->mode == 3) {
        object->timer += 1.0f / 30.0f;
        if (object->timer > 1.0f) {
            object->mode = 0;
            object->timer = 0.0f;
            return;
        }
        Move(object, 1.234f, 3.0f);
        RefreshProxy(object, proxy);
    }
}
