/* RAC5 role
 * Symbol: func_011830
 * Name: InitDecayFactors
 * Kind: descriptive
 * Subsystem: Level 01 / Start-up initialisation
 * Confidence: high
 * Behavior: Runs only when called with a nonzero first argument and the
 *   default priority 0xFFFF. It sets a four-float value to (0, 0, 0, 1) and
 *   fills twenty consecutive globals with exp of fixed negative rates.
 * Evidence: Its only caller passes 1 and 0xFFFF, the form of a
 *   compiler-generated file initialiser; expf is the only call and the results
 *   go to D_00234F20 through D_00234F6C. Which systems read the factors is
 *   unknown.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x011880
 */

/* LEVEL_10.REL:0x011880 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z, w;
} Vec4;

extern Vec4 D_00234F10;
extern float D_00234F20;
extern float D_00234F24;
extern float D_00234F28;
extern float D_00234F2C;
extern float D_00234F30;
extern float D_00234F34;
extern float D_00234F38;
extern float D_00234F3C;
extern float D_00234F40;
extern float D_00234F44;
extern float D_00234F48;
extern float D_00234F4C;
extern float D_00234F50;
extern float D_00234F54;
extern float D_00234F58;
extern float D_00234F5C;
extern float D_00234F60;
extern float D_00234F64;
extern float D_00234F68;
extern float D_00234F6C;

extern float expf(float x);

#define INIT_DECAY(target, rate) \
    { \
        float *p = &(target); \
        *p = expf(rate); \
    }


void func_011830(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_00234F10.x = 0.0f;
        D_00234F10.y = 0.0f;
        D_00234F10.z = 0.0f;
        D_00234F10.w = 1.0f;
        INIT_DECAY(D_00234F20, -(0.3333333432674408f * STEP))
        INIT_DECAY(D_00234F24, -0.32f)
        INIT_DECAY(D_00234F28, -0.06f)
        INIT_DECAY(D_00234F2C, -0.32f)
        INIT_DECAY(D_00234F30, -0.32f)
        INIT_DECAY(D_00234F34, -2.0f)
        INIT_DECAY(D_00234F38, -1.4f)
        INIT_DECAY(D_00234F3C, -(2.0f * STEP))
        INIT_DECAY(D_00234F40, -STEP)
        INIT_DECAY(D_00234F44, -0.32f)
        INIT_DECAY(D_00234F48, -(0.5f * STEP))
        INIT_DECAY(D_00234F4C, -(0.1666666716337204f * STEP))
        INIT_DECAY(D_00234F50, -0.04f)
        INIT_DECAY(D_00234F54, -0.32f)
        INIT_DECAY(D_00234F58, -(1.3333333730697632f * STEP))
        INIT_DECAY(D_00234F5C, -2.0f)
        INIT_DECAY(D_00234F60, -1.4f)
        INIT_DECAY(D_00234F64, -(2.0f * STEP))
        INIT_DECAY(D_00234F68, -STEP)
        INIT_DECAY(D_00234F6C, -(0.6666666865348816f * STEP))
    }
}
