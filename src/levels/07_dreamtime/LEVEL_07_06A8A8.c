/* RAC5 role
 * Symbol: func_06A8A8
 * Name: UpdateAimCameraBlend
 * Kind: descriptive
 * Subsystem: Shared / Third person aiming
 * Confidence: medium
 * Behavior: Drives the three states of the aiming view of an actor. In state
 *   1 it scales two zoom factors with the blend time, eases the camera offset,
 *   angle and tilt from their starting values to the aiming values, moves the
 *   body pose during the first two thirds and switches the aim marker off for
 *   that time. In state 2 it holds the aiming offset and pose and lets
 *   func_069EC0 apply the stick. In state 3 it eases the pose, angle and
 *   offset for leaving the aim. States 1 and 3 advance the blend time.
 * Evidence: func_069EC0 turns stick input into two look angles and
 *   func_06A588 toggles flags on the same actor. The easing is the usual
 *   quadratic in and out curve. That the state belongs to aiming is inferred
 *   from these two callees.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x06A8A8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x06A8A8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad0000[0xE64];
    Vec3 forward;
    char pad0E70[0xC];
    int aimState;
    char pad0E80[0x6C];
    Vec3 offset;
    char pad0EF8[4];
    float tilt;
    char pad0F00[0x10];
    unsigned long flag0 : 1;
    unsigned long posed : 1;
    unsigned long flags2 : 30;
    Vec3 aimOffset;
    Vec3 baseOffset;
    char pad0F2C[8];
    float startAngle;
    float endAngle;
    float angle;
    char pad0F40[4];
    float time;
    float step;
    char pad0F4C[4];
    float weight;
    char pad0F54[8];
    float zoomX;
    float zoomY;
    Vec3 pose;
    Vec3 basePose;
} Actor;

typedef struct {
    float value;
} Setting;

extern Setting D_00222B48;
extern Setting D_00222B4C;

extern void func_069EC0(Actor *a);
extern void func_06A588(Actor *a, int on);

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ float Square(float v)
{
    return v * v;
}

static __inline__ float EaseIn(float t)
{
    return (t + t) * t;
}

static __inline__ float EaseInOut(float t)
{
    if (t < 0.5f)
        return EaseIn(t);
    t = 1.0f - EaseIn(1.0f - t);
    return t;
}

static __inline__ void Copy3(Vec3 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Blend3(Vec3 *out, Vec3 *a, float wa, Vec3 *b, float wb)
{
    out->x = a->x * wa + b->x * wb;
    out->y = a->y * wa + b->y * wb;
    out->z = a->z * wa + b->z * wb;
}

static __inline__ void AddScaled3(Vec3 *out, Vec3 *a, Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ void SubScaled3(Vec3 *out, Vec3 *v, float k)
{
    out->x = out->x - v->x * k;
    out->y = out->y - v->y * k;
    out->z = out->z - v->z * k;
}

static __inline__ void SetPose(Actor *a, float k)
{
    a->pose.x = a->basePose.x + k * -0.25f;
    a->pose.y = a->basePose.y + k * -0.5f;
    a->pose.z = a->basePose.z + k * 0.0f;
}

void func_06A8A8(Actor *a)
{
    Vec3 far;
    float t;
    float in;
    float out;
    float push;
    float late;
    float ease;

    switch (a->aimState) {
    case 1:
        a->zoomX = Lerp(1.0f, D_00222B4C.value, a->time);
        t = a->time;
        a->zoomY = Lerp(0.8f, D_00222B48.value, t);
        if (t < 0.5f) {
            in = EaseIn(t);
        } else {
            t = 1.0f - EaseIn(1.0f - t);
            in = t;
        }
        out = 1.0f - in;
        a->angle = Lerp(a->endAngle, a->startAngle, in);
        push = Lerp(0.0f, 1.0f, Square(Square(out)));
        AddScaled3(&far, &a->baseOffset, &a->forward, 1.0f);
        Blend3(&a->offset, &far, out, &a->aimOffset, in);
        a->tilt = out * -0.5f;
        SubScaled3(&a->offset, &a->forward, push);
        if (a->time <= 0.6666666f) {
            late = a->time * 1.5000001f;
            SetPose(a, EaseInOut(late));
            a->weight = 1.0f - late;
            a->posed = 1;
        }
        if (a->time <= 0.6666667f)
            func_06A588(a, 0);
        a->time += a->step;
        break;
    case 2:
        Copy3(&a->offset, &a->baseOffset);
        func_069EC0(a);
        Copy3(&a->pose, &a->basePose);
        break;
    case 3:
        ease = EaseInOut(a->time);
        SetPose(a, ease);
        a->angle = a->startAngle * (1.0f - ease);
        a->weight = 1.0f - a->time;
        AddScaled3(&a->offset, &a->baseOffset, &a->forward, ease * 0.5f);
        a->time += a->step;
        break;
    }
}
