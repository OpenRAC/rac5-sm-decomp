/* RAC5 role
 * Symbol: func_179AF0
 * Name: InitDampingFactor
 * Kind: inferred
 * Subsystem: Physics / Springs
 * Confidence: medium
 * Behavior: Resets a four-component value to an identity quaternion and stores an
 *   exponential decay factor near 0.4493.
 * Evidence: The last component alone is one. The factor is exp of -0.8 and setup
 *   requires selector 0xFFFF and a nonzero argument.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x17AE78
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int a;
    int b;
    int c;
    float d;
} Timer;

extern Timer D_003B0D98;
extern float D_003B0DA8;
extern float expf(float x);

void func_179AF0(void *a0, int a1)
{
    if (a1 == 0xFFFF) {
        if (a0 != 0) {
            float *q = &D_003B0DA8;

            D_003B0D98.d = 1.0f;
            D_003B0D98.a = 0;
            D_003B0D98.c = 0;
            D_003B0D98.b = 0;
            *q = expf(-(0.6666667f * STEP));
        }
    }
}
