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
 *   go to D_00243020 through D_0024306C. Which systems read the factors is
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x011A70; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x011A70 */
typedef struct {
    float x, y, z, w;
} Vec4;

extern Vec4 D_00243010;
extern float D_00243020;
extern float D_00243024;
extern float D_00243028;
extern float D_0024302C;
extern float D_00243030;
extern float D_00243034;
extern float D_00243038;
extern float D_0024303C;
extern float D_00243040;
extern float D_00243044;
extern float D_00243048;
extern float D_0024304C;
extern float D_00243050;
extern float D_00243054;
extern float D_00243058;
extern float D_0024305C;
extern float D_00243060;
extern float D_00243064;
extern float D_00243068;
extern float D_0024306C;

extern float expf(float x);

#define INIT_DECAY(target, rate) \
    { \
        float *p = &(target); \
        *p = expf(rate); \
    }


void func_011A70(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_00243010.x = 0.0f;
        D_00243010.y = 0.0f;
        D_00243010.z = 0.0f;
        D_00243010.w = 1.0f;
        INIT_DECAY(D_00243020, -0.3333333432674408f)
        INIT_DECAY(D_00243024, -0.2666666805744171f)
        INIT_DECAY(D_00243028, -0.05000000447034836f)
        INIT_DECAY(D_0024302C, -0.2666666805744171f)
        INIT_DECAY(D_00243030, -0.2666666805744171f)
        INIT_DECAY(D_00243034, -1.6666667461395264f)
        INIT_DECAY(D_00243038, -1.1666667461395264f)
        INIT_DECAY(D_0024303C, -2.0f)
        INIT_DECAY(D_00243040, -1.0f)
        INIT_DECAY(D_00243044, -0.2666666805744171f)
        INIT_DECAY(D_00243048, -0.5f)
        INIT_DECAY(D_0024304C, -0.1666666716337204f)
        INIT_DECAY(D_00243050, -0.03333333507180214f)
        INIT_DECAY(D_00243054, -0.2666666805744171f)
        INIT_DECAY(D_00243058, -1.3333333730697632f)
        INIT_DECAY(D_0024305C, -1.6666667461395264f)
        INIT_DECAY(D_00243060, -1.1666667461395264f)
        INIT_DECAY(D_00243064, -2.0f)
        INIT_DECAY(D_00243068, -1.0f)
        INIT_DECAY(D_0024306C, -0.6666666865348816f)
    }
}
