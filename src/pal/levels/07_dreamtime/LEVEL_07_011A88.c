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
 *   go to D_00241420 through D_0024146C. Which systems read the factors is
 *   unknown.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x011AD8
 */

/* LEVEL_07.REL:0x011AD8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z, w;
} Vec4;

extern Vec4 D_00241410;
extern float D_00241420;
extern float D_00241424;
extern float D_00241428;
extern float D_0024142C;
extern float D_00241430;
extern float D_00241434;
extern float D_00241438;
extern float D_0024143C;
extern float D_00241440;
extern float D_00241444;
extern float D_00241448;
extern float D_0024144C;
extern float D_00241450;
extern float D_00241454;
extern float D_00241458;
extern float D_0024145C;
extern float D_00241460;
extern float D_00241464;
extern float D_00241468;
extern float D_0024146C;

extern float expf(float x);

#define INIT_DECAY(target, rate) \
    { \
        float *p = &(target); \
        *p = expf(rate); \
    }


void func_011A88(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_00241410.x = 0.0f;
        D_00241410.y = 0.0f;
        D_00241410.z = 0.0f;
        D_00241410.w = 1.0f;
        INIT_DECAY(D_00241420, -(0.3333333432674408f * STEP))
        INIT_DECAY(D_00241424, -0.32f)
        INIT_DECAY(D_00241428, -0.06f)
        INIT_DECAY(D_0024142C, -0.32f)
        INIT_DECAY(D_00241430, -0.32f)
        INIT_DECAY(D_00241434, -2.0f)
        INIT_DECAY(D_00241438, -1.4f)
        INIT_DECAY(D_0024143C, -(2.0f * STEP))
        INIT_DECAY(D_00241440, -STEP)
        INIT_DECAY(D_00241444, -0.32f)
        INIT_DECAY(D_00241448, -(0.5f * STEP))
        INIT_DECAY(D_0024144C, -(0.1666666716337204f * STEP))
        INIT_DECAY(D_00241450, -0.04f)
        INIT_DECAY(D_00241454, -0.32f)
        INIT_DECAY(D_00241458, -(1.3333333730697632f * STEP))
        INIT_DECAY(D_0024145C, -2.0f)
        INIT_DECAY(D_00241460, -1.4f)
        INIT_DECAY(D_00241464, -(2.0f * STEP))
        INIT_DECAY(D_00241468, -STEP)
        INIT_DECAY(D_0024146C, -(0.6666666865348816f * STEP))
    }
}
