/* RAC5 role
 * Symbol: func_1BD6F0
 * Name: ResetSquaredValueAndDecay
 * Kind: descriptive
 * Subsystem: Initialization
 * Confidence: medium
 * Behavior: Resets a four-field record and stores a squared input and a decay
 *   factor.
 * Evidence: The sentinel guard controls the product of D_0021D904 with itself
 *   and the powf call. The consumer is unknown.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x1BEBE0
 */

typedef struct {
    int f_00;
    int f_04;
    int f_08;
    float f_0C;
} Rec;

extern Rec D_003ACC60;
extern float D_003ACC70;
extern float D_003ACC74;
extern float D_0021D904;
extern float powf(float, float);

void func_1BD6F0(void *a0, int a1)
{
    if (a1 == 0xFFFF && a0 != 0) {
        float *dst = &D_003ACC74;
        float f = D_0021D904;

        D_003ACC60.f_00 = 0;
        D_003ACC60.f_04 = 0;
        D_003ACC60.f_08 = 0;
        D_003ACC60.f_0C = 1.0f;
        D_003ACC70 = f * f;
        *dst = powf(0.6f, 30.0f * (1.0f / 25.0f));
    }
}
