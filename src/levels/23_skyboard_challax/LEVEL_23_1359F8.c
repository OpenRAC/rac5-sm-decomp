/* RAC5 role
 * Symbol: func_1359F8
 * Name: SteerCameraToAnchors
 * Kind: descriptive
 * Subsystem: Skyboard / Scripted camera
 * Confidence: medium
 * Behavior: Computes the weighted centre of the enabled anchor points and
 *   stops when their total weight is not positive. It takes the direction from
 *   the stored eye point to that centre, turns it into a yaw and a pitch in
 *   the view returned by func_003460, and passes them to the camera channel of
 *   the setup with a rate that grows to full strength over 90 time units.
 *   Three further channel values are applied with the same rate when their
 *   switches are set.
 * Evidence: func_003460 returns the camera matrix, atan2f and sqrtf give the
 *   two angles, and func_003758, func_003848, func_003728, func_0036F8 and
 *   func_003898 each forward one value to a camera channel. Which value each
 *   of the last three stands for is not established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x1359F8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x1359F8 */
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

extern char D_002025C0[];
extern Vec3 D_001EAFD8;
extern Object D_001EAF40;

extern float atan2f(float y, float x);
extern float sqrtf(float x);
extern void func_0352A0(void *obj);
extern Object *func_0011D8(void);
extern Mat3 *func_003460(void);
extern void func_003758(int a, float x, float y, int b);
extern void func_003848(float x, int first, float y, int second);
extern void func_003728(int first, int second, float x, float y);
extern void func_0036F8(int first, int second, float x, float y);
extern void func_003898(void *first, void *second, float x, float y);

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

void func_1359F8(Owner *o)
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

    func_0352A0(D_002025C0);
    Copy3(&blend->centre, &D_001EAFD8);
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
    object = func_0011D8() ? func_0011D8() : &D_001EAF40;
    if (object != 0)
        Sub3(&dir, &blend->centre, &blend->eye);
    else
        Sub3(&dir, &blend->centre, &object->pos);
    rate = blend->time / 90.0f;
    if (1.0f < rate)
        rate = 1.0f;
    view = func_003460();
    ahead = -Dot3(&dir, &view->r[0]);
    side = -Dot3(&dir, &view->r[2]);
    if (setup->useYaw) {
        blend->yaw = atan2f(side, ahead);
        func_003758(setup->channel, blend->yaw, rate * 0.1f, 1);
    }
    if (setup->usePitch) {
        flat = sqrtf(ahead * ahead + side * side);
        up = Dot3(&dir, &view->r[1]);
        if (up != 0.0f) {
            blend->pitch = atan2f(up, flat);
            func_003848(blend->pitch, setup->channel, rate * 0.1f, 1);
        }
    }
    if (setup->use2C)
        func_003728(setup->channel + 1, 0, setup->value2C, rate * 0.1f);
    if (setup->use28)
        func_0036F8(setup->channel + 1, 0, setup->value28, rate * 0.1f);
    if (setup->use30)
        func_003898((void *)(setup->channel + 1), 0, setup->value30, rate * 0.1f);
}
