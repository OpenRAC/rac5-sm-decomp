/* RAC5 role
 * Symbol: func_0A78A0
 * Name: AdjustFramePacing
 * Kind: descriptive
 * Subsystem: Rendering / Frame control
 * Confidence: medium
 * Behavior: Track three frame rates. After warmup enable waiting if all exceed 25 and
 *   disable it if all fall below 24. The argument can force waiting.
 * Evidence: SYSTEM_EndFrame calls this before SYSTEM_SwapFrame. The rate uses 1000
 *   divided by the measured interval. A counter advance of one triggers a second call to
 *   func_0A2EE8.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0A7F78
 */
extern unsigned D_0020ABC0;
extern unsigned char D_0020ABBC;
extern int D_0020ABC4;
extern unsigned D_002C8D20[3];

extern float func_0A2DF0(void);
extern int func_1FF5F0(float v);
extern void func_0A2EE8(void);
extern int func_0A2ED8(void);

void func_0A78A0(int flag)
{
    float f;
    int ok;
    int ok2;
    unsigned i;
    unsigned j;
    unsigned *p;

    f = func_0A2DF0();
    if (f > 0.01f) {
        p = &D_002C8D20[D_0020ABC0 % 3];
        *p = func_1FF5F0(1000.0f / f);
    } else
        D_002C8D20[D_0020ABC0 % 3] = 1000;
    if (D_0020ABC0 >= 4) {
        if (D_0020ABBC) {
            ok = 0;
            for (i = 0; i < 3; i++) {
                if (D_002C8D20[i] >= 24)
                    ok = 1;
            }
            if (!ok)
                D_0020ABBC = 0;
        } else {
            ok2 = 1;
            for (j = 0; j < 3; j++) {
                if (D_002C8D20[j] <= 25)
                    ok2 = 0;
            }
            if (ok2)
                D_0020ABBC = 1;
        }
    }
    D_0020ABC0++;
    if (flag)
        D_0020ABBC = 1;
    if (D_0020ABBC) {
        func_0A2EE8();
        if (func_0A2ED8() == D_0020ABC4 + 1)
            func_0A2EE8();
        D_0020ABC4 = func_0A2ED8();
    }
}
