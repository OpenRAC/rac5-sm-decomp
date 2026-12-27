/* RAC5 role
 * Symbol: func_026528
 * Name: AdvanceFrameClock
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Wrap the short clock at about 0.016667 s and advance both clocks by 1/25 s. A
 *   one-shot flag suppresses the step but the frame count still increases.
 * Evidence: func_0173B0 calls this near frame start. D_0018352C holds the step and
 *   D_00183530 converts it to frames by multiplying by 25.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0265D8
 */
extern unsigned char D_001538B4;
extern unsigned char D_001538B5;
extern float D_00183520;
extern float D_00183524;
extern int D_00183528;
extern float D_0018352C;
extern float D_00183530;
extern int D_00183534;
extern float fmodf(float x, float y);
extern void func_026600(void);
extern int func_091010(void);

void func_026528(void)
{
    int id;

    if (D_001538B4 != 0)
        func_026600();
    id = func_091010();
    D_00183524 = fmodf(D_00183524, 0.016666999086737633f);
    D_00183528 = id;
    D_0018352C = (1.0f / 25.0f);
    if (D_001538B5 != 0) {
        D_001538B5 = 0;
        D_0018352C = 0.0f;
    }
    D_00183524 = D_00183524 + D_0018352C;
    D_00183520 = D_00183520 + D_0018352C;
    D_00183530 = D_0018352C * 25.0f;
    D_00183534 = D_00183534 + 1;
}
