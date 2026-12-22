/* RAC5 role
 * Symbol: func_011498
 * Name: InitDecayFactors
 * Kind: descriptive
 * Subsystem: Level 01 / Start-up initialisation
 * Confidence: high
 * Behavior: Runs only when called with a nonzero first argument and the
 *   default priority 0xFFFF. It sets a four-float value to (0, 0, 0, 1) and
 *   fills twenty consecutive globals with exp of fixed negative rates.
 * Evidence: Its only caller passes 1 and 0xFFFF, the form of a
 *   compiler-generated file initialiser; expf is the only call and the results
 *   go to D_001321A0 through D_001321EC. Which systems read the factors is
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x011498; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x011498 */
typedef struct {
    float x, y, z, w;
} Vec4;

extern Vec4 D_00132190;
extern float D_001321A0;
extern float D_001321A4;
extern float D_001321A8;
extern float D_001321AC;
extern float D_001321B0;
extern float D_001321B4;
extern float D_001321B8;
extern float D_001321BC;
extern float D_001321C0;
extern float D_001321C4;
extern float D_001321C8;
extern float D_001321CC;
extern float D_001321D0;
extern float D_001321D4;
extern float D_001321D8;
extern float D_001321DC;
extern float D_001321E0;
extern float D_001321E4;
extern float D_001321E8;
extern float D_001321EC;

extern float expf(float x);

#define INIT_DECAY(target, rate) \
    { \
        float *p = &(target); \
        *p = expf(rate); \
    }


void func_011498(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_00132190.x = 0.0f;
        D_00132190.y = 0.0f;
        D_00132190.z = 0.0f;
        D_00132190.w = 1.0f;
        INIT_DECAY(D_001321A0, -0.3333333432674408f)
        INIT_DECAY(D_001321A4, -0.2666666805744171f)
        INIT_DECAY(D_001321A8, -0.05000000447034836f)
        INIT_DECAY(D_001321AC, -0.2666666805744171f)
        INIT_DECAY(D_001321B0, -0.2666666805744171f)
        INIT_DECAY(D_001321B4, -1.6666667461395264f)
        INIT_DECAY(D_001321B8, -1.1666667461395264f)
        INIT_DECAY(D_001321BC, -2.0f)
        INIT_DECAY(D_001321C0, -1.0f)
        INIT_DECAY(D_001321C4, -0.2666666805744171f)
        INIT_DECAY(D_001321C8, -0.5f)
        INIT_DECAY(D_001321CC, -0.1666666716337204f)
        INIT_DECAY(D_001321D0, -0.03333333507180214f)
        INIT_DECAY(D_001321D4, -0.2666666805744171f)
        INIT_DECAY(D_001321D8, -1.3333333730697632f)
        INIT_DECAY(D_001321DC, -1.6666667461395264f)
        INIT_DECAY(D_001321E0, -1.1666667461395264f)
        INIT_DECAY(D_001321E4, -2.0f)
        INIT_DECAY(D_001321E8, -1.0f)
        INIT_DECAY(D_001321EC, -0.6666666865348816f)
    }
}
