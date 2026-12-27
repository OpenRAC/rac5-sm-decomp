/* RAC5 role
 * Symbol: func_160D60
 * Name: ResetFourWeights
 * Kind: inferred
 * Subsystem: Level initialization
 * Confidence: medium
 * Behavior: Resets a vector and four weights.
 * Evidence: The reset path stores four powf results in adjacent fields. The
 *   original name is unknown.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x162080
 */


extern float powf(float a, float b);
extern char D_002E55B0[];
extern float D_002E55C0;
extern float D_002E55C4;
extern float D_002E55C8;
extern float D_002E55CC;

void func_160D60(int a0, int a1)
{
    float one;
    float *p0;
    float *p1;
    float *p2;
    float *p3;

    if (a1 != 0xFFFF) {
        return;
    }
    if (a0 == 0) {
        return;
    }
    one = 1.0f;
    *(int *)(D_002E55B0 + 0x00) = 0;
    *(int *)(D_002E55B0 + 0x04) = 0;
    *(int *)(D_002E55B0 + 0x08) = 0;
    *(float *)(D_002E55B0 + 0x0C) = one;
    p0 = &D_002E55C0;
    p1 = &D_002E55C4;
    p2 = &D_002E55C8;
    p3 = &D_002E55CC;
    *p0 = powf(one, 30.0f * (1.0f / 25));
    *p1 = powf(one, 30.0f * (1.0f / 25));
    *p2 = powf(0.94f, 30.0f * (1.0f / 25));
    *p3 = powf(0.99f, 30.0f * (1.0f / 25));
}
