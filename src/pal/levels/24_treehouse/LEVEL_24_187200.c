/* RAC5 role
 * Symbol: func_187200
 * Name: ResetSquaredValueAndDecay
 * Kind: descriptive
 * Subsystem: Initialization
 * Confidence: medium
 * Behavior: Resets a four-field record and stores a squared input and a decay
 *   factor.
 * Evidence: The sentinel guard controls the product of D_001D9B14 with itself
 *   and the powf call. The consumer is unknown.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x188610
 */

typedef struct {
    int f_00;
    int f_04;
    int f_08;
    float f_0C;
} Rec;

extern Rec D_00360F10;
extern float D_00360F20;
extern float D_00360F24;
extern float D_001D9B14;
extern float powf(float, float);

void func_187200(void *a0, int a1)
{
    if (a1 == 0xFFFF && a0 != 0) {
        float *dst = &D_00360F24;
        float f = D_001D9B14;

        D_00360F10.f_00 = 0;
        D_00360F10.f_04 = 0;
        D_00360F10.f_08 = 0;
        D_00360F10.f_0C = 1.0f;
        D_00360F20 = f * f;
        *dst = powf(0.6f, 30.0f * (1.0f / 25.0f));
    }
}
