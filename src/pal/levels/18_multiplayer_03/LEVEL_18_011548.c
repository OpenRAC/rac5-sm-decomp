/* RAC5 role
 * Symbol: func_011548
 * Name: InitDecayFactors
 * Kind: descriptive
 * Subsystem: Level 01 / Start-up initialisation
 * Confidence: high
 * Behavior: Runs only when called with a nonzero first argument and the
 *   default priority 0xFFFF. It sets a four-float value to (0, 0, 0, 1) and
 *   fills twenty consecutive globals with exp of fixed negative rates.
 * Evidence: Its only caller passes 1 and 0xFFFF, the form of a
 *   compiler-generated file initialiser; expf is the only call and the results
 *   go to D_001DABA0 through D_001DABEC. Which systems read the factors is
 *   unknown.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x011568
 */

/* LEVEL_18.REL:0x011568 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z, w;
} Vec4;

extern Vec4 D_001DAB90;
extern float D_001DABA0;
extern float D_001DABA4;
extern float D_001DABA8;
extern float D_001DABAC;
extern float D_001DABB0;
extern float D_001DABB4;
extern float D_001DABB8;
extern float D_001DABBC;
extern float D_001DABC0;
extern float D_001DABC4;
extern float D_001DABC8;
extern float D_001DABCC;
extern float D_001DABD0;
extern float D_001DABD4;
extern float D_001DABD8;
extern float D_001DABDC;
extern float D_001DABE0;
extern float D_001DABE4;
extern float D_001DABE8;
extern float D_001DABEC;

extern float expf(float x);

#define INIT_DECAY(target, rate) \
    { \
        float *p = &(target); \
        *p = expf(rate); \
    }


void func_011548(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_001DAB90.x = 0.0f;
        D_001DAB90.y = 0.0f;
        D_001DAB90.z = 0.0f;
        D_001DAB90.w = 1.0f;
        INIT_DECAY(D_001DABA0, -(0.3333333432674408f * STEP))
        INIT_DECAY(D_001DABA4, -0.32f)
        INIT_DECAY(D_001DABA8, -0.06f)
        INIT_DECAY(D_001DABAC, -0.32f)
        INIT_DECAY(D_001DABB0, -0.32f)
        INIT_DECAY(D_001DABB4, -2.0f)
        INIT_DECAY(D_001DABB8, -1.4f)
        INIT_DECAY(D_001DABBC, -(2.0f * STEP))
        INIT_DECAY(D_001DABC0, -STEP)
        INIT_DECAY(D_001DABC4, -0.32f)
        INIT_DECAY(D_001DABC8, -(0.5f * STEP))
        INIT_DECAY(D_001DABCC, -(0.1666666716337204f * STEP))
        INIT_DECAY(D_001DABD0, -0.04f)
        INIT_DECAY(D_001DABD4, -0.32f)
        INIT_DECAY(D_001DABD8, -(1.3333333730697632f * STEP))
        INIT_DECAY(D_001DABDC, -2.0f)
        INIT_DECAY(D_001DABE0, -1.4f)
        INIT_DECAY(D_001DABE4, -(2.0f * STEP))
        INIT_DECAY(D_001DABE8, -STEP)
        INIT_DECAY(D_001DABEC, -(0.6666666865348816f * STEP))
    }
}
