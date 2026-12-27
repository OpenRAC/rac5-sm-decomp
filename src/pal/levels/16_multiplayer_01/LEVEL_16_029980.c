/* RAC5 role
 * Symbol: func_029980
 * Name: AdvanceFrameClock
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Wrap the short clock at about 0.016667 s and advance both clocks by 1/25 s. A
 *   one-shot flag suppresses the step but the frame count still increases.
 * Evidence: func_019168 calls this near frame start. D_001E062C holds the step and
 *   D_001E0630 converts it to frames by multiplying by 25.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x029A60
 */
extern unsigned char D_001A2064;
extern unsigned char D_001A2065;
extern float D_001E0620;
extern float D_001E0624;
extern int D_001E0628;
extern float D_001E062C;
extern float D_001E0630;
extern int D_001E0634;
extern float fmodf(float x, float y);
extern void func_029A68(void);
extern int func_091C60(void);

void func_029980(void)
{
    int id;

    if (D_001A2064 != 0)
        func_029A68();
    id = func_091C60();
    D_001E0624 = fmodf(D_001E0624, 0.016666999086737633f);
    D_001E0628 = id;
    D_001E062C = (1.0f / 25.0f);
    if (D_001A2065 != 0) {
        D_001A2065 = 0;
        D_001E062C = 0.0f;
    }
    D_001E0624 = D_001E0624 + D_001E062C;
    D_001E0620 = D_001E0620 + D_001E062C;
    D_001E0630 = D_001E062C * 25.0f;
    D_001E0634 = D_001E0634 + 1;
}
