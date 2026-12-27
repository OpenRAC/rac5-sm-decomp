/* RAC5 role
 * Symbol: func_028F30
 * Name: AdvanceFrameClock
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Wrap the short clock at about 0.016667 s and advance both clocks by 1/25 s. A
 *   one-shot flag suppresses the step but the frame count still increases.
 * Evidence: func_0187B0 calls this near frame start. D_001E09AC holds the step and
 *   D_001E09B0 converts it to frames by multiplying by 25.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x029010
 */
extern unsigned char D_001A34E4;
extern unsigned char D_001A34E5;
extern float D_001E09A0;
extern float D_001E09A4;
extern int D_001E09A8;
extern float D_001E09AC;
extern float D_001E09B0;
extern int D_001E09B4;
extern float fmodf(float x, float y);
extern void func_029018(void);
extern int func_090C70(void);

void func_028F30(void)
{
    int id;

    if (D_001A34E4 != 0)
        func_029018();
    id = func_090C70();
    D_001E09A4 = fmodf(D_001E09A4, 0.016666999086737633f);
    D_001E09A8 = id;
    D_001E09AC = (1.0f / 25.0f);
    if (D_001A34E5 != 0) {
        D_001A34E5 = 0;
        D_001E09AC = 0.0f;
    }
    D_001E09A4 = D_001E09A4 + D_001E09AC;
    D_001E09A0 = D_001E09A0 + D_001E09AC;
    D_001E09B0 = D_001E09AC * 25.0f;
    D_001E09B4 = D_001E09B4 + 1;
}
