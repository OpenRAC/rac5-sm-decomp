/* RAC5 role
 * Symbol: func_0AAAB0
 * Name: AdjustFramePacing
 * Kind: descriptive
 * Subsystem: Rendering / Frame control
 * Confidence: medium
 * Behavior: Track three frame rates. After warmup enable waiting if all exceed 25 and
 *   disable it if all fall below 24. The argument can force waiting.
 * Evidence: SYSTEM_EndFrame calls this before SYSTEM_SwapFrame. The rate uses 1000
 *   divided by the measured interval. A counter advance of one triggers a second call to
 *   func_0A60F8.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0AB188
 */
extern unsigned D_0020FD80;
extern unsigned char D_0020FD7C;
extern int D_0020FD84;
extern unsigned D_002CDC20[3];

extern float func_0A6000(void);
extern int func_204438(float v);
extern void func_0A60F8(void);
extern int func_0A60E8(void);

void func_0AAAB0(int flag)
{
    float f;
    int ok;
    int ok2;
    unsigned i;
    unsigned j;
    unsigned *p;

    f = func_0A6000();
    if (f > 0.01f) {
        p = &D_002CDC20[D_0020FD80 % 3];
        *p = func_204438(1000.0f / f);
    } else
        D_002CDC20[D_0020FD80 % 3] = 1000;
    if (D_0020FD80 >= 4) {
        if (D_0020FD7C) {
            ok = 0;
            for (i = 0; i < 3; i++) {
                if (D_002CDC20[i] >= 24)
                    ok = 1;
            }
            if (!ok)
                D_0020FD7C = 0;
        } else {
            ok2 = 1;
            for (j = 0; j < 3; j++) {
                if (D_002CDC20[j] <= 25)
                    ok2 = 0;
            }
            if (ok2)
                D_0020FD7C = 1;
        }
    }
    D_0020FD80++;
    if (flag)
        D_0020FD7C = 1;
    if (D_0020FD7C) {
        func_0A60F8();
        if (func_0A60E8() == D_0020FD84 + 1)
            func_0A60F8();
        D_0020FD84 = func_0A60E8();
    }
}
