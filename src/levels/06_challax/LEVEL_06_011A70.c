/* RAC5 role
 * Symbol: func_011A70
 * Name: InitDecayFactors
 * Kind: descriptive
 * Subsystem: Level 01 / Start-up initialisation
 * Confidence: high
 * Behavior: Runs only when called with a nonzero first argument and the
 *   default priority 0xFFFF. It sets a four-float value to (0, 0, 0, 1) and
 *   fills twenty consecutive globals with exp of fixed negative rates.
 * Evidence: Its only caller passes 1 and 0xFFFF, the form of a
 *   compiler-generated file initialiser; expf is the only call and the results
 *   go to D_002188A0 through D_002188EC. Which systems read the factors is
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x011A70; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x011A70 */
typedef struct {
    float x, y, z, w;
} Vec4;

extern Vec4 D_00218890;
extern float D_002188A0;
extern float D_002188A4;
extern float D_002188A8;
extern float D_002188AC;
extern float D_002188B0;
extern float D_002188B4;
extern float D_002188B8;
extern float D_002188BC;
extern float D_002188C0;
extern float D_002188C4;
extern float D_002188C8;
extern float D_002188CC;
extern float D_002188D0;
extern float D_002188D4;
extern float D_002188D8;
extern float D_002188DC;
extern float D_002188E0;
extern float D_002188E4;
extern float D_002188E8;
extern float D_002188EC;

extern float expf(float x);

#define INIT_DECAY(target, rate) \
    { \
        float *p = &(target); \
        *p = expf(rate); \
    }


void func_011A70(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_00218890.x = 0.0f;
        D_00218890.y = 0.0f;
        D_00218890.z = 0.0f;
        D_00218890.w = 1.0f;
        INIT_DECAY(D_002188A0, -0.3333333432674408f)
        INIT_DECAY(D_002188A4, -0.2666666805744171f)
        INIT_DECAY(D_002188A8, -0.05000000447034836f)
        INIT_DECAY(D_002188AC, -0.2666666805744171f)
        INIT_DECAY(D_002188B0, -0.2666666805744171f)
        INIT_DECAY(D_002188B4, -1.6666667461395264f)
        INIT_DECAY(D_002188B8, -1.1666667461395264f)
        INIT_DECAY(D_002188BC, -2.0f)
        INIT_DECAY(D_002188C0, -1.0f)
        INIT_DECAY(D_002188C4, -0.2666666805744171f)
        INIT_DECAY(D_002188C8, -0.5f)
        INIT_DECAY(D_002188CC, -0.1666666716337204f)
        INIT_DECAY(D_002188D0, -0.03333333507180214f)
        INIT_DECAY(D_002188D4, -0.2666666805744171f)
        INIT_DECAY(D_002188D8, -1.3333333730697632f)
        INIT_DECAY(D_002188DC, -1.6666667461395264f)
        INIT_DECAY(D_002188E0, -1.1666667461395264f)
        INIT_DECAY(D_002188E4, -2.0f)
        INIT_DECAY(D_002188E8, -1.0f)
        INIT_DECAY(D_002188EC, -0.6666666865348816f)
    }
}
