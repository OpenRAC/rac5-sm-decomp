/* RAC5 role
 * Symbol: func_07F0D8
 * Name: AdjustFramePacing
 * Kind: descriptive
 * Subsystem: Rendering / Frame control
 * Confidence: medium
 * Behavior: Track three frame rates. After warmup enable waiting if all exceed 25 and
 *   disable it if all fall below 24. The argument can force waiting.
 * Evidence: SYSTEM_EndFrame calls this before SYSTEM_SwapFrame. The rate uses 1000
 *   divided by the measured interval. A counter advance of one triggers a second call to
 *   func_07A840.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x07F6F0
 */
extern unsigned D_00106F70;
extern unsigned char D_00106F6C;
extern int D_00106F74;
extern unsigned D_0018E7B0[3];

extern float func_07A7B0(void);
extern int func_0F9448(float v);
extern void func_07A840(void);
extern int func_07A830(void);

void func_07F0D8(int flag)
{
    float f;
    int ok;
    int ok2;
    unsigned i;
    unsigned j;
    unsigned *p;

    f = func_07A7B0();
    if (f > 0.01f) {
        p = &D_0018E7B0[D_00106F70 % 3];
        *p = func_0F9448(1000.0f / f);
    } else
        D_0018E7B0[D_00106F70 % 3] = 1000;
    if (D_00106F70 >= 4) {
        if (D_00106F6C) {
            ok = 0;
            for (i = 0; i < 3; i++) {
                if (D_0018E7B0[i] >= 24)
                    ok = 1;
            }
            if (!ok)
                D_00106F6C = 0;
        } else {
            ok2 = 1;
            for (j = 0; j < 3; j++) {
                if (D_0018E7B0[j] <= 25)
                    ok2 = 0;
            }
            if (ok2)
                D_00106F6C = 1;
        }
    }
    D_00106F70++;
    if (flag)
        D_00106F6C = 1;
    if (D_00106F6C) {
        func_07A840();
        if (func_07A830() == D_00106F74 + 1)
            func_07A840();
        D_00106F74 = func_07A830();
    }
}
