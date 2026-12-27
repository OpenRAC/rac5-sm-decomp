/* RAC5 role
 * Symbol: func_057418
 * Name: InitDampingFactors
 * Kind: descriptive
 * Subsystem: Math / Springs
 * Confidence: medium
 * Behavior: Sets the reference vector to the origin with a final component of one. Sets
 *   both decay factors to 0.98 raised to the power 1.2.
 * Evidence: Both powf calls use the ratio of 30 to 25. Initialization requires a non-null
 *   argument and mode 0xFFFF.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0574E0
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int f_00;
    int f_04;
    int f_08;
    float f_0C;
} Rec;

extern Rec D_00143268;
extern float D_00143278;
extern float D_0014327C;

extern float powf(float a0, float a1);

void func_057418(void *a0, int a1)
{
    if (a1 == 0xFFFF) {
        if (a0 != 0) {
            float *p = &D_00143278;
            float *q = &D_0014327C;
            D_00143268.f_00 = 0;
            D_00143268.f_04 = 0;
            D_00143268.f_08 = 0;
            D_00143268.f_0C = 1.0f;
            *p = powf(0.98f, STEP);
            *q = powf(0.98f, STEP);
        }
    }
}
