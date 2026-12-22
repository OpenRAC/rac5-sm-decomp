/* RAC5 role
 * Symbol: func_10EED8
 * Name: SteerCameraToAnchors
 * Kind: descriptive
 * Subsystem: Skyboard / Scripted camera
 * Confidence: medium
 * Behavior: Computes the weighted centre of the enabled anchor points and
 *   stops when their total weight is not positive. It takes the direction from
 *   the stored eye point to that centre, turns it into a yaw and a pitch in
 *   the view returned by func_0031D0, and passes them to the camera channel of
 *   the setup with a rate that grows to full strength over 90 time units.
 *   Three further channel values are applied with the same rate when their
 *   switches are set.
 * Evidence: func_0031D0 returns the camera matrix, atan2f and sqrtf give the
 *   two angles, and func_0034C8, func_0035B8, func_003498, func_003468 and
 *   func_003608 each forward one value to a camera channel. Which value each
 *   of the last three stands for is not established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x10EED8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x10EED8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 r[3];
} Mat3;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
} Object;

typedef struct {
    Vec3 anchor[6];
    Vec3 centre;
    Vec3 eye;
    float weight[6];
    float yaw;
    float pitch;
    float time;
    unsigned char on[6];
} Blend;

typedef struct {
    char pad00[0x28];
    float value28;
    float value2C;
    float value30;
    unsigned char channel;
    unsigned char useYaw;
    unsigned char usePitch;
    unsigned char use28;
    unsigned char use2C;
    unsigned char use30;
} Setup;

typedef struct {
    char pad00[0x54];
    Setup *setup;
    Blend *blend;
} Owner;

extern char D_00186D40[];
extern Vec3 D_001752D8;
extern Object D_00175240;

extern float atan2f(float y, float x);
extern float sqrtf(float x);
extern void func_0319C0(void *obj);
extern Object *func_000F48(void);
extern Mat3 *func_0031D0(void);
extern void func_0034C8(int a, float x, float y, int b);
extern void func_0035B8(float x, int first, float y, int second);
extern void func_003498(int first, int second, float x, float y);
extern void func_003468(int first, int second, float x, float y);
extern void func_003608(void *first, void *second, float x, float y);

static __inline__ void Copy3(Vec3 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void AddScaled3(Vec3 *out, Vec3 *v, float k)
{
    out->x = out->x + v->x * k;
    out->y = out->y + v->y * k;
    out->z = out->z + v->z * k;
}

static __inline__ void Scale3(Vec3 *v, float k)
{
    v->x = v->x * k;
    v->y = v->y * k;
    v->z = v->z * k;
}

static __inline__ void Sub3(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot3(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void func_10EED8(Owner *o)
{
    Blend *blend = o->blend;
    Setup *setup = o->setup;
    Object *object;
    Mat3 *view;
    Vec3 dir;
    float sum;
    float rate;
    float ahead;
    float side;
    float flat;
    float up;
    unsigned char i;

    func_0319C0(D_00186D40);
    Copy3(&blend->centre, &D_001752D8);
    sum = 0.0f;
    for (i = 0; i < 6; i++) {
        if (blend->on[i]) {
            AddScaled3(&blend->centre, &blend->anchor[i], blend->weight[i]);
            sum += blend->weight[i];
        }
    }
    if (sum <= 0.0f)
        return;
    Scale3(&blend->centre, 1.0f / sum);
    object = func_000F48() ? func_000F48() : &D_00175240;
    if (object != 0)
        Sub3(&dir, &blend->centre, &blend->eye);
    else
        Sub3(&dir, &blend->centre, &object->pos);
    rate = blend->time / 90.0f;
    if (1.0f < rate)
        rate = 1.0f;
    view = func_0031D0();
    ahead = -Dot3(&dir, &view->r[0]);
    side = -Dot3(&dir, &view->r[2]);
    if (setup->useYaw) {
        blend->yaw = atan2f(side, ahead);
        func_0034C8(setup->channel, blend->yaw, rate * 0.1f, 1);
    }
    if (setup->usePitch) {
        flat = sqrtf(ahead * ahead + side * side);
        up = Dot3(&dir, &view->r[1]);
        if (up != 0.0f) {
            blend->pitch = atan2f(up, flat);
            func_0035B8(blend->pitch, setup->channel, rate * 0.1f, 1);
        }
    }
    if (setup->use2C)
        func_003498(setup->channel + 1, 0, setup->value2C, rate * 0.1f);
    if (setup->use28)
        func_003468(setup->channel + 1, 0, setup->value28, rate * 0.1f);
    if (setup->use30)
        func_003608((void *)(setup->channel + 1), 0, setup->value30, rate * 0.1f);
}
