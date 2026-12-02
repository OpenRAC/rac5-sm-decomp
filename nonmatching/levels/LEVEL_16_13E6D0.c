/*
 * CrateMod and CrateUpgrade share this support and proxy update callback in
 * the USA multiplayer modules. The addresses below are for LEVEL_16.
 * Pinned GNU EE links 696 bytes against a 700-byte retail body. The first
 * differing word is at +0x8C, where the branch reaches a shifted epilogue.
 * Retry after recovering the support-height transition and the scheduling
 * of the box coordinates and proxy flags.
 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Crate Crate;

typedef struct {
    Crate *support;
} Motion;

typedef struct Proxy {
    struct Proxy *next;
    char pad_04[8];
    unsigned short flags;
    unsigned char kind;
    unsigned char far;
    char pad_10[4];
    struct Proxy *prev;
} Proxy;

typedef struct {
    char pad_00[0x0C];
    int flag_0C;
    int flag_10;
    int flag_14;
    char pad_18[0x1C];
} ModelEntry;

typedef struct {
    char pad_00[4];
    ModelEntry *entries;
    char pad_08[0x37];
    unsigned char selector;
} Model;

typedef struct {
    char pad_00[0x68];
} Pool;

struct Crate {
    Vec4 axis_x;
    Vec4 axis_y;
    Vec4 axis_z;
    Vec4 position;
    Model *model;
    unsigned char model_index;
    unsigned char state;
    char pad_46[0x0E];
    Motion *motion;
    Proxy *proxy;
    char pad_5C[8];
    unsigned int flags;
};

extern Crate *func_183300(Crate *crate);
extern int func_013A98(const Vec4 *position, float *height, int reject, int mask,
                       int option, float tolerance);
extern void func_1839B0(Crate *crate, float *distance);
extern void func_183AD0(Crate *crate);
extern void func_0FB950(Vec4 *result, const Vec4 *size, const Vec4 *axis_x,
                       const Vec4 *axis_y, const Vec4 *axis_z);
extern int func_086158(Pool *pool, Proxy *proxy, Vec4 *lower, Vec4 *upper,
                       unsigned int flags);
extern const Vec4 D_001D9448;
extern Pool D_001DE3F8[];

static __inline__ void unlinkProxy(Proxy *proxy)
{
    if (proxy->prev != 0) {
        proxy->prev->next = proxy->next;
        if (proxy->next != 0) {
            proxy->next->prev = proxy->prev;
        }
        proxy->prev = 0;
    }
}

static __inline__ void updateProxy(Crate *crate, Proxy *proxy)
{
    Vec4 lower;
    Vec4 upper;
    Vec4 extent;
    Vec4 center;
    const Vec4 *axis_y = &crate->axis_y;
    ModelEntry *entry;
    unsigned int flags;
    unsigned int base;

    func_0FB950(&extent, &D_001D9448, &crate->axis_x, axis_y, &crate->axis_z);
    center.x = crate->position.x + axis_y->x * -0.5f;
    center.y = crate->position.y + axis_y->y * -0.5f;
    center.z = crate->position.z + axis_y->z * -0.5f;
    upper.x = center.x + extent.x;
    lower.x = center.x - extent.x;
    upper.y = center.y + extent.y;
    lower.y = center.y - extent.y;
    upper.z = center.z + extent.z;
    lower.z = center.z - extent.z;

    entry = &crate->model->entries[crate->model_index];
    base = crate->flags & 0x1420;
    flags = base | 0x81;
    if (entry->flag_0C == 0)
        flags = base | 1;
    if (entry->flag_10 != 0)
        flags |= 0x100;
    if (entry->flag_14 != 0)
        flags |= 0x200;
    if (crate->model->selector == 1)
        flags |= 0x800;
    if ((crate->flags >> 3) & 1)
        flags |= 0x400;
    proxy->far = 0;
    func_086158(D_001DE3F8, proxy, &lower, &upper, flags);
}

void func_13E6D0(Crate *crate)
{
    Motion *motion = crate->motion;
    unsigned char state = crate->state;
    Proxy *proxy = crate->proxy;
    Crate *support = motion->support;

    if (state == 0) {
        motion->support = func_183300(crate);
        proxy->flags |= 8;
        if (motion->support != 0 ||
            func_013A98(&crate->position, 0, 1, 0x39, 0, 0.2f))
            crate->state = 1;
        else
            crate->state = 3;
        proxy->flags &= ~8;
        return;
    }

    if (state == 1) {
        if (support != 0) {
            if (support->flags & 6) {
                motion->support = 0;
                crate->state = 3;
            } else if (support->state == 3) {
                crate->state = 3;
            }
        }
        return;
    }

    if (state != 3)
        return;

    if (support == 0) {
        func_1839B0(crate, 0);
    } else if (!(support->flags & 1)) {
        motion->support = 0;
    } else {
        float support_height = support->position.y;

        if (support->state == 3) {
            crate->position.y = support_height + 1.0f;
        } else {
            crate->state = 1;
            crate->position.y = support_height + 1.0f;
            func_183AD0(crate);
        }
    }

    unlinkProxy(proxy);
    updateProxy(crate, proxy);
}
