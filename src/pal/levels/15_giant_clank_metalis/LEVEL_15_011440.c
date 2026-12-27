/* RAC5 role
 * Symbol: func_011440
 * Name: InitDecayFactors
 * Kind: descriptive
 * Subsystem: Level 01 / Start-up initialisation
 * Confidence: high
 * Behavior: Runs only when called with a nonzero first argument and the
 *   default priority 0xFFFF. It sets a four-float value to (0, 0, 0, 1) and
 *   fills twenty consecutive globals with exp of fixed negative rates.
 * Evidence: Its only caller passes 1 and 0xFFFF, the form of a
 *   compiler-generated file initialiser; expf is the only call and the results
 *   go to D_00173CA0 through D_00173CEC. Which systems read the factors is
 *   unknown.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x011460
 */

/* LEVEL_15.REL:0x011460 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z, w;
} Vec4;

extern Vec4 D_00173C90;
extern float D_00173CA0;
extern float D_00173CA4;
extern float D_00173CA8;
extern float D_00173CAC;
extern float D_00173CB0;
extern float D_00173CB4;
extern float D_00173CB8;
extern float D_00173CBC;
extern float D_00173CC0;
extern float D_00173CC4;
extern float D_00173CC8;
extern float D_00173CCC;
extern float D_00173CD0;
extern float D_00173CD4;
extern float D_00173CD8;
extern float D_00173CDC;
extern float D_00173CE0;
extern float D_00173CE4;
extern float D_00173CE8;
extern float D_00173CEC;

extern float expf(float x);

#define INIT_DECAY(target, rate) \
    { \
        float *p = &(target); \
        *p = expf(rate); \
    }


void func_011440(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_00173C90.x = 0.0f;
        D_00173C90.y = 0.0f;
        D_00173C90.z = 0.0f;
        D_00173C90.w = 1.0f;
        INIT_DECAY(D_00173CA0, -(0.3333333432674408f * STEP))
        INIT_DECAY(D_00173CA4, -0.32f)
        INIT_DECAY(D_00173CA8, -0.06f)
        INIT_DECAY(D_00173CAC, -0.32f)
        INIT_DECAY(D_00173CB0, -0.32f)
        INIT_DECAY(D_00173CB4, -2.0f)
        INIT_DECAY(D_00173CB8, -1.4f)
        INIT_DECAY(D_00173CBC, -(2.0f * STEP))
        INIT_DECAY(D_00173CC0, -STEP)
        INIT_DECAY(D_00173CC4, -0.32f)
        INIT_DECAY(D_00173CC8, -(0.5f * STEP))
        INIT_DECAY(D_00173CCC, -(0.1666666716337204f * STEP))
        INIT_DECAY(D_00173CD0, -0.04f)
        INIT_DECAY(D_00173CD4, -0.32f)
        INIT_DECAY(D_00173CD8, -(1.3333333730697632f * STEP))
        INIT_DECAY(D_00173CDC, -2.0f)
        INIT_DECAY(D_00173CE0, -1.4f)
        INIT_DECAY(D_00173CE4, -(2.0f * STEP))
        INIT_DECAY(D_00173CE8, -STEP)
        INIT_DECAY(D_00173CEC, -(0.6666666865348816f * STEP))
    }
}
