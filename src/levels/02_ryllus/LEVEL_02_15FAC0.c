/* RAC5 role
 * Symbol: func_15FAC0
 * Name: RestoreFlingerScale
 * Kind: inferred
 * Subsystem: Enemies / Bot flinger
 * Confidence: medium
 * Behavior: Brings three values of a bot flinger back to one with damped
 *   springs, one for each axis, as long as a flag is set. The number of spring
 *   steps follows the frame time and is two at most, and the speed of each
 *   spring is limited. When the first value is within 0.01 of one, all three
 *   are set to one and the flag is cleared.
 * Evidence: No direct call exists: LEVEL_02:0x15D660 (BotFlinger::activate)
 *   stores this function in the second handler slot of the actor. D_00233088
 *   holds the stiffness, the damping and the limit, and D_00203F1C the frame
 *   time. That the three values are a scale is inferred from their rest value
 *   of one.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x15FAC0; one complete USA placement
 */

/* LEVEL_02.REL:0x15FAC0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float stiffness;
    float damping;
    float limit;
} SpringSetting;

typedef struct {
    float step;
} FrameTime;

typedef struct {
    char pad_00[0x60];
    Vec3 scale_60;
    char pad_6C[0x28];
    Vec3 scaleSpeed_94;
    char pad_A0[0x23];
    unsigned char stretched_C3;
} Setup;

typedef struct {
    char pad_00[0x54];
    Setup *setup_54;
} Object;

extern FrameTime D_00203F1C;
extern SpringSetting D_00233088;

static __inline__ const int *MinInt(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static __inline__ int CountSteps(void)
{
    int frames = (int)(D_00203F1C.step * 59.998802f);
    int most = 2;

    return *MinInt(&frames, &most);
}

static __inline__ void Spring(const SpringSetting *setting, float *value, float target, float *speed)
{
    int count = CountSteps();
    float stiffness = setting->stiffness;
    float damping = setting->damping;
    float limit = setting->limit;
    int i;

    for (i = 0; i < count; i++) {
        float next = (target - *value) * stiffness - *speed * damping;

        *speed = next;
        if (next > limit) {
            *speed = limit;
        } else if (next < -limit) {
            *speed = -limit;
        }
        *value += *speed;
    }
}

static __inline__ void SpringVector(const SpringSetting *setting, Vec3 *value, Vec3 *speed, const Vec3 *target)
{
    Spring(setting, &value->x, target->x, &speed->x);
    Spring(setting, &value->y, target->y, &speed->y);
    Spring(setting, &value->z, target->z, &speed->z);
}

static __inline__ int ToBool(unsigned char value)
{
    return value;
}

static __inline__ int IsNear(float a, float b, float tolerance)
{
    return ToBool(__builtin_fabsf(a - b) <= tolerance);
}

void func_15FAC0(Object *object)
{
    Setup *setup = object->setup_54;

    if (setup->stretched_C3) {
        Vec3 target;

        target.x = 1.0f;
        target.y = 1.0f;
        target.z = 1.0f;
        SpringVector(&D_00233088, &setup->scale_60, &setup->scaleSpeed_94, &target);
        if (IsNear(setup->scale_60.x, 1.0f, 0.01f)) {
            Vec3 *scale = &setup->scale_60;

            scale->x = 1.0f;
            scale->y = 1.0f;
            scale->z = 1.0f;
            setup->stretched_C3 = 0;
        }
    }
}
