/* RAC5 role
 * Symbol: func_02ADF8
 * Name: AdvanceFrameClock
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Wrap the short clock at about 0.016667 s and advance both clocks by 1/25 s. A
 *   one-shot flag suppresses the step but the frame count still increases.
 * Evidence: func_01A188 calls this near frame start. D_002190AC holds the step and
 *   D_002190B0 converts it to frames by multiplying by 25.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x02AF08
 */
extern unsigned char D_001DE334;
extern unsigned char D_001DE335;
extern float D_002190A0;
extern float D_002190A4;
extern int D_002190A8;
extern float D_002190AC;
extern float D_002190B0;
extern int D_002190B4;
extern float fmodf(float x, float y);
extern void func_02AED0(void);
extern int func_09FCB0(void);

void func_02ADF8(void)
{
    int id;

    if (D_001DE334 != 0)
        func_02AED0();
    id = func_09FCB0();
    D_002190A4 = fmodf(D_002190A4, 0.016666999086737633f);
    D_002190A8 = id;
    D_002190AC = (1.0f / 25.0f);
    if (D_001DE335 != 0) {
        D_001DE335 = 0;
        D_002190AC = 0.0f;
    }
    D_002190A4 = D_002190A4 + D_002190AC;
    D_002190A0 = D_002190A0 + D_002190AC;
    D_002190B0 = D_002190AC * 25.0f;
    D_002190B4 = D_002190B4 + 1;
}
