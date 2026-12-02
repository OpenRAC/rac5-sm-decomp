/* USA LEVEL_16:0x13F180. Advance a class state and rebuild its collision proxy.
 *
 * Revisit the bounds update using the related accepted LEVEL_16_138C98
 * proxy code. Verify the target producer and extent-table bindings in each
 * applicable module before proposing a shared declaration.
 * The default link emits 740 of 720 bytes, with 184 differing words from +0x4.
 */
typedef struct Object Object;
typedef struct Proxy Proxy;

typedef struct Part {
    char pad0[0xC];
    int face;
    int edge;
    int vertex;
    char pad18[0x1C];
} Part;

typedef struct Class {
    char pad0[4];
    Part *parts;
    char pad8[0x37];
    unsigned char kind;
} Class;

struct Proxy {
    Proxy *next;
    char pad4[8];
    unsigned short flags;
    char padE;
    unsigned char pool;
    char pad10[4];
    Proxy **back;
};

typedef struct State {
    char pad0[4];
    Proxy proxy;
} State;

typedef struct Config {
    Object *target;
} Config;

struct Object {
    float right[4];
    float up[4];
    float back[4];
    float position[4];
    Class *class_info;
    unsigned char part_index;
    unsigned char mode;
    char pad46[0xE];
    Config *config;
    State *state;
    char pad5C[8];
    unsigned int flags;
};

typedef struct Pool {
    char pad0[0x60];
    struct Entry *entries;
    struct Node *nodes;
} Pool;

extern float D_001D9448[];
extern Pool D_001DE3F8[];
extern Object *func_183300(Object *object);
extern int func_013A98(const float *position, float *out_height, int check_flags,
                       int mask, int options, float height_offset);
extern void func_1839B0(Object *object, float *out);
extern void func_183AD0(Object *object);
extern void func_0FB950(float *extent, const float *volume, const float *right,
                       const float *up, const float *back);
extern void func_086158(Pool *pool, Proxy *proxy, float *lo, float *hi,
                       unsigned int flags);

static __inline__ void UpdateProxy(Object *object, Proxy *proxy)
{
    float half[4], center[4], lo[4], hi[4];
    unsigned int mask, flags;
    Class *class_info;
    Part *part;

    if (proxy->back) {
        *proxy->back = proxy->next;
        if (proxy->next)
            proxy->next->back = proxy->back;
        proxy->back = 0;
    }

    func_0FB950(half, D_001D9448, object->right, object->up, object->back);
    center[0] = object->position[0] + object->up[0] * -0.5f;
    center[1] = object->position[1] + object->up[1] * -0.5f;
    center[2] = object->position[2] + object->up[2] * -0.5f;
    lo[0] = center[0] - half[0];
    lo[1] = center[1] - half[1];
    lo[2] = center[2] - half[2];
    hi[0] = center[0] + half[0];
    hi[1] = center[1] + half[1];
    hi[2] = center[2] + half[2];

    class_info = object->class_info;
    part = &class_info->parts[object->part_index];
    flags = object->flags;
    mask = (flags & 0x1420) | 1;
    if (part->face)
        mask |= 0x80;
    if (part->edge)
        mask |= 0x100;
    if (part->vertex)
        mask |= 0x200;
    if (class_info->kind == 1)
        mask |= 0x800;
    if (flags & 8)
        mask |= 0x400;
    proxy->pool = 0;
    func_086158(D_001DE3F8, proxy, lo, hi, mask);
}

void func_13F180(Object *object)
{
    Config *config = object->config;
    State *state = object->state;
    Object *target = config->target;

    switch (object->mode) {
    case 0:
        config->target = func_183300(object);
        state->proxy.flags |= 8;
        if (config->target || func_013A98(object->position, 0, 1, 0x39, 0, 0.2f))
            object->mode = 1;
        else
            object->mode = 2;
        state->proxy.flags &= ~8;
        return;
    case 1:
        if (target && (target->flags & 6)) {
            config->target = 0;
            object->mode = 2;
        } else if (target && target->mode == 2) {
            object->mode = 2;
        }
        return;
    case 2:
        if (!target) {
            func_1839B0(object, 0);
        } else if (!(target->flags & 1)) {
            config->target = 0;
        } else if (target->mode == 3) {
            object->position[1] = target->position[1] + 1.0f;
        } else {
            object->mode = 1;
            object->position[1] = target->position[1] + 1.0f;
            func_183AD0(object);
        }
        UpdateProxy(object, &state->proxy);
        return;
    }
}
