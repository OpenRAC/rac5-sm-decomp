/* RAC5 role
 * Symbol: func_02BF98
 * Name: AdvanceFrameClock
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Wrap the short clock at about 0.016667 s and advance both clocks by 1/25 s. A
 *   one-shot flag suppresses the step but the frame count still increases.
 * Evidence: func_01AD98 calls this near frame start. D_0023192C holds the step and
 *   D_00231930 converts it to frames by multiplying by 25.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x02C0A8
 */
extern unsigned char D_001F4534;
extern unsigned char D_001F4535;
extern float D_00231920;
extern float D_00231924;
extern int D_00231928;
extern float D_0023192C;
extern float D_00231930;
extern int D_00231934;
extern float fmodf(float x, float y);
extern void func_02C070(void);
extern int func_0A2A00(void);

void func_02BF98(void)
{
    int id;

    if (D_001F4534 != 0)
        func_02C070();
    id = func_0A2A00();
    D_00231924 = fmodf(D_00231924, 0.016666999086737633f);
    D_00231928 = id;
    D_0023192C = (1.0f / 25.0f);
    if (D_001F4535 != 0) {
        D_001F4535 = 0;
        D_0023192C = 0.0f;
    }
    D_00231924 = D_00231924 + D_0023192C;
    D_00231920 = D_00231920 + D_0023192C;
    D_00231930 = D_0023192C * 25.0f;
    D_00231934 = D_00231934 + 1;
}
