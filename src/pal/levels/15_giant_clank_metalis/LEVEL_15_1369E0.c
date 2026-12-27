/* RAC5 role
 * Symbol: func_1369E0
 * Name: RestartAimContactTimer
 * Kind: descriptive
 * Subsystem: Giant Clank / Aiming view
 * Confidence: medium
 * Behavior: Restarts a unit interval with a step of 0.2. When inactive, subtracts the
 *   requested amount from the meter without going below zero and refreshes the display
 *   with 75.
 * Evidence: ResolveAimContact calls this routine. Only an expired interval clears the
 *   extra value before the timer restarts.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x1380D8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    char pad00[0x2C];
    float value;
    char pad30[0x138 - 0x30];
    float active;
    char pad13C[0x148 - 0x13C];
    float duration;
    float step;
    float elapsed;
    float extra;
} Global;

extern Global D_002F4F88;
extern void func_097898(int a);

static __inline__ const float *Max(const float *a, const float *b)
{
    return *a > *b ? a : b;
}

static __inline__ int NotPositive(float x)
{
    return x <= 0.0f;
}

void func_1369E0(float dt)
{
    if (D_002F4F88.duration <= 0.0f)
        D_002F4F88.extra = 0.0f;
    D_002F4F88.duration = 1.0f;
    D_002F4F88.step = (0.1666666716337204f * STEP);
    D_002F4F88.elapsed = 0.0f;
    if ((unsigned char)NotPositive(D_002F4F88.active)) {
        float f = D_002F4F88.value - dt;
        float zero = 0.0f;

        D_002F4F88.value = *Max(&f, &zero);
        func_097898(75);
    }
}
