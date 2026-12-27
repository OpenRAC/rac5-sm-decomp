/* RAC5 role
 * Symbol: func_02BD88
 * Name: AdvanceFrameClock
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Wrap the short clock at about 0.016667 s and advance both clocks by 1/25 s. A
 *   one-shot flag suppresses the step but the frame count still increases.
 * Evidence: func_01AB00 calls this near frame start. D_0024C7AC holds the step and
 *   D_0024C7B0 converts it to frames by multiplying by 25.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x02BE98
 */
extern unsigned char D_0020CBB4;
extern unsigned char D_0020CBB5;
extern float D_0024C7A0;
extern float D_0024C7A4;
extern int D_0024C7A8;
extern float D_0024C7AC;
extern float D_0024C7B0;
extern int D_0024C7B4;
extern float fmodf(float x, float y);
extern void func_02BE60(void);
extern int func_0A2780(void);

void func_02BD88(void)
{
    int id;

    if (D_0020CBB4 != 0)
        func_02BE60();
    id = func_0A2780();
    D_0024C7A4 = fmodf(D_0024C7A4, 0.016666999086737633f);
    D_0024C7A8 = id;
    D_0024C7AC = (1.0f / 25.0f);
    if (D_0020CBB5 != 0) {
        D_0020CBB5 = 0;
        D_0024C7AC = 0.0f;
    }
    D_0024C7A4 = D_0024C7A4 + D_0024C7AC;
    D_0024C7A0 = D_0024C7A0 + D_0024C7AC;
    D_0024C7B0 = D_0024C7AC * 25.0f;
    D_0024C7B4 = D_0024C7B4 + 1;
}
