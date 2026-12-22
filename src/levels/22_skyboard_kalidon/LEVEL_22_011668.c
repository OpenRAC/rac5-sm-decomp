/* RAC5 role
 * Symbol: func_011668
 * Name: InitDecayFactors
 * Kind: descriptive
 * Subsystem: Level 01 / Start-up initialisation
 * Confidence: high
 * Behavior: Runs only when called with a nonzero first argument and the
 *   default priority 0xFFFF. It sets a four-float value to (0, 0, 0, 1) and
 *   fills twenty consecutive globals with exp of fixed negative rates.
 * Evidence: Its only caller passes 1 and 0xFFFF, the form of a
 *   compiler-generated file initialiser; expf is the only call and the results
 *   go to D_0017D720 through D_0017D76C. Which systems read the factors is
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x011668; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x011668 */
typedef struct {
    float x, y, z, w;
} Vec4;

extern Vec4 D_0017D710;
extern float D_0017D720;
extern float D_0017D724;
extern float D_0017D728;
extern float D_0017D72C;
extern float D_0017D730;
extern float D_0017D734;
extern float D_0017D738;
extern float D_0017D73C;
extern float D_0017D740;
extern float D_0017D744;
extern float D_0017D748;
extern float D_0017D74C;
extern float D_0017D750;
extern float D_0017D754;
extern float D_0017D758;
extern float D_0017D75C;
extern float D_0017D760;
extern float D_0017D764;
extern float D_0017D768;
extern float D_0017D76C;

extern float expf(float x);

#define INIT_DECAY(target, rate) \
    { \
        float *p = &(target); \
        *p = expf(rate); \
    }


void func_011668(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_0017D710.x = 0.0f;
        D_0017D710.y = 0.0f;
        D_0017D710.z = 0.0f;
        D_0017D710.w = 1.0f;
        INIT_DECAY(D_0017D720, -0.3333333432674408f)
        INIT_DECAY(D_0017D724, -0.2666666805744171f)
        INIT_DECAY(D_0017D728, -0.05000000447034836f)
        INIT_DECAY(D_0017D72C, -0.2666666805744171f)
        INIT_DECAY(D_0017D730, -0.2666666805744171f)
        INIT_DECAY(D_0017D734, -1.6666667461395264f)
        INIT_DECAY(D_0017D738, -1.1666667461395264f)
        INIT_DECAY(D_0017D73C, -2.0f)
        INIT_DECAY(D_0017D740, -1.0f)
        INIT_DECAY(D_0017D744, -0.2666666805744171f)
        INIT_DECAY(D_0017D748, -0.5f)
        INIT_DECAY(D_0017D74C, -0.1666666716337204f)
        INIT_DECAY(D_0017D750, -0.03333333507180214f)
        INIT_DECAY(D_0017D754, -0.2666666805744171f)
        INIT_DECAY(D_0017D758, -1.3333333730697632f)
        INIT_DECAY(D_0017D75C, -1.6666667461395264f)
        INIT_DECAY(D_0017D760, -1.1666667461395264f)
        INIT_DECAY(D_0017D764, -2.0f)
        INIT_DECAY(D_0017D768, -1.0f)
        INIT_DECAY(D_0017D76C, -0.6666666865348816f)
    }
}
