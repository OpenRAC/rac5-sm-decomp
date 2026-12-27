/* RAC5 role
 * Symbol: func_044B80
 * Name: UpdateStrengthSpring
 * Kind: descriptive
 * Subsystem: Physics / Springs
 * Confidence: medium
 * Behavior: Chooses a gain for the object's spring: 0.02 when the value from
 *   func_044E28 exceeds 20 degrees and the target is above 0.003, twice the
 *   stored gain when the target is zero, 1.5 times it when the target lies
 *   below the current position, and the stored gain otherwise. It then steps
 *   the position and velocity towards the target one or two times, depending
 *   on the frame rate global, and clamps the velocity to the stored limit in
 *   each step.
 * Evidence: The first threshold equals pi divided by nine, so the value
 *   returned by func_044E28 is read as an angle. The step count is D_001D909C
 *   multiplied by about 60 and limited to 2; what the spring drives is still
 *   unknown.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x044CC8
 */

/* LEVEL_09.REL:0x044CC8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Spring {
    char pad0[0x23C];
    float pos;
    float target;
    float vel;
    float gain;
    float damp;
    float limit;
} Spring;

extern float D_001D909C;
extern float func_044E28(Spring *obj);

static __inline__ int *MinRef(int *a, int *b)
{
    return *a < *b ? a : b;
}

static __inline__ void StepSpring(float *pos, float *vel, float target, float gain, float damp, float limit, int count)
{
    float accel;
    int i;

    for (i = 0; i < count; i++) {
        accel = (target - *pos) * gain - *vel * damp;
        *vel = accel;
        if (accel > limit) {
            *vel = limit;
        } else if (accel < -limit) {
            *vel = -limit;
        }
        *pos = *pos + *vel;
    }
}

static __inline__ int MinInt(int a, int b)
{
    return *MinRef(&a, &b);
}

void func_044B80(Spring *obj)
{
    float dt;
    float gain;
    float target;
    int count;

    dt = func_044E28(obj);
    gain = obj->gain;
    if (dt > 3.1415927f / 9.0f && obj->target > (0.0030000003f * STEP)) {
        gain = 0.02f;
    } else if (obj->target == 0.0f) {
        gain = gain * 2.0f;
    } else if (obj->target < obj->pos) {
        gain = gain * 1.5f;
    }
    target = obj->target;
    count = MinInt((int)(D_001D909C * (1.0f / 0.016667f)), 2);
    StepSpring(&obj->pos, &obj->vel, target, gain, obj->damp, obj->limit, count);
}
