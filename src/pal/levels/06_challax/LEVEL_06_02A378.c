/* RAC5 role
 * Symbol: func_02A378
 * Name: AdvanceFrameClock
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Wrap the short clock at about 0.016667 s and advance both clocks by 1/25 s. A
 *   one-shot flag suppresses the step but the frame count still increases.
 * Evidence: func_019598 calls this near frame start. D_0021E6AC holds the step and
 *   D_0021E6B0 converts it to frames by multiplying by 25.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x02A488
 */
extern unsigned char D_001E3434;
extern unsigned char D_001E3435;
extern float D_0021E6A0;
extern float D_0021E6A4;
extern int D_0021E6A8;
extern float D_0021E6AC;
extern float D_0021E6B0;
extern int D_0021E6B4;
extern float fmodf(float x, float y);
extern void func_02A450(void);
extern int func_09D1D0(void);

void func_02A378(void)
{
    int id;

    if (D_001E3434 != 0)
        func_02A450();
    id = func_09D1D0();
    D_0021E6A4 = fmodf(D_0021E6A4, 0.016666999086737633f);
    D_0021E6A8 = id;
    D_0021E6AC = (1.0f / 25.0f);
    if (D_001E3435 != 0) {
        D_001E3435 = 0;
        D_0021E6AC = 0.0f;
    }
    D_0021E6A4 = D_0021E6A4 + D_0021E6AC;
    D_0021E6A0 = D_0021E6A0 + D_0021E6AC;
    D_0021E6B0 = D_0021E6AC * 25.0f;
    D_0021E6B4 = D_0021E6B4 + 1;
}
