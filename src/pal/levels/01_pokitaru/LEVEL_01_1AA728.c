/* RAC5 role
 * Symbol: func_1AA728
 * Name: ResetSquaredValueAndDecay
 * Kind: descriptive
 * Subsystem: Initialization
 * Confidence: medium
 * Behavior: Resets a four-field record and stores a squared input and a decay
 *   factor.
 * Evidence: The sentinel guard controls the product of D_00208C64 with itself
 *   and the powf call. The consumer is unknown.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x1ABBD0
 */

typedef struct {
    int f_00;
    int f_04;
    int f_08;
    float f_0C;
} Rec;

extern Rec D_003970D8;
extern float D_003970E8;
extern float D_003970EC;
extern float D_00208C64;
extern float powf(float, float);

void func_1AA728(void *a0, int a1)
{
    if (a1 == 0xFFFF && a0 != 0) {
        float *dst = &D_003970EC;
        float f = D_00208C64;

        D_003970D8.f_00 = 0;
        D_003970D8.f_04 = 0;
        D_003970D8.f_08 = 0;
        D_003970D8.f_0C = 1.0f;
        D_003970E8 = f * f;
        *dst = powf(0.6f, 30.0f * (1.0f / 25.0f));
    }
}
