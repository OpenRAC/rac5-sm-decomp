/* RAC5 role
 * Symbol: func_02C2D0
 * Name: AdvanceFrameClock
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Wrap the short clock at about 0.016667 s and advance both clocks by 1/25 s. A
 *   one-shot flag suppresses the step but the frame count still increases.
 * Evidence: func_01B458 calls this near frame start. D_0024722C holds the step and
 *   D_00247230 converts it to frames by multiplying by 25.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x02C3E0
 */
extern unsigned char D_00208834;
extern unsigned char D_00208835;
extern float D_00247220;
extern float D_00247224;
extern int D_00247228;
extern float D_0024722C;
extern float D_00247230;
extern int D_00247234;
extern float fmodf(float x, float y);
extern void func_02C3A8(void);
extern int func_0A4A00(void);

void func_02C2D0(void)
{
    int id;

    if (D_00208834 != 0)
        func_02C3A8();
    id = func_0A4A00();
    D_00247224 = fmodf(D_00247224, 0.016666999086737633f);
    D_00247228 = id;
    D_0024722C = (1.0f / 25.0f);
    if (D_00208835 != 0) {
        D_00208835 = 0;
        D_0024722C = 0.0f;
    }
    D_00247224 = D_00247224 + D_0024722C;
    D_00247220 = D_00247220 + D_0024722C;
    D_00247230 = D_0024722C * 25.0f;
    D_00247234 = D_00247234 + 1;
}
