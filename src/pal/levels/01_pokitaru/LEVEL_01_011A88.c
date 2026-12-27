/* RAC5 role
 * Symbol: func_011A88
 * Name: InitDecayFactors
 * Kind: descriptive
 * Subsystem: Level 01 / Start-up initialisation
 * Confidence: high
 * Behavior: Runs only when called with a nonzero first argument and the
 *   default priority 0xFFFF. It sets a four-float value to (0, 0, 0, 1) and
 *   fills twenty consecutive globals with exp of fixed negative rates.
 * Evidence: Its only caller passes 1 and 0xFFFF, the form of a
 *   compiler-generated file initialiser; expf is the only call and the results
 *   go to D_0022BB20 through D_0022BB6C. Which systems read the factors is
 *   unknown.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x011AD8
 */

/* LEVEL_01.REL:0x011AD8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z, w;
} Vec4;

extern Vec4 D_0022BB10;
extern float D_0022BB20;
extern float D_0022BB24;
extern float D_0022BB28;
extern float D_0022BB2C;
extern float D_0022BB30;
extern float D_0022BB34;
extern float D_0022BB38;
extern float D_0022BB3C;
extern float D_0022BB40;
extern float D_0022BB44;
extern float D_0022BB48;
extern float D_0022BB4C;
extern float D_0022BB50;
extern float D_0022BB54;
extern float D_0022BB58;
extern float D_0022BB5C;
extern float D_0022BB60;
extern float D_0022BB64;
extern float D_0022BB68;
extern float D_0022BB6C;

extern float expf(float x);

#define INIT_DECAY(target, rate) \
    { \
        float *p = &(target); \
        *p = expf(rate); \
    }


void func_011A88(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_0022BB10.x = 0.0f;
        D_0022BB10.y = 0.0f;
        D_0022BB10.z = 0.0f;
        D_0022BB10.w = 1.0f;
        INIT_DECAY(D_0022BB20, -(0.3333333432674408f * STEP))
        INIT_DECAY(D_0022BB24, -0.32f)
        INIT_DECAY(D_0022BB28, -0.06f)
        INIT_DECAY(D_0022BB2C, -0.32f)
        INIT_DECAY(D_0022BB30, -0.32f)
        INIT_DECAY(D_0022BB34, -2.0f)
        INIT_DECAY(D_0022BB38, -1.4f)
        INIT_DECAY(D_0022BB3C, -(2.0f * STEP))
        INIT_DECAY(D_0022BB40, -STEP)
        INIT_DECAY(D_0022BB44, -0.32f)
        INIT_DECAY(D_0022BB48, -(0.5f * STEP))
        INIT_DECAY(D_0022BB4C, -(0.1666666716337204f * STEP))
        INIT_DECAY(D_0022BB50, -0.04f)
        INIT_DECAY(D_0022BB54, -0.32f)
        INIT_DECAY(D_0022BB58, -(1.3333333730697632f * STEP))
        INIT_DECAY(D_0022BB5C, -2.0f)
        INIT_DECAY(D_0022BB60, -1.4f)
        INIT_DECAY(D_0022BB64, -(2.0f * STEP))
        INIT_DECAY(D_0022BB68, -STEP)
        INIT_DECAY(D_0022BB6C, -(0.6666666865348816f * STEP))
    }
}
