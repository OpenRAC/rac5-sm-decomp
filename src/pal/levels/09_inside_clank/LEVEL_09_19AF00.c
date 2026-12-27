/* RAC5 role
 * Symbol: func_19AF00
 * Name: ResetSquaredValueAndDecay
 * Kind: descriptive
 * Subsystem: Initialization
 * Confidence: medium
 * Behavior: Resets a four-field record and stores a squared input and a decay
 *   factor.
 * Evidence: The sentinel guard controls the product of D_001F295C with itself
 *   and the powf call. The consumer is unknown.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x19C3A0
 */

typedef struct {
    int f_00;
    int f_04;
    int f_08;
    float f_0C;
} Rec;

extern Rec D_0037EAC0;
extern float D_0037EAD0;
extern float D_0037EAD4;
extern float D_001F295C;
extern float powf(float, float);

void func_19AF00(void *a0, int a1)
{
    if (a1 == 0xFFFF && a0 != 0) {
        float *dst = &D_0037EAD4;
        float f = D_001F295C;

        D_0037EAC0.f_00 = 0;
        D_0037EAC0.f_04 = 0;
        D_0037EAC0.f_08 = 0;
        D_0037EAC0.f_0C = 1.0f;
        D_0037EAD0 = f * f;
        *dst = powf(0.6f, 30.0f * (1.0f / 25.0f));
    }
}
