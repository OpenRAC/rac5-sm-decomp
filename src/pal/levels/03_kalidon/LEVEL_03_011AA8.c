/* RAC5 role
 * Symbol: func_011AA8
 * Name: InitDecayFactors
 * Kind: descriptive
 * Subsystem: Level 01 / Start-up initialisation
 * Confidence: high
 * Behavior: Runs only when called with a nonzero first argument and the
 *   default priority 0xFFFF. It sets a four-float value to (0, 0, 0, 1) and
 *   fills twenty consecutive globals with exp of fixed negative rates.
 * Evidence: Its only caller passes 1 and 0xFFFF, the form of a
 *   compiler-generated file initialiser; expf is the only call and the results
 *   go to D_002469A0 through D_002469EC. Which systems read the factors is
 *   unknown.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x011AF8
 */

/* LEVEL_03.REL:0x011AF8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z, w;
} Vec4;

extern Vec4 D_00246990;
extern float D_002469A0;
extern float D_002469A4;
extern float D_002469A8;
extern float D_002469AC;
extern float D_002469B0;
extern float D_002469B4;
extern float D_002469B8;
extern float D_002469BC;
extern float D_002469C0;
extern float D_002469C4;
extern float D_002469C8;
extern float D_002469CC;
extern float D_002469D0;
extern float D_002469D4;
extern float D_002469D8;
extern float D_002469DC;
extern float D_002469E0;
extern float D_002469E4;
extern float D_002469E8;
extern float D_002469EC;

extern float expf(float x);

#define INIT_DECAY(target, rate) \
    { \
        float *p = &(target); \
        *p = expf(rate); \
    }


void func_011AA8(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_00246990.x = 0.0f;
        D_00246990.y = 0.0f;
        D_00246990.z = 0.0f;
        D_00246990.w = 1.0f;
        INIT_DECAY(D_002469A0, -(0.3333333432674408f * STEP))
        INIT_DECAY(D_002469A4, -0.32f)
        INIT_DECAY(D_002469A8, -0.06f)
        INIT_DECAY(D_002469AC, -0.32f)
        INIT_DECAY(D_002469B0, -0.32f)
        INIT_DECAY(D_002469B4, -2.0f)
        INIT_DECAY(D_002469B8, -1.4f)
        INIT_DECAY(D_002469BC, -(2.0f * STEP))
        INIT_DECAY(D_002469C0, -STEP)
        INIT_DECAY(D_002469C4, -0.32f)
        INIT_DECAY(D_002469C8, -(0.5f * STEP))
        INIT_DECAY(D_002469CC, -(0.1666666716337204f * STEP))
        INIT_DECAY(D_002469D0, -0.04f)
        INIT_DECAY(D_002469D4, -0.32f)
        INIT_DECAY(D_002469D8, -(1.3333333730697632f * STEP))
        INIT_DECAY(D_002469DC, -2.0f)
        INIT_DECAY(D_002469E0, -1.4f)
        INIT_DECAY(D_002469E4, -(2.0f * STEP))
        INIT_DECAY(D_002469E8, -STEP)
        INIT_DECAY(D_002469EC, -(0.6666666865348816f * STEP))
    }
}
