/* RAC5 role
 * Symbol: func_043408
 * Name: StepAngleSpring
 * Kind: inferred
 * Subsystem: Vector math / Spring
 * Confidence: medium
 * Behavior: Chooses a spring stiffness from the record: 0.02 when the
 *   measured angle exceeds 0.349 radians and the target exceeds 0.006, double
 *   the stored stiffness when the target is zero, and 1.5 times the stored
 *   stiffness when the target is below the current position. It then advances
 *   the position toward the target with damping and a speed clamp, for up to
 *   two steps depending on the frame time.
 * Evidence: The angle comes from func_0436B0 and the step count from the
 *   frame time D_0019BEA4 times 59.998802. What the record controls is still
 *   unknown.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x043500
 */

/* LEVEL_19.REL:0x043500 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    char pad_000[0x23C];
    float position;
    float target;
    float speed;
    float stiffness;
    float damping;
    float max_speed;
} SpringRecord;

extern float D_0019BEA4;
extern float func_0436B0(SpringRecord *record);

static __inline__ const int *MinRef(const int *x, const int *y)
{
    return *x < *y ? x : y;
}

static __inline__ int Min(int a, int b)
{
    return *MinRef(&a, &b);
}

static __inline__ void Spring(float *value, float target, float *speed, float stiffness, float damping, float max_speed)
{
    int steps = Min((int)(D_0019BEA4 * 59.998802f), 2);
    int i;
    float next;

    for (i = 0; i < steps; i++) {
        next = (target - *value) * stiffness - *speed * damping;
        *speed = next;
        if (next > max_speed)
            *speed = max_speed;
        else if (next < -max_speed)
            *speed = -max_speed;
        *value += *speed;
    }
}

void func_043408(SpringRecord *record)
{
    float angle = func_0436B0(record);
    float stiffness = record->stiffness;

    if (angle > 0.34906587f && record->target > (0.0060000005f * STEP))
        stiffness = 0.02f;
    else if (record->target == 0.0f)
        stiffness *= 2.0f;
    else if (record->target < record->position)
        stiffness *= 1.5f;
    Spring(&record->position, record->target, &record->speed, stiffness, record->damping, record->max_speed);
}
