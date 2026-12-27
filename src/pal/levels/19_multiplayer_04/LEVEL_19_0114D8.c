/* RAC5 role
 * Symbol: func_0114D8
 * Name: InitDecayFactors
 * Kind: descriptive
 * Subsystem: Level 01 / Start-up initialisation
 * Confidence: high
 * Behavior: Runs only when called with a nonzero first argument and the
 *   default priority 0xFFFF. It sets a four-float value to (0, 0, 0, 1) and
 *   fills twenty consecutive globals with exp of fixed negative rates.
 * Evidence: Its only caller passes 1 and 0xFFFF, the form of a
 *   compiler-generated file initialiser; expf is the only call and the results
 *   go to D_001DA9A0 through D_001DA9EC. Which systems read the factors is
 *   unknown.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0114F8
 */

/* LEVEL_19.REL:0x0114F8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z, w;
} Vec4;

extern Vec4 D_001DA990;
extern float D_001DA9A0;
extern float D_001DA9A4;
extern float D_001DA9A8;
extern float D_001DA9AC;
extern float D_001DA9B0;
extern float D_001DA9B4;
extern float D_001DA9B8;
extern float D_001DA9BC;
extern float D_001DA9C0;
extern float D_001DA9C4;
extern float D_001DA9C8;
extern float D_001DA9CC;
extern float D_001DA9D0;
extern float D_001DA9D4;
extern float D_001DA9D8;
extern float D_001DA9DC;
extern float D_001DA9E0;
extern float D_001DA9E4;
extern float D_001DA9E8;
extern float D_001DA9EC;

extern float expf(float x);

#define INIT_DECAY(target, rate) \
    { \
        float *p = &(target); \
        *p = expf(rate); \
    }


void func_0114D8(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_001DA990.x = 0.0f;
        D_001DA990.y = 0.0f;
        D_001DA990.z = 0.0f;
        D_001DA990.w = 1.0f;
        INIT_DECAY(D_001DA9A0, -(0.3333333432674408f * STEP))
        INIT_DECAY(D_001DA9A4, -0.32f)
        INIT_DECAY(D_001DA9A8, -0.06f)
        INIT_DECAY(D_001DA9AC, -0.32f)
        INIT_DECAY(D_001DA9B0, -0.32f)
        INIT_DECAY(D_001DA9B4, -2.0f)
        INIT_DECAY(D_001DA9B8, -1.4f)
        INIT_DECAY(D_001DA9BC, -(2.0f * STEP))
        INIT_DECAY(D_001DA9C0, -STEP)
        INIT_DECAY(D_001DA9C4, -0.32f)
        INIT_DECAY(D_001DA9C8, -(0.5f * STEP))
        INIT_DECAY(D_001DA9CC, -(0.1666666716337204f * STEP))
        INIT_DECAY(D_001DA9D0, -0.04f)
        INIT_DECAY(D_001DA9D4, -0.32f)
        INIT_DECAY(D_001DA9D8, -(1.3333333730697632f * STEP))
        INIT_DECAY(D_001DA9DC, -2.0f)
        INIT_DECAY(D_001DA9E0, -1.4f)
        INIT_DECAY(D_001DA9E4, -(2.0f * STEP))
        INIT_DECAY(D_001DA9E8, -STEP)
        INIT_DECAY(D_001DA9EC, -(0.6666666865348816f * STEP))
    }
}
