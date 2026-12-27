/* RAC5 role
 * Symbol: func_0118A0
 * Name: InitDecayFactors
 * Kind: descriptive
 * Subsystem: Level 01 / Start-up initialisation
 * Confidence: high
 * Behavior: Runs only when called with a nonzero first argument and the
 *   default priority 0xFFFF. It sets a four-float value to (0, 0, 0, 1) and
 *   fills twenty consecutive globals with exp of fixed negative rates.
 * Evidence: Its only caller passes 1 and 0xFFFF, the form of a
 *   compiler-generated file initialiser; expf is the only call and the results
 *   go to D_00246320 through D_0024636C. Which systems read the factors is
 *   unknown.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0118F0
 */

/* LEVEL_04.REL:0x0118F0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z, w;
} Vec4;

extern Vec4 D_00246310;
extern float D_00246320;
extern float D_00246324;
extern float D_00246328;
extern float D_0024632C;
extern float D_00246330;
extern float D_00246334;
extern float D_00246338;
extern float D_0024633C;
extern float D_00246340;
extern float D_00246344;
extern float D_00246348;
extern float D_0024634C;
extern float D_00246350;
extern float D_00246354;
extern float D_00246358;
extern float D_0024635C;
extern float D_00246360;
extern float D_00246364;
extern float D_00246368;
extern float D_0024636C;

extern float expf(float x);

#define INIT_DECAY(target, rate) \
    { \
        float *p = &(target); \
        *p = expf(rate); \
    }


void func_0118A0(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_00246310.x = 0.0f;
        D_00246310.y = 0.0f;
        D_00246310.z = 0.0f;
        D_00246310.w = 1.0f;
        INIT_DECAY(D_00246320, -(0.3333333432674408f * STEP))
        INIT_DECAY(D_00246324, -0.32f)
        INIT_DECAY(D_00246328, -0.06f)
        INIT_DECAY(D_0024632C, -0.32f)
        INIT_DECAY(D_00246330, -0.32f)
        INIT_DECAY(D_00246334, -2.0f)
        INIT_DECAY(D_00246338, -1.4f)
        INIT_DECAY(D_0024633C, -(2.0f * STEP))
        INIT_DECAY(D_00246340, -STEP)
        INIT_DECAY(D_00246344, -0.32f)
        INIT_DECAY(D_00246348, -(0.5f * STEP))
        INIT_DECAY(D_0024634C, -(0.1666666716337204f * STEP))
        INIT_DECAY(D_00246350, -0.04f)
        INIT_DECAY(D_00246354, -0.32f)
        INIT_DECAY(D_00246358, -(1.3333333730697632f * STEP))
        INIT_DECAY(D_0024635C, -2.0f)
        INIT_DECAY(D_00246360, -1.4f)
        INIT_DECAY(D_00246364, -(2.0f * STEP))
        INIT_DECAY(D_00246368, -STEP)
        INIT_DECAY(D_0024636C, -(0.6666666865348816f * STEP))
    }
}
