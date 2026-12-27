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
 *   go to D_001CBB20 through D_001CBB6C. Which systems read the factors is
 *   unknown.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0114F8
 */

/* LEVEL_17.REL:0x0114F8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z, w;
} Vec4;

extern Vec4 D_001CBB10;
extern float D_001CBB20;
extern float D_001CBB24;
extern float D_001CBB28;
extern float D_001CBB2C;
extern float D_001CBB30;
extern float D_001CBB34;
extern float D_001CBB38;
extern float D_001CBB3C;
extern float D_001CBB40;
extern float D_001CBB44;
extern float D_001CBB48;
extern float D_001CBB4C;
extern float D_001CBB50;
extern float D_001CBB54;
extern float D_001CBB58;
extern float D_001CBB5C;
extern float D_001CBB60;
extern float D_001CBB64;
extern float D_001CBB68;
extern float D_001CBB6C;

extern float expf(float x);

#define INIT_DECAY(target, rate) \
    { \
        float *p = &(target); \
        *p = expf(rate); \
    }


void func_0114D8(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_001CBB10.x = 0.0f;
        D_001CBB10.y = 0.0f;
        D_001CBB10.z = 0.0f;
        D_001CBB10.w = 1.0f;
        INIT_DECAY(D_001CBB20, -(0.3333333432674408f * STEP))
        INIT_DECAY(D_001CBB24, -0.32f)
        INIT_DECAY(D_001CBB28, -0.06f)
        INIT_DECAY(D_001CBB2C, -0.32f)
        INIT_DECAY(D_001CBB30, -0.32f)
        INIT_DECAY(D_001CBB34, -2.0f)
        INIT_DECAY(D_001CBB38, -1.4f)
        INIT_DECAY(D_001CBB3C, -(2.0f * STEP))
        INIT_DECAY(D_001CBB40, -STEP)
        INIT_DECAY(D_001CBB44, -0.32f)
        INIT_DECAY(D_001CBB48, -(0.5f * STEP))
        INIT_DECAY(D_001CBB4C, -(0.1666666716337204f * STEP))
        INIT_DECAY(D_001CBB50, -0.04f)
        INIT_DECAY(D_001CBB54, -0.32f)
        INIT_DECAY(D_001CBB58, -(1.3333333730697632f * STEP))
        INIT_DECAY(D_001CBB5C, -2.0f)
        INIT_DECAY(D_001CBB60, -1.4f)
        INIT_DECAY(D_001CBB64, -(2.0f * STEP))
        INIT_DECAY(D_001CBB68, -STEP)
        INIT_DECAY(D_001CBB6C, -(0.6666666865348816f * STEP))
    }
}
