/* RAC5 role
 * Symbol: func_02C710
 * Name: AdvanceFrameClock
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Wrap the short clock at about 0.016667 s and advance both clocks by 1/25 s. A
 *   one-shot flag suppresses the step but the frame count still increases.
 * Evidence: func_01B710 calls this near frame start. D_00280BAC holds the step and
 *   D_00280BB0 converts it to frames by multiplying by 25.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x02C820
 */
extern unsigned char D_0023D0B4;
extern unsigned char D_0023D0B5;
extern float D_00280BA0;
extern float D_00280BA4;
extern int D_00280BA8;
extern float D_00280BAC;
extern float D_00280BB0;
extern int D_00280BB4;
extern float fmodf(float x, float y);
extern void func_02C7E8(void);
extern int func_0AD2F8(void);

void func_02C710(void)
{
    int id;

    if (D_0023D0B4 != 0)
        func_02C7E8();
    id = func_0AD2F8();
    D_00280BA4 = fmodf(D_00280BA4, 0.016666999086737633f);
    D_00280BA8 = id;
    D_00280BAC = (1.0f / 25.0f);
    if (D_0023D0B5 != 0) {
        D_0023D0B5 = 0;
        D_00280BAC = 0.0f;
    }
    D_00280BA4 = D_00280BA4 + D_00280BAC;
    D_00280BA0 = D_00280BA0 + D_00280BAC;
    D_00280BB0 = D_00280BAC * 25.0f;
    D_00280BB4 = D_00280BB4 + 1;
}
