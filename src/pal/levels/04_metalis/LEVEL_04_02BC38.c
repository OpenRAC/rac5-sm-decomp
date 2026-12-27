/* RAC5 role
 * Symbol: func_02BC38
 * Name: AdvanceFrameClock
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Wrap the short clock at about 0.016667 s and advance both clocks by 1/25 s. A
 *   one-shot flag suppresses the step but the frame count still increases.
 * Evidence: func_01AA18 calls this near frame start. D_0024C12C holds the step and
 *   D_0024C130 converts it to frames by multiplying by 25.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x02BD48
 */
extern unsigned char D_0020D6B4;
extern unsigned char D_0020D6B5;
extern float D_0024C120;
extern float D_0024C124;
extern int D_0024C128;
extern float D_0024C12C;
extern float D_0024C130;
extern int D_0024C134;
extern float fmodf(float x, float y);
extern void func_02BD10(void);
extern int func_0A7C10(void);

void func_02BC38(void)
{
    int id;

    if (D_0020D6B4 != 0)
        func_02BD10();
    id = func_0A7C10();
    D_0024C124 = fmodf(D_0024C124, 0.016666999086737633f);
    D_0024C128 = id;
    D_0024C12C = (1.0f / 25.0f);
    if (D_0020D6B5 != 0) {
        D_0020D6B5 = 0;
        D_0024C12C = 0.0f;
    }
    D_0024C124 = D_0024C124 + D_0024C12C;
    D_0024C120 = D_0024C120 + D_0024C12C;
    D_0024C130 = D_0024C12C * 25.0f;
    D_0024C134 = D_0024C134 + 1;
}
