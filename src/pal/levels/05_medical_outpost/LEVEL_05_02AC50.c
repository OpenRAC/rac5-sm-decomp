/* RAC5 role
 * Symbol: func_02AC50
 * Name: AdvanceFrameClock
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Wrap the short clock at about 0.016667 s and advance both clocks by 1/25 s. A
 *   one-shot flag suppresses the step but the frame count still increases.
 * Evidence: func_01A330 calls this near frame start. D_0021D62C holds the step and
 *   D_0021D630 converts it to frames by multiplying by 25.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x02AD60
 */
extern unsigned char D_001E38B4;
extern unsigned char D_001E38B5;
extern float D_0021D620;
extern float D_0021D624;
extern int D_0021D628;
extern float D_0021D62C;
extern float D_0021D630;
extern int D_0021D634;
extern float fmodf(float x, float y);
extern void func_02AD28(void);
extern int func_0A0FC0(void);

void func_02AC50(void)
{
    int id;

    if (D_001E38B4 != 0)
        func_02AD28();
    id = func_0A0FC0();
    D_0021D624 = fmodf(D_0021D624, 0.016666999086737633f);
    D_0021D628 = id;
    D_0021D62C = (1.0f / 25.0f);
    if (D_001E38B5 != 0) {
        D_001E38B5 = 0;
        D_0021D62C = 0.0f;
    }
    D_0021D624 = D_0021D624 + D_0021D62C;
    D_0021D620 = D_0021D620 + D_0021D62C;
    D_0021D630 = D_0021D62C * 25.0f;
    D_0021D634 = D_0021D634 + 1;
}
