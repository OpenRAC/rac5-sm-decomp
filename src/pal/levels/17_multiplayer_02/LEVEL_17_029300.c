/* RAC5 role
 * Symbol: func_029300
 * Name: AdvanceFrameClock
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Wrap the short clock at about 0.016667 s and advance both clocks by 1/25 s. A
 *   one-shot flag suppresses the step but the frame count still increases.
 * Evidence: func_018AE8 calls this near frame start. D_001D192C holds the step and
 *   D_001D1930 converts it to frames by multiplying by 25.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0293E0
 */
extern unsigned char D_00195664;
extern unsigned char D_00195665;
extern float D_001D1920;
extern float D_001D1924;
extern int D_001D1928;
extern float D_001D192C;
extern float D_001D1930;
extern int D_001D1934;
extern float fmodf(float x, float y);
extern void func_0293E8(void);
extern int func_091158(void);

void func_029300(void)
{
    int id;

    if (D_00195664 != 0)
        func_0293E8();
    id = func_091158();
    D_001D1924 = fmodf(D_001D1924, 0.016666999086737633f);
    D_001D1928 = id;
    D_001D192C = (1.0f / 25.0f);
    if (D_00195665 != 0) {
        D_00195665 = 0;
        D_001D192C = 0.0f;
    }
    D_001D1924 = D_001D1924 + D_001D192C;
    D_001D1920 = D_001D1920 + D_001D192C;
    D_001D1930 = D_001D192C * 25.0f;
    D_001D1934 = D_001D1934 + 1;
}
