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
 *   go to D_00217820 through D_0021786C. Which systems read the factors is
 *   unknown.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x011AD8
 */

/* LEVEL_05.REL:0x011AD8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z, w;
} Vec4;

extern Vec4 D_00217810;
extern float D_00217820;
extern float D_00217824;
extern float D_00217828;
extern float D_0021782C;
extern float D_00217830;
extern float D_00217834;
extern float D_00217838;
extern float D_0021783C;
extern float D_00217840;
extern float D_00217844;
extern float D_00217848;
extern float D_0021784C;
extern float D_00217850;
extern float D_00217854;
extern float D_00217858;
extern float D_0021785C;
extern float D_00217860;
extern float D_00217864;
extern float D_00217868;
extern float D_0021786C;

extern float expf(float x);

#define INIT_DECAY(target, rate) \
    { \
        float *p = &(target); \
        *p = expf(rate); \
    }


void func_011A88(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_00217810.x = 0.0f;
        D_00217810.y = 0.0f;
        D_00217810.z = 0.0f;
        D_00217810.w = 1.0f;
        INIT_DECAY(D_00217820, -(0.3333333432674408f * STEP))
        INIT_DECAY(D_00217824, -0.32f)
        INIT_DECAY(D_00217828, -0.06f)
        INIT_DECAY(D_0021782C, -0.32f)
        INIT_DECAY(D_00217830, -0.32f)
        INIT_DECAY(D_00217834, -2.0f)
        INIT_DECAY(D_00217838, -1.4f)
        INIT_DECAY(D_0021783C, -(2.0f * STEP))
        INIT_DECAY(D_00217840, -STEP)
        INIT_DECAY(D_00217844, -0.32f)
        INIT_DECAY(D_00217848, -(0.5f * STEP))
        INIT_DECAY(D_0021784C, -(0.1666666716337204f * STEP))
        INIT_DECAY(D_00217850, -0.04f)
        INIT_DECAY(D_00217854, -0.32f)
        INIT_DECAY(D_00217858, -(1.3333333730697632f * STEP))
        INIT_DECAY(D_0021785C, -2.0f)
        INIT_DECAY(D_00217860, -1.4f)
        INIT_DECAY(D_00217864, -(2.0f * STEP))
        INIT_DECAY(D_00217868, -STEP)
        INIT_DECAY(D_0021786C, -(0.6666666865348816f * STEP))
    }
}
