/* RAC5 role
 * Symbol: func_180C90
 * Name: UpdateTracerDamping
 * Kind: descriptive
 * Subsystem: Weapons / Laser Tracer
 * Confidence: high
 * Behavior: Links the tracer state to the target, resets the embedded record when the
 *   owner value is zero and advances the timer. Damps two linked values using a step of
 *   0.8 and a factor of 0.5134171.
 * Evidence: LaserTracerUpdate calls this helper. func_17E560 handles the timer. The
 *   physical meaning of the damped pair is unknown.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x182028
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern void func_097258(void *value);
extern void func_17E560(void *value);

void func_180C90(char *owner, char *state, char *target)
{
    char *data = *(char **)(owner + 0x58);
    float first;
    float second;
    *(char **)(state + 0x110) = target + 0xec;
    *(float *)(state + 0x10c) = *(float *)(data + 0x190);
    if (*(float *)(data + 0x190) == 0.0f)
        func_097258(state + 0xf0);
    func_17E560(state);
    first = (*(float *)(state + 0xec) + *(float *)(state + 0xe8) * (0.6666667f * STEP)) * 0.5134171f;
    second = first + *(float *)(state + 0xe8) * 0.5134171f;
    *(float *)(state + 0xe8) = second;
    *(float *)(state + 0xec) = first - second * (0.6666667f * STEP);
}
