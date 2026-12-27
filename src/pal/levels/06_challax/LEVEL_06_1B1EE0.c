/* RAC5 role
 * Symbol: func_1B1EE0
 * Name: ResetTimerRecord
 * Kind: inferred
 * Subsystem: Timers
 * Confidence: medium
 * Behavior: Resets three words and a scale, then stores a decay factor.
 * Evidence: The reset checks priority 0xFFFF and calls powf with base 0.99.
 *   The timer use is inferred.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x1B3410
 */

typedef struct {
    int i0;
    int i1;
    int i2;
    float f3;
} Rec;

extern Rec D_003850C0;
extern float D_003850D0;

float powf(float a0, float a1);

void func_1B1EE0(void *a0, int a1)
{
    float *p;

    if (a1 == 0xFFFF) {
        if (a0 == 0) {
            return;
        }
        p = &D_003850D0;
        D_003850C0.i0 = 0;
        D_003850C0.i1 = 0;
        D_003850C0.i2 = 0;
        D_003850C0.f3 = 1.0f;
        *p = powf(0.99f, (30.0f * (1.0f / 25)));
    }
}
