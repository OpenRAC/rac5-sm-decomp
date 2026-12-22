/* RAC5 role
 * Symbol: func_037130
 * Name: UpdateActorViewTarget
 * Kind: inferred
 * Subsystem: Camera / Actor follow
 * Confidence: medium
 * Behavior: Runs the per-frame actor step, then hands over to the override
 *   object when one is set. Otherwise it computes a target point from the
 *   actor position plus a scaled offset of its resource and passes the target,
 *   two look values, option bits and a distance factor to the shared view
 *   state, with special cases for several actor states. It finally resets the
 *   offset scale of the actor to 0.8.
 * Evidence: func_002D28, func_002F38, func_003088, func_002F88, func_002FA0,
 *   func_003120, func_002EF8 and func_003718 are setters of one shared state
 *   object. That this object is the camera and the meaning of the state
 *   numbers are inferred, not established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x037130; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x037130 */
typedef unsigned char u8;
typedef unsigned long long u64;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern void *memset(void *dst, int value, unsigned int size);
extern void func_032060(void *object);
extern void func_002F38(void *object);
extern int func_0324C8(void *object);
extern void func_003088(void *position, int value);
extern void func_002D28(float value, const Vec3 *position, int mode);
extern void func_002F88(float first, float second);
extern void func_002FA0(int first, int second, int third);
extern void func_003120(u64 value);
extern void func_002EF8(void *object);
extern void func_003718(float value);
extern void func_041850(void *object);
extern u8 D_00104A34;

static __inline__ void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

void func_037130(void *object)
{
    char *self = object;
    char *resource;
    Vec3 position;
    Vec3 alternate;
    float first;
    float second;
    short mode;
    short state;
    u64 flags;

    func_032060(object);
    if (*(void **)(self + 0xDD4)) {
        void **callback = *(void ***)(self + 0xDD4);
        ((void (*)(void *))callback[2])(object);
        return;
    }

    if (!*(char **)(self + 0x59C))
        return;

    memset(&position, 0, sizeof position);
    first = *(float *)(self + 0xDC);
    second = *(float *)(self + 0xE0);
    mode = *(short *)(self + 0x100);
    if (mode != 2) {
        first = 0.0f;
        second = 0.0f;
    }

    flags = *(u64 *)(self + 0x960);
    if (flags & 0x1000000000ULL) {
        if (flags & 0x40000000000ULL)
            func_041850(object);
        return;
    }

    if (mode == 0x29)
        return;

    resource = *(char **)(self + 0x59C);
    AddScaled(&position, (Vec3 *)(self + 0x30), (Vec3 *)(resource + 0x10),
              *(float *)(self + 0xFB0));
    func_002F38(self + 0x20);
    if (func_0324C8(object))
        func_003088(*(char **)(self + 0x59C) + 0x10, 0);

    state = *(short *)(self + 0x100);
    if (state == 0x1B) {
        alternate.x = position.x;
        alternate.z = position.z;
        alternate.y = *(float *)(self + 0x2E0) + 0.1f;
        func_002D28(0.0f, &alternate, 0);
    } else if (state != 0x37 && state != 0xD) {
        func_002D28(0.0f, &position, 0);
    }

    if (((int)(*(u64 *)(self + 0x960) >> 52) & 1) &&
        *(short *)(self + 0x100) != 0x1A) {
        int value = 1;
        if (*(short *)(self + 0x100) == 0x37 && D_00104A34)
            value = 0;
        func_002FA0(value, 1, 0);
        func_003120(1);
    } else {
        func_002F88(first, second);
    }

    func_002EF8(self + 0xFB4);
    func_003718(1.0f - *(float *)(self + 0xFC0));
    if (*(u64 *)(self + 0x960) & 0x40000000000ULL)
        func_041850(object);
    *(float *)(self + 0xFB0) = 0.8f;
}
