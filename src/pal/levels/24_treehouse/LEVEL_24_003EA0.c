/* RAC5 role
 * Symbol: func_003EA0
 * Name: StepYawAroundFocus
 * Kind: descriptive
 * Subsystem: Camera / Follow
 * Confidence: medium
 * Behavior: Turns the active camera around its target by at most 0.244
 *   radians a frame. It expresses the focus point in the camera axes, compares
 *   it with the eye position on the ground plane and, when the eye is outside
 *   the reach circle, allows a range of angles around the focus direction and
 *   only turns when the yaw lies outside it. Inside the circle it turns
 *   straight to the focus direction. The step is scaled down when the focus is
 *   nearer than the reach.
 * Evidence: Field offsets agree with the camera step function that follows
 *   it in the module. func_001890 is the conversion of two angles into a
 *   planar offset and func_0011E0 returns a stored angle of another record.
 *   Flag bits 5 and 18 gate the update; their names are not known.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x003ED0
 */

/* LEVEL_24.REL:0x003ED0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    char pad_00[0x40];
    unsigned long flags_40;
    char pad_48[0xC];
    Vec3 forward_54;
    Vec3 up_60;
    Vec3 side_6C;
    float radius_78;
    char pad_7C[0x10];
    float height_8C;
    char pad_90[0x10];
    float yaw_A0;
    char pad_A4[0x10];
    float pitch_B4;
    char pad_B8[0x14];
    float blended_CC;
    float distance_D0;
    char pad_D4[0x98];
    Vec3 target_16C;
    char pad_178[0xD8];
    Vec3 focus_250;
    float reach_25C;
    float margin_260;
    char pad_264[0xF0];
    float yawTotal_354;
} Camera;

typedef struct {
    Camera *active;
} CameraSlot;

extern CameraSlot D_001BFED4;

extern float sqrtf(float x);
extern float atan2f(float y, float x);
extern float asinf(float x);
extern float func_0011E0(void);
extern void func_001890(Vec2 *out, float yaw, float pitch, float radius, float height);

static __inline__ unsigned char GetFlag(unsigned long flags, int bit)
{
    return (unsigned char)(flags >> bit) & 1;
}

static __inline__ void AddScaled(Vec3 *d, Vec3 *a, Vec3 *b, float s)
{
    d->x = a->x + b->x * s;
    d->y = a->y + b->y * s;
    d->z = a->z + b->z * s;
}

static __inline__ void Subtract(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Unwind(float a)
{
    if (a > 3.1415927f)
        a -= 6.2831855f;
    else if (a < -3.1415927f)
        a += 6.2831855f;
    return a;
}

static __inline__ const float *ClampRef(const float *value, const float *low, const float *high)
{
    return *value < *low ? low : *high < *value ? high : value;
}

static __inline__ float Clamp(float value, float low, float high)
{
    return *ClampRef(&value, &low, &high);
}

static __inline__ float Ratio(float distance, float blended)
{
    return blended / distance;
}

void func_003EA0(void)
{
    Vec3 base;
    Vec2 eye;
    Vec3 delta;
    float reach;
    float reachSq;
    float ratio;
    float ahead;
    float aside;
    float distanceSq;
    float yaw;
    float angle;
    float goal;
    float half;
    float limit;
    float low;
    float high;
    float fromLow;
    float toHigh;
    float turn;
    float lengthSq;
    float length;

    if (!GetFlag(D_001BFED4.active->flags_40, 18)) {
        D_001BFED4.active->flags_40 &= ~0x20L;
    }
    if (GetFlag(D_001BFED4.active->flags_40, 5)) {
        return;
    }
    if (!GetFlag(D_001BFED4.active->flags_40, 18)) {
        return;
    }
    reach = D_001BFED4.active->reach_25C;
    reachSq = reach * reach;
    AddScaled(&base, &D_001BFED4.active->target_16C, &D_001BFED4.active->up_60, 0.3f);
    ratio = Ratio(D_001BFED4.active->distance_D0, D_001BFED4.active->blended_CC);
    func_001890(&eye, D_001BFED4.active->yaw_A0, D_001BFED4.active->pitch_B4, D_001BFED4.active->radius_78 * ratio, (D_001BFED4.active->height_8C - 0.3f) * ratio);
    Subtract(&delta, &D_001BFED4.active->focus_250, &base);
    ahead = Dot(&delta, &D_001BFED4.active->forward_54);
    aside = Dot(&delta, &D_001BFED4.active->side_6C);
    distanceSq = (eye.x - ahead) * (eye.x - ahead) + (eye.y - aside) * (eye.y - aside);
    if (distanceSq <= 1e-04f) {
        return;
    }
    yaw = D_001BFED4.active->yaw_A0 - 3.1415927f;
    angle = atan2f(aside, ahead);
    if (distanceSq > reachSq) {
        length = sqrtf(distanceSq);
        half = asinf(reach / length);
        limit = Clamp(func_0011E0() + D_001BFED4.active->margin_260, 0.0f, 3.1415927f);
        if (!(limit < half)) {
            limit -= half;
            low = angle - limit;
            high = angle + limit;
            fromLow = Unwind(yaw - low);
            toHigh = Unwind(high - yaw);
            if (fromLow < 0.0f) {
                goal = low;
            } else if (toHigh < 0.0f) {
                goal = high;
            } else {
                return;
            }
        } else {
            goal = angle;
        }
    } else {
        goal = angle;
    }
    turn = Unwind(goal - yaw) * 0.6f;
    if (turn < -(0.24434613f * STEP)) {
        turn = -(0.24434613f * STEP);
    } else if (turn > (0.24434613f * STEP)) {
        turn = (0.24434613f * STEP);
    }
    lengthSq = ahead * ahead + aside * aside;
    if (lengthSq < reachSq && reach >= 0.0101f) {
        turn *= (sqrtf(lengthSq) - 0.01f) / (reach - 0.01f);
    }
    D_001BFED4.active->yaw_A0 += turn;
    D_001BFED4.active->yawTotal_354 += turn;
}
