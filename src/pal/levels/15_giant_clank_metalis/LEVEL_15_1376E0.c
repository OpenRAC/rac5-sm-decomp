/* RAC5 role
 * Symbol: func_1376E0
 * Name: InitDecayFactor
 * Kind: descriptive
 * Subsystem: Math / Springs
 * Confidence: high
 * Behavior: Sets the reference vector to the origin with a final component of one and
 *   computes the per-frame decay as the exponential of -0.4.
 * Evidence: The non-null and mode 0xFFFF checks guard both writes. expf uses one third
 *   scaled by the ratio of 30 to 25.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x138DD8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int a;
    int b;
    int c;
    float d;
} Timer;

extern Timer D_002F4F70;
extern float D_002F4F80;
extern float expf(float x);

void func_1376E0(void *a0, int a1)
{
    if (a1 == 0xFFFF) {
        if (a0 != 0) {
            float *q = &D_002F4F80;

            D_002F4F70.d = 1.0f;
            D_002F4F70.a = 0;
            D_002F4F70.c = 0;
            D_002F4F70.b = 0;
            *q = expf(-(0.33333334f * STEP));
        }
    }
}
