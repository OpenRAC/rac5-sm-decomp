/* RAC5 role
 * Symbol: func_086168
 * Name: AdjustFramePacing
 * Kind: descriptive
 * Subsystem: Rendering / Frame control
 * Confidence: medium
 * Behavior: Track three frame rates. After warmup enable waiting if all exceed 25 and
 *   disable it if all fall below 24. The argument can force waiting.
 * Evidence: SYSTEM_EndFrame calls this before SYSTEM_SwapFrame. The rate uses 1000
 *   divided by the measured interval. A counter advance of one triggers a second call to
 *   func_0817E0.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x0867A8
 */
extern unsigned D_0014B540;
extern unsigned char D_0014B53C;
extern int D_0014B544;
extern unsigned D_001CB460[3];

extern float func_081750(void);
extern int func_13FF70(float v);
extern void func_0817E0(void);
extern int func_0817D0(void);

void func_086168(int flag)
{
    float f;
    int ok;
    int ok2;
    unsigned i;
    unsigned j;
    unsigned *p;

    f = func_081750();
    if (f > 0.01f) {
        p = &D_001CB460[D_0014B540 % 3];
        *p = func_13FF70(1000.0f / f);
    } else
        D_001CB460[D_0014B540 % 3] = 1000;
    if (D_0014B540 >= 4) {
        if (D_0014B53C) {
            ok = 0;
            for (i = 0; i < 3; i++) {
                if (D_001CB460[i] >= 24)
                    ok = 1;
            }
            if (!ok)
                D_0014B53C = 0;
        } else {
            ok2 = 1;
            for (j = 0; j < 3; j++) {
                if (D_001CB460[j] <= 25)
                    ok2 = 0;
            }
            if (ok2)
                D_0014B53C = 1;
        }
    }
    D_0014B540++;
    if (flag)
        D_0014B53C = 1;
    if (D_0014B53C) {
        func_0817E0();
        if (func_0817D0() == D_0014B544 + 1)
            func_0817E0();
        D_0014B544 = func_0817D0();
    }
}
