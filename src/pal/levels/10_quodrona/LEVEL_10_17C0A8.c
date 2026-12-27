/* RAC5 role
 * Symbol: func_17C0A8
 * Name: InitDampingFactor
 * Kind: inferred
 * Subsystem: Physics / Springs
 * Confidence: medium
 * Behavior: Resets a four-component value to an identity quaternion and stores an
 *   exponential decay factor near 0.4493.
 * Evidence: The last component alone is one. The factor is exp of -0.8 and setup
 *   requires selector 0xFFFF and a nonzero argument.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x17D430
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int a;
    int b;
    int c;
    float d;
} Timer;

extern Timer D_0039F350;
extern float D_0039F360;
extern float expf(float x);

void func_17C0A8(void *a0, int a1)
{
    if (a1 == 0xFFFF) {
        if (a0 != 0) {
            float *q = &D_0039F360;

            D_0039F350.d = 1.0f;
            D_0039F350.a = 0;
            D_0039F350.c = 0;
            D_0039F350.b = 0;
            *q = expf(-(0.6666667f * STEP));
        }
    }
}
