/* RAC5 role
 * Symbol: func_0116F0
 * Name: InitDecayFactors
 * Kind: descriptive
 * Subsystem: Level 01 / Start-up initialisation
 * Confidence: high
 * Behavior: Runs only when called with a nonzero first argument and the
 *   default priority 0xFFFF. It sets a four-float value to (0, 0, 0, 1) and
 *   fills twenty consecutive globals with exp of fixed negative rates.
 * Evidence: Its only caller passes 1 and 0xFFFF, the form of a
 *   compiler-generated file initialiser; expf is the only call and the results
 *   go to D_001F7A20 through D_001F7A6C. Which systems read the factors is
 *   unknown.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x011740
 */

/* LEVEL_24.REL:0x011740 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z, w;
} Vec4;

extern Vec4 D_001F7A10;
extern float D_001F7A20;
extern float D_001F7A24;
extern float D_001F7A28;
extern float D_001F7A2C;
extern float D_001F7A30;
extern float D_001F7A34;
extern float D_001F7A38;
extern float D_001F7A3C;
extern float D_001F7A40;
extern float D_001F7A44;
extern float D_001F7A48;
extern float D_001F7A4C;
extern float D_001F7A50;
extern float D_001F7A54;
extern float D_001F7A58;
extern float D_001F7A5C;
extern float D_001F7A60;
extern float D_001F7A64;
extern float D_001F7A68;
extern float D_001F7A6C;

extern float expf(float x);

#define INIT_DECAY(target, rate) \
    { \
        float *p = &(target); \
        *p = expf(rate); \
    }


void func_0116F0(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_001F7A10.x = 0.0f;
        D_001F7A10.y = 0.0f;
        D_001F7A10.z = 0.0f;
        D_001F7A10.w = 1.0f;
        INIT_DECAY(D_001F7A20, -(0.3333333432674408f * STEP))
        INIT_DECAY(D_001F7A24, -0.32f)
        INIT_DECAY(D_001F7A28, -0.06f)
        INIT_DECAY(D_001F7A2C, -0.32f)
        INIT_DECAY(D_001F7A30, -0.32f)
        INIT_DECAY(D_001F7A34, -2.0f)
        INIT_DECAY(D_001F7A38, -1.4f)
        INIT_DECAY(D_001F7A3C, -(2.0f * STEP))
        INIT_DECAY(D_001F7A40, -STEP)
        INIT_DECAY(D_001F7A44, -0.32f)
        INIT_DECAY(D_001F7A48, -(0.5f * STEP))
        INIT_DECAY(D_001F7A4C, -(0.1666666716337204f * STEP))
        INIT_DECAY(D_001F7A50, -0.04f)
        INIT_DECAY(D_001F7A54, -0.32f)
        INIT_DECAY(D_001F7A58, -(1.3333333730697632f * STEP))
        INIT_DECAY(D_001F7A5C, -2.0f)
        INIT_DECAY(D_001F7A60, -1.4f)
        INIT_DECAY(D_001F7A64, -(2.0f * STEP))
        INIT_DECAY(D_001F7A68, -STEP)
        INIT_DECAY(D_001F7A6C, -(0.6666666865348816f * STEP))
    }
}
