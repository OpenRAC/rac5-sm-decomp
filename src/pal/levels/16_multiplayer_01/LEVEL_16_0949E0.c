/* RAC5 role
 * Symbol: func_0949E0
 * Name: AdjustFramePacing
 * Kind: descriptive
 * Subsystem: Rendering / Frame control
 * Confidence: medium
 * Behavior: Track three frame rates. After warmup enable waiting if all exceed 25 and
 *   disable it if all fall below 24. The argument can force waiting.
 * Evidence: SYSTEM_EndFrame calls this before SYSTEM_SwapFrame. The rate uses 1000
 *   divided by the measured interval. A counter advance of one triggers a second call to
 *   func_090148.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x095068
 */
extern unsigned D_001A4890;
extern unsigned char D_001A488C;
extern int D_001A4894;
extern unsigned D_0026AF70[3];

extern float func_0900B8(void);
extern int func_196D18(float v);
extern void func_090148(void);
extern int func_090138(void);

void func_0949E0(int flag)
{
    float f;
    int ok;
    int ok2;
    unsigned i;
    unsigned j;
    unsigned *p;

    f = func_0900B8();
    if (f > 0.01f) {
        p = &D_0026AF70[D_001A4890 % 3];
        *p = func_196D18(1000.0f / f);
    } else
        D_0026AF70[D_001A4890 % 3] = 1000;
    if (D_001A4890 >= 4) {
        if (D_001A488C) {
            ok = 0;
            for (i = 0; i < 3; i++) {
                if (D_0026AF70[i] >= 24)
                    ok = 1;
            }
            if (!ok)
                D_001A488C = 0;
        } else {
            ok2 = 1;
            for (j = 0; j < 3; j++) {
                if (D_0026AF70[j] <= 25)
                    ok2 = 0;
            }
            if (ok2)
                D_001A488C = 1;
        }
    }
    D_001A4890++;
    if (flag)
        D_001A488C = 1;
    if (D_001A488C) {
        func_090148();
        if (func_090138() == D_001A4894 + 1)
            func_090148();
        D_001A4894 = func_090138();
    }
}
