/* RAC5 role
 * Symbol: func_025708
 * Name: AdvanceFrameClock
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Wrap the short clock at about 0.016667 s and advance both clocks by 1/25 s. A
 *   one-shot flag suppresses the step but the frame count still increases.
 * Evidence: func_016F80 calls this near frame start. D_00179AAC holds the step and
 *   D_00179AB0 converts it to frames by multiplying by 25.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x025788
 */
extern unsigned char D_001491B4;
extern unsigned char D_001491B5;
extern float D_00179AA0;
extern float D_00179AA4;
extern int D_00179AA8;
extern float D_00179AAC;
extern float D_00179AB0;
extern int D_00179AB4;
extern float fmodf(float x, float y);
extern void func_0257E0(void);
extern int func_0832F8(void);

void func_025708(void)
{
    int id;

    if (D_001491B4 != 0)
        func_0257E0();
    id = func_0832F8();
    D_00179AA4 = fmodf(D_00179AA4, 0.016666999086737633f);
    D_00179AA8 = id;
    D_00179AAC = (1.0f / 25.0f);
    if (D_001491B5 != 0) {
        D_001491B5 = 0;
        D_00179AAC = 0.0f;
    }
    D_00179AA4 = D_00179AA4 + D_00179AAC;
    D_00179AA0 = D_00179AA0 + D_00179AAC;
    D_00179AB0 = D_00179AAC * 25.0f;
    D_00179AB4 = D_00179AB4 + 1;
}
