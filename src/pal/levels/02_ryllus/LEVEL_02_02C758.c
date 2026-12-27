/* RAC5 role
 * Symbol: func_02C758
 * Name: AdvanceFrameClock
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Wrap the short clock at about 0.016667 s and advance both clocks by 1/25 s. A
 *   one-shot flag suppresses the step but the frame count still increases.
 * Evidence: func_01B6F8 calls this near frame start. D_00248E2C holds the step and
 *   D_00248E30 converts it to frames by multiplying by 25.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x02C868
 */
extern unsigned char D_002091B4;
extern unsigned char D_002091B5;
extern float D_00248E20;
extern float D_00248E24;
extern int D_00248E28;
extern float D_00248E2C;
extern float D_00248E30;
extern int D_00248E34;
extern float fmodf(float x, float y);
extern void func_02C830(void);
extern int func_0A9310(void);

void func_02C758(void)
{
    int id;

    if (D_002091B4 != 0)
        func_02C830();
    id = func_0A9310();
    D_00248E24 = fmodf(D_00248E24, 0.016666999086737633f);
    D_00248E28 = id;
    D_00248E2C = (1.0f / 25.0f);
    if (D_002091B5 != 0) {
        D_002091B5 = 0;
        D_00248E2C = 0.0f;
    }
    D_00248E24 = D_00248E24 + D_00248E2C;
    D_00248E20 = D_00248E20 + D_00248E2C;
    D_00248E30 = D_00248E2C * 25.0f;
    D_00248E34 = D_00248E34 + 1;
}
