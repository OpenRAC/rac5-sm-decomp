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
 *   go to D_001DA820 through D_001DA86C. Which systems read the factors is
 *   unknown.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0114F8
 */

/* LEVEL_16.REL:0x0114F8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z, w;
} Vec4;

extern Vec4 D_001DA810;
extern float D_001DA820;
extern float D_001DA824;
extern float D_001DA828;
extern float D_001DA82C;
extern float D_001DA830;
extern float D_001DA834;
extern float D_001DA838;
extern float D_001DA83C;
extern float D_001DA840;
extern float D_001DA844;
extern float D_001DA848;
extern float D_001DA84C;
extern float D_001DA850;
extern float D_001DA854;
extern float D_001DA858;
extern float D_001DA85C;
extern float D_001DA860;
extern float D_001DA864;
extern float D_001DA868;
extern float D_001DA86C;

extern float expf(float x);

#define INIT_DECAY(target, rate) \
    { \
        float *p = &(target); \
        *p = expf(rate); \
    }


void func_0114D8(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_001DA810.x = 0.0f;
        D_001DA810.y = 0.0f;
        D_001DA810.z = 0.0f;
        D_001DA810.w = 1.0f;
        INIT_DECAY(D_001DA820, -(0.3333333432674408f * STEP))
        INIT_DECAY(D_001DA824, -0.32f)
        INIT_DECAY(D_001DA828, -0.06f)
        INIT_DECAY(D_001DA82C, -0.32f)
        INIT_DECAY(D_001DA830, -0.32f)
        INIT_DECAY(D_001DA834, -2.0f)
        INIT_DECAY(D_001DA838, -1.4f)
        INIT_DECAY(D_001DA83C, -(2.0f * STEP))
        INIT_DECAY(D_001DA840, -STEP)
        INIT_DECAY(D_001DA844, -0.32f)
        INIT_DECAY(D_001DA848, -(0.5f * STEP))
        INIT_DECAY(D_001DA84C, -(0.1666666716337204f * STEP))
        INIT_DECAY(D_001DA850, -0.04f)
        INIT_DECAY(D_001DA854, -0.32f)
        INIT_DECAY(D_001DA858, -(1.3333333730697632f * STEP))
        INIT_DECAY(D_001DA85C, -2.0f)
        INIT_DECAY(D_001DA860, -1.4f)
        INIT_DECAY(D_001DA864, -(2.0f * STEP))
        INIT_DECAY(D_001DA868, -STEP)
        INIT_DECAY(D_001DA86C, -(0.6666666865348816f * STEP))
    }
}
