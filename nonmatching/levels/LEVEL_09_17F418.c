/* USA LEVEL_09.REL at 0x17F418. gnu-ee-trial linked 1636/1624 bytes.
 * 404 differing words. First difference +0x00.
 * Identify the shared basis data producer and compare timer reloads and clamp scheduling.
 */

typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;
typedef struct { char data[0x68]; } Region;
typedef struct {
    char pad00[0xC];
    void *shapes[3];
    char pad18[0x1C];
} ModelEntry;
typedef struct {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x37];
    unsigned char group;
} Model;
typedef struct Proxy Proxy;
struct Proxy {
    Proxy *next;
    char pad04[8];
    unsigned short query_flags;
    unsigned char kind;
    unsigned char region;
    void *owner;
    Proxy *prev;
};

static __inline__ unsigned int ProxyFlags(const Model *model, unsigned int index,
                                          unsigned int flags)
{
    const ModelEntry *entry = &model->entries[index];
    unsigned int mask = (flags & 0x1420) | 1;

    if (entry->shapes[0] != 0)
        mask |= 0x80;
    if (entry->shapes[1] != 0)
        mask |= 0x100;
    if (entry->shapes[2] != 0)
        mask |= 0x200;
    if (model->group == 1)
        mask |= 0x800;
    if (flags & 8)
        mask |= 0x400;
    return mask;
}

typedef struct { Vec3 xyz; float w; } Basis;
typedef struct { Basis right, up, forward, position; } Matrix;
typedef struct Object Object;
typedef struct Voice Voice;
typedef struct { Object *heart; } Params;
typedef struct {
    char pad00[0x20];
    float velocity;
    Proxy proxy;
    Voice *voice;
} State;
struct Object {
    Matrix transform;
    Model *model;
    unsigned char index, mode;
    char pad46[0xE];
    Params *params;
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};

extern Region D_00216E78[];
extern Matrix D_0037E298;
extern Vec3 D_0020C188;
extern float D_001F24B0[];
extern float sqrtf(float value);
extern void func_07D5B8(Voice *voice);
extern int func_01EBC0(Vec3 *point, Vec3 *adjusted, const Vec3 *start,
                      unsigned int include, unsigned int exclude, float radius);
extern int func_07E810(Vec4 *lo, Vec4 *hi, void *owner);
extern void func_091CC8(Region *region, Proxy *proxy, Vec4 *lo, Vec4 *hi,
                       unsigned int flags);

static __inline__ void Lerp(Vec3 *out, const Vec3 *a, const Vec3 *b, float t)
{
    out->x = a->x + (b->x - a->x) * t;
    out->y = a->y + (b->y - a->y) * t;
    out->z = a->z + (b->z - a->z) * t;
}

static __inline__ void LerpBasis(Object *object, const Object *heart)
{
    Lerp(&object->transform.forward.xyz, &D_0037E298.forward.xyz,
         &heart->transform.forward.xyz, object->timer);
    Lerp(&object->transform.right.xyz, &D_0037E298.right.xyz,
         &heart->transform.right.xyz, object->timer);
    Lerp(&object->transform.up.xyz, &D_0037E298.up.xyz,
         &heart->transform.up.xyz, object->timer);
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

void func_17F418(Object *object)
{
    Params *params = object->params;
    State *state = object->state;

    if (object->mode == 2) {
        Object *heart;
        object->timer += 1.0f / 15.0f;
        if (object->timer > 1.0f) {
            if (state->voice != 0) {
                func_07D5B8(state->voice);
                state->voice = 0;
            }
            object->mode = 4;
            object->timer = 1.0f;
            object->flags |= 0x10;
        }
        heart = params->heart;
        LerpBasis(object, heart);
        Lerp(&object->transform.position.xyz, &D_0037E298.position.xyz,
             &heart->transform.position.xyz, object->timer);
    }

    if (object->mode == 1) {
        object->timer += 1.0f / 15.0f;
        if (object->timer > 1.0f) {
            object->timer = 1.0f;
            object->mode = 5;
        }
        LerpBasis(object, params->heart);
    } else if (object->mode == 3) {
        Proxy *proxy = &state->proxy;
        Vec3 point, adjusted;
        Vec4 lo, hi;
        unsigned int mask;

        state->velocity += D_001F24B0[4];
        object->transform.position.xyz.y += state->velocity;
        proxy->query_flags |= 8;
        if (func_01EBC0(&point, &adjusted, &object->transform.position.xyz,
                        0x228, 0x200, D_001F24B0[1])) {
            float dx = D_0020C188.x - point.x;
            float dy = D_0020C188.y - point.y;
            float dz = D_0020C188.z - point.z;
            if (dx * dx + dy * dy + dz * dz < 98.00999450683594f) {
                object->transform.position.xyz.x = point.x;
                object->transform.position.xyz.z = point.z;
                object->transform.position.xyz.y = point.y;
            } else {
                Vec3 direction;
                float len2;
                direction.x = point.x - D_0020C188.x;
                direction.y = point.y - D_0020C188.y;
                direction.z = point.z - D_0020C188.z;
                len2 = direction.x * direction.x + direction.y * direction.y +
                       direction.z * direction.z;
                if (!(len2 < 2.384185791015625e-7f)) {
                    float inverse = 1.0f / sqrtf(len2);
                    direction.x *= inverse;
                    direction.y *= inverse;
                    direction.z *= inverse;
                }
                object->transform.position.xyz.x = D_0020C188.x + direction.x * 9.899999618530273f;
                object->transform.position.xyz.y = D_0020C188.y + direction.y * 9.899999618530273f;
                object->transform.position.xyz.z = D_0020C188.z + direction.z * 9.899999618530273f;
            }
            object->mode = 0;
        }
        proxy->query_flags &= ~8u;
        mask = ProxyFlags(object->model, object->index, object->flags);
        if (func_07E810(&lo, &hi, proxy->owner)) {
            unsigned int region = hi.x - lo.x > 8.0f || hi.z - lo.z > 8.0f;
            Unlink(proxy);
            proxy->region = region;
            func_091CC8(&D_00216E78[region], proxy, &lo, &hi, mask);
        } else {
            Unlink(proxy);
        }
    }
}
