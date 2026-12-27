/* RAC5 role
 * Symbol: func_0294D8
 * Name: AdvanceFrameClock
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Wrap the short clock at about 0.016667 s and advance both clocks by 1/25 s. A
 *   one-shot flag suppresses the step but the frame count still increases.
 * Evidence: func_019388 calls this near frame start. D_001FD82C holds the step and
 *   D_001FD830 converts it to frames by multiplying by 25.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x029588
 */
extern unsigned char D_001C51B4;
extern unsigned char D_001C51B5;
extern float D_001FD820;
extern float D_001FD824;
extern int D_001FD828;
extern float D_001FD82C;
extern float D_001FD830;
extern int D_001FD834;
extern float fmodf(float x, float y);
extern void func_0295B0(void);
extern int func_09C278(void);

void func_0294D8(void)
{
    int id;

    if (D_001C51B4 != 0)
        func_0295B0();
    id = func_09C278();
    D_001FD824 = fmodf(D_001FD824, 0.016666999086737633f);
    D_001FD828 = id;
    D_001FD82C = (1.0f / 25.0f);
    if (D_001C51B5 != 0) {
        D_001C51B5 = 0;
        D_001FD82C = 0.0f;
    }
    D_001FD824 = D_001FD824 + D_001FD82C;
    D_001FD820 = D_001FD820 + D_001FD82C;
    D_001FD830 = D_001FD82C * 25.0f;
    D_001FD834 = D_001FD834 + 1;
}
