/* USA LEVEL_01.REL:1CD158. Retained C reconstruction.
 * pinned, gnu-ee-trial, -quiet -O2 -G0.
 * 1256 of 1328 bytes, 320 differing words. First byte at +0x0.
 * Reopen when the retail stack slots for the two collider updates and the
 * extent helper's argument layout can be typed from an independent consumer.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct Crate Crate;

typedef struct {
    unsigned short index;
    unsigned char reserved02;
    unsigned char pool;
} ColliderHandle;

typedef struct {
    unsigned char reserved00[3];
    unsigned char slot;
    float transform[12];
} Collider;

typedef struct {
    unsigned char reserved00[4];
    Vec3 center;
    unsigned char reserved10[0xAC];
} Shape;

typedef struct {
    unsigned char state;
    unsigned char reserved[7];
} ColliderSlot;

typedef struct {
    unsigned char reserved00[8];
    Shape *shapes;
    ColliderSlot *slots;
} ColliderSet;

typedef struct {
    unsigned char reserved[0x68];
} Pool;

struct Crate {
    unsigned char reserved00[0x10];
    Vec3 vertical;
    unsigned char reserved1C[4];
    Vec3 forward;
    unsigned char reserved2C[4];
    Vec3 position;
    unsigned char reserved3C[8];
    unsigned char variant;
    unsigned char reserved45[7];
    Collider *collider;
    ColliderSet *colliders;
    unsigned char reserved54[4];
    ColliderHandle *handle;
    unsigned char reserved5C[4];
    union {
        float ground;
        Crate *crate;
    } support;
    unsigned int flags;
    Crate *above;
    unsigned char reserved6C[8];
    float velocity;
    unsigned char state;
};

extern Pool D_0022F6F8[];
extern Vec3 D_0022A3F8;
extern unsigned char D_0022A478[];
extern void func_1CCF50(Crate *);
extern int func_11C280(float *, const Vec3 *, float, float, const Vec3 *,
                       const unsigned char *, Crate *, const Vec3 *, const Vec3 *);
extern void func_125E78(float *, const Crate *, const Vec3 *);
extern void func_11B348(Vec3 *, const Vec3 *, const Crate *, const Vec3 *, const Vec3 *);
extern void func_095858(Pool *, unsigned int);
extern void func_095270(Pool *, ColliderHandle *, const Vec3 *, const Vec3 *, int);

static __inline__ int supports_crate(const Crate *crate)
{
    return (crate->flags & 0x2F) == 1 && (crate->state & 0x18) == 0;
}

static __inline__ void midpoint(Vec3 *out, const Crate *crate, float fraction)
{
    out->x = crate->position.x + crate->vertical.x * fraction;
    out->y = crate->position.y + crate->vertical.y * fraction;
    out->z = crate->position.z + crate->vertical.z * fraction;
}

static __inline__ void refresh_collider(Crate *crate)
{
    Collider *collider = crate->collider;
    ColliderSet *set = crate->colliders;
    ColliderHandle *handle;
    Vec3 extent, center, low, high;

    set->slots[collider->slot].state = 2;
    func_125E78(collider->transform, crate, &set->shapes[crate->variant].center);
    func_11B348(&extent, &D_0022A3F8, crate, &crate->vertical, &crate->forward);
    handle = crate->handle;
    midpoint(&center, crate, -0.5f);
    low.x = center.x - extent.x;
    low.y = center.y - extent.y;
    low.z = center.z - extent.z;
    high.x = center.x + extent.x;
    high.y = center.y + extent.y;
    high.z = center.z + extent.z;
    if (handle->index != 0xFFFF) {
        func_095858(&D_0022F6F8[handle->pool], handle->index);
        handle->index = 0xFFFF;
    }
    handle->pool = 0;
    func_095270(D_0022F6F8, handle, &low, &high, 0x181);
}

void func_1CD158(Crate *crate)
{
    Vec3 bottom, top;
    Crate *support, *lower, *upper;
    float movement, ground, penetration;
    float hit[4];

    movement = crate->velocity + -0x1.47ae16p-5f;
    crate->velocity = movement;
    crate->position.y += movement;
    midpoint(&bottom, crate, 0.5f);

    if ((crate->state & 4) && !supports_crate(crate->support.crate))
        func_1CCF50(crate);
    if (crate->state & 4) {
        support = crate->support.crate;
        midpoint(&top, support, 0.5f);
        if (!(unsigned char)func_11C280(hit, &bottom, 30.0f, 1.0f, &top, D_0022A478,
                                       support, &support->vertical, &support->forward)) {
            crate->state &= 0xF9;
        } else if (hit[0] <= 0.5f) {
            penetration = 0.5f - hit[0];
            crate->position.y += penetration;
            movement += penetration;
            support->above = crate;
            crate->state = (crate->state & 0xF9) | 1;
        }
    } else {
        ground = crate->support.ground;
        if (crate->position.y <= ground) {
            movement += ground - crate->position.y;
            crate->position.y = ground;
            crate->state &= 0xFD;
        }
    }

    if (crate->collider != 0)
        refresh_collider(crate);
    lower = crate;
    while ((upper = lower->above) != 0) {
        if (!supports_crate(upper)) {
            lower->above = 0;
            return;
        }
        upper->position.y += movement;
        if (crate->state & 2)
            upper->state |= 0x20;
        else
            upper->state &= 0xDF;
        if (upper->collider != 0)
            refresh_collider(upper);
        lower = upper;
    }
}
