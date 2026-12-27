/* RAC5 role
 * Symbol: func_02BE20
 * Name: AdvanceFrameClock
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Wrap the short clock at about 0.016667 s and advance both clocks by 1/25 s. A
 *   one-shot flag suppresses the step but the frame count still increases.
 * Evidence: func_01A418 calls this near frame start. D_0023AD2C holds the step and
 *   D_0023AD30 converts it to frames by multiplying by 25.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x02BF30
 */
extern unsigned char D_001FD534;
extern unsigned char D_001FD535;
extern float D_0023AD20;
extern float D_0023AD24;
extern int D_0023AD28;
extern float D_0023AD2C;
extern float D_0023AD30;
extern int D_0023AD34;
extern float fmodf(float x, float y);
extern void func_02BEF8(void);
extern int func_0A3B18(void);

void func_02BE20(void)
{
    int id;

    if (D_001FD534 != 0)
        func_02BEF8();
    id = func_0A3B18();
    D_0023AD24 = fmodf(D_0023AD24, 0.016666999086737633f);
    D_0023AD28 = id;
    D_0023AD2C = (1.0f / 25.0f);
    if (D_001FD535 != 0) {
        D_001FD535 = 0;
        D_0023AD2C = 0.0f;
    }
    D_0023AD24 = D_0023AD24 + D_0023AD2C;
    D_0023AD20 = D_0023AD20 + D_0023AD2C;
    D_0023AD30 = D_0023AD2C * 25.0f;
    D_0023AD34 = D_0023AD34 + 1;
}
