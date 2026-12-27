/* RAC5 role
 * Symbol: func_026488
 * Name: AdvanceFrameClock
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Wrap the short clock at about 0.016667 s and advance both clocks by 1/25 s. A
 *   one-shot flag suppresses the step but the frame count still increases.
 * Evidence: func_016F20 calls this near frame start. D_00137FAC holds the step and
 *   D_00137FB0 converts it to frames by multiplying by 25.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x026508
 */
extern unsigned char D_00104744;
extern unsigned char D_00104745;
extern float D_00137FA0;
extern float D_00137FA4;
extern int D_00137FA8;
extern float D_00137FAC;
extern float D_00137FB0;
extern int D_00137FB4;
extern float fmodf(float x, float y);
extern void func_026570(void);
extern int func_07C358(void);

void func_026488(void)
{
    int id;

    if (D_00104744 != 0)
        func_026570();
    id = func_07C358();
    D_00137FA4 = fmodf(D_00137FA4, 0.016666999086737633f);
    D_00137FA8 = id;
    D_00137FAC = (1.0f / 25.0f);
    if (D_00104745 != 0) {
        D_00104745 = 0;
        D_00137FAC = 0.0f;
    }
    D_00137FA4 = D_00137FA4 + D_00137FAC;
    D_00137FA0 = D_00137FA0 + D_00137FAC;
    D_00137FB0 = D_00137FAC * 25.0f;
    D_00137FB4 = D_00137FB4 + 1;
}
