/* RAC5 role
 * Symbol: func_011AF0
 * Name: InitDecayFactors
 * Kind: descriptive
 * Subsystem: Level 01 / Start-up initialisation
 * Confidence: high
 * Behavior: Runs only when called with a nonzero first argument and the
 *   default priority 0xFFFF. It sets a four-float value to (0, 0, 0, 1) and
 *   fills twenty consecutive globals with exp of fixed negative rates.
 * Evidence: Its only caller passes 1 and 0xFFFF, the form of a
 *   compiler-generated file initialiser; expf is the only call and the results
 *   go to D_0027ADA0 through D_0027ADEC. Which systems read the factors is
 *   unknown.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x011B40
 */

/* LEVEL_08.REL:0x011B40 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z, w;
} Vec4;

extern Vec4 D_0027AD90;
extern float D_0027ADA0;
extern float D_0027ADA4;
extern float D_0027ADA8;
extern float D_0027ADAC;
extern float D_0027ADB0;
extern float D_0027ADB4;
extern float D_0027ADB8;
extern float D_0027ADBC;
extern float D_0027ADC0;
extern float D_0027ADC4;
extern float D_0027ADC8;
extern float D_0027ADCC;
extern float D_0027ADD0;
extern float D_0027ADD4;
extern float D_0027ADD8;
extern float D_0027ADDC;
extern float D_0027ADE0;
extern float D_0027ADE4;
extern float D_0027ADE8;
extern float D_0027ADEC;

extern float expf(float x);

#define INIT_DECAY(target, rate) \
    { \
        float *p = &(target); \
        *p = expf(rate); \
    }


void func_011AF0(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_0027AD90.x = 0.0f;
        D_0027AD90.y = 0.0f;
        D_0027AD90.z = 0.0f;
        D_0027AD90.w = 1.0f;
        INIT_DECAY(D_0027ADA0, -(0.3333333432674408f * STEP))
        INIT_DECAY(D_0027ADA4, -0.32f)
        INIT_DECAY(D_0027ADA8, -0.06f)
        INIT_DECAY(D_0027ADAC, -0.32f)
        INIT_DECAY(D_0027ADB0, -0.32f)
        INIT_DECAY(D_0027ADB4, -2.0f)
        INIT_DECAY(D_0027ADB8, -1.4f)
        INIT_DECAY(D_0027ADBC, -(2.0f * STEP))
        INIT_DECAY(D_0027ADC0, -STEP)
        INIT_DECAY(D_0027ADC4, -0.32f)
        INIT_DECAY(D_0027ADC8, -(0.5f * STEP))
        INIT_DECAY(D_0027ADCC, -(0.1666666716337204f * STEP))
        INIT_DECAY(D_0027ADD0, -0.04f)
        INIT_DECAY(D_0027ADD4, -0.32f)
        INIT_DECAY(D_0027ADD8, -(1.3333333730697632f * STEP))
        INIT_DECAY(D_0027ADDC, -2.0f)
        INIT_DECAY(D_0027ADE0, -1.4f)
        INIT_DECAY(D_0027ADE4, -(2.0f * STEP))
        INIT_DECAY(D_0027ADE8, -STEP)
        INIT_DECAY(D_0027ADEC, -(0.6666666865348816f * STEP))
    }
}
