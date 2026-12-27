/* RAC5 role
 * Symbol: func_029728
 * Name: AdvanceFrameClock
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Wrap the short clock at about 0.016667 s and advance both clocks by 1/25 s. A
 *   one-shot flag suppresses the step but the frame count still increases.
 * Evidence: func_018E68 calls this near frame start. D_001E07AC holds the step and
 *   D_001E07B0 converts it to frames by multiplying by 25.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x029808
 */
extern unsigned char D_001A31E4;
extern unsigned char D_001A31E5;
extern float D_001E07A0;
extern float D_001E07A4;
extern int D_001E07A8;
extern float D_001E07AC;
extern float D_001E07B0;
extern int D_001E07B4;
extern float fmodf(float x, float y);
extern void func_029810(void);
extern int func_0914F0(void);

void func_029728(void)
{
    int id;

    if (D_001A31E4 != 0)
        func_029810();
    id = func_0914F0();
    D_001E07A4 = fmodf(D_001E07A4, 0.016666999086737633f);
    D_001E07A8 = id;
    D_001E07AC = (1.0f / 25.0f);
    if (D_001A31E5 != 0) {
        D_001A31E5 = 0;
        D_001E07AC = 0.0f;
    }
    D_001E07A4 = D_001E07A4 + D_001E07AC;
    D_001E07A0 = D_001E07A0 + D_001E07AC;
    D_001E07B0 = D_001E07AC * 25.0f;
    D_001E07B4 = D_001E07B4 + 1;
}
