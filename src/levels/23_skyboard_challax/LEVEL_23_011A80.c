/* RAC5 role
 * Symbol: func_011A80
 * Name: InitDecayFactors
 * Kind: descriptive
 * Subsystem: Level 01 / Start-up initialisation
 * Confidence: high
 * Behavior: Runs only when called with a nonzero first argument and the
 *   default priority 0xFFFF. It sets a four-float value to (0, 0, 0, 1) and
 *   fills twenty consecutive globals with exp of fixed negative rates.
 * Evidence: Its only caller passes 1 and 0xFFFF, the form of a
 *   compiler-generated file initialiser; expf is the only call and the results
 *   go to D_001F8FA0 through D_001F8FEC. Which systems read the factors is
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x011A80; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x011A80 */
typedef struct {
    float x, y, z, w;
} Vec4;

extern Vec4 D_001F8F90;
extern float D_001F8FA0;
extern float D_001F8FA4;
extern float D_001F8FA8;
extern float D_001F8FAC;
extern float D_001F8FB0;
extern float D_001F8FB4;
extern float D_001F8FB8;
extern float D_001F8FBC;
extern float D_001F8FC0;
extern float D_001F8FC4;
extern float D_001F8FC8;
extern float D_001F8FCC;
extern float D_001F8FD0;
extern float D_001F8FD4;
extern float D_001F8FD8;
extern float D_001F8FDC;
extern float D_001F8FE0;
extern float D_001F8FE4;
extern float D_001F8FE8;
extern float D_001F8FEC;

extern float expf(float x);

#define INIT_DECAY(target, rate) \
    { \
        float *p = &(target); \
        *p = expf(rate); \
    }


void func_011A80(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_001F8F90.x = 0.0f;
        D_001F8F90.y = 0.0f;
        D_001F8F90.z = 0.0f;
        D_001F8F90.w = 1.0f;
        INIT_DECAY(D_001F8FA0, -0.3333333432674408f)
        INIT_DECAY(D_001F8FA4, -0.2666666805744171f)
        INIT_DECAY(D_001F8FA8, -0.05000000447034836f)
        INIT_DECAY(D_001F8FAC, -0.2666666805744171f)
        INIT_DECAY(D_001F8FB0, -0.2666666805744171f)
        INIT_DECAY(D_001F8FB4, -1.6666667461395264f)
        INIT_DECAY(D_001F8FB8, -1.1666667461395264f)
        INIT_DECAY(D_001F8FBC, -2.0f)
        INIT_DECAY(D_001F8FC0, -1.0f)
        INIT_DECAY(D_001F8FC4, -0.2666666805744171f)
        INIT_DECAY(D_001F8FC8, -0.5f)
        INIT_DECAY(D_001F8FCC, -0.1666666716337204f)
        INIT_DECAY(D_001F8FD0, -0.03333333507180214f)
        INIT_DECAY(D_001F8FD4, -0.2666666805744171f)
        INIT_DECAY(D_001F8FD8, -1.3333333730697632f)
        INIT_DECAY(D_001F8FDC, -1.6666667461395264f)
        INIT_DECAY(D_001F8FE0, -1.1666667461395264f)
        INIT_DECAY(D_001F8FE4, -2.0f)
        INIT_DECAY(D_001F8FE8, -1.0f)
        INIT_DECAY(D_001F8FEC, -0.6666666865348816f)
    }
}
