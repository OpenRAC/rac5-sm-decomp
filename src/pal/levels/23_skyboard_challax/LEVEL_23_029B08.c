/* RAC5 role
 * Symbol: func_029B08
 * Name: AdvanceFrameClock
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Wrap the short clock at about 0.016667 s and advance both clocks by 1/25 s. A
 *   one-shot flag suppresses the step but the frame count still increases.
 * Evidence: func_0198A8 calls this near frame start. D_001FEDAC holds the step and
 *   D_001FEDB0 converts it to frames by multiplying by 25.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x029BB8
 */
extern unsigned char D_001C7934;
extern unsigned char D_001C7935;
extern float D_001FEDA0;
extern float D_001FEDA4;
extern int D_001FEDA8;
extern float D_001FEDAC;
extern float D_001FEDB0;
extern int D_001FEDB4;
extern float fmodf(float x, float y);
extern void func_029BE0(void);
extern int func_099740(void);

void func_029B08(void)
{
    int id;

    if (D_001C7934 != 0)
        func_029BE0();
    id = func_099740();
    D_001FEDA4 = fmodf(D_001FEDA4, 0.016666999086737633f);
    D_001FEDA8 = id;
    D_001FEDAC = (1.0f / 25.0f);
    if (D_001C7935 != 0) {
        D_001C7935 = 0;
        D_001FEDAC = 0.0f;
    }
    D_001FEDA4 = D_001FEDA4 + D_001FEDAC;
    D_001FEDA0 = D_001FEDA0 + D_001FEDAC;
    D_001FEDB0 = D_001FEDAC * 25.0f;
    D_001FEDB4 = D_001FEDB4 + 1;
}
