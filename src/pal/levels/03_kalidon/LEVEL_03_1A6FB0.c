/* RAC5 role
 * Symbol: func_1A6FB0
 * Name: InitDecayRecord
 * Kind: inferred
 * Subsystem: Level initializers
 * Confidence: medium
 * Behavior: Static initializer: for priority 0xFFFF with the construct flag set, resets
 *   a global record and stores powf(1.05, 30/25) for its step.
 * Evidence: The body tests a1 == 0xFFFF and calls powf once. The use of the record is
 *   not known.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x1A84E0
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int f_00;
    int f_04;
    int f_08;
    float f_0C;
} Rec;

extern Rec D_003B2040;
extern float D_003B2050;
extern float powf(float a, float b);

void func_1A6FB0(Rec *a0, int a1)
{
    if (a1 == 0xFFFF) {
        if (a0 != 0) {
            float *out = &D_003B2050;
            D_003B2040.f_00 = 0;
            D_003B2040.f_04 = 0;
            D_003B2040.f_08 = 0;
            D_003B2040.f_0C = 1.0f;
            *out = powf(1.05f, STEP);
        }
    }
}
