/* RAC5 role
 * Symbol: func_05C370
 * Name: InitDampingFactors
 * Kind: descriptive
 * Subsystem: Math / Springs
 * Confidence: medium
 * Behavior: Sets the reference vector to the origin with a final component of one. Sets
 *   both decay factors to 0.98 raised to the power 1.2.
 * Evidence: Both powf calls use the ratio of 30 to 25. Initialization requires a non-null
 *   argument and mode 0xFFFF.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x05C460
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int f_00;
    int f_04;
    int f_08;
    float f_0C;
} Rec;

extern Rec D_00181398;
extern float D_001813A8;
extern float D_001813AC;

extern float powf(float a0, float a1);

void func_05C370(void *a0, int a1)
{
    if (a1 == 0xFFFF) {
        if (a0 != 0) {
            float *p = &D_001813A8;
            float *q = &D_001813AC;
            D_00181398.f_00 = 0;
            D_00181398.f_04 = 0;
            D_00181398.f_08 = 0;
            D_00181398.f_0C = 1.0f;
            *p = powf(0.98f, STEP);
            *q = powf(0.98f, STEP);
        }
    }
}
