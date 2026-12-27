/* RAC5 role
 * Symbol: func_01B240
 * Name: DispatchFrontendState
 * Kind: descriptive
 * Subsystem: Frontend
 * Confidence: medium
 * Behavior: Dispatches the current menu state and calls func_00BC88
 *   afterward. State 4 and its nested equivalent use the same handler.
 * Evidence: The switch reads D_00030574 and checks D_00030580 in state 5. The
 *   state labels are unknown.
 * Scope: SCES_550.19, FRONTEND.REL + 0x01C390
 */

extern int D_00030574;
extern int D_00030580;
extern char D_000309F0[];

extern void func_PAL_FE_0158C0(void);
extern void func_016200(void);
extern int func_001B20(int a);
extern void func_01B158(void);
extern void func_012A18(void *p);
extern void func_00BC88(void);
extern void func_00E4A8(int a, int b, int c, int d, unsigned int e);

void func_01B240(void)
{
    unsigned int v;

    switch (D_00030574) {
    case 47:
        func_016200();
        break;
    case 4:
        func_PAL_FE_0158C0();
        break;
    case 5:
        v = D_00030580;
        if (v == 4) {
            func_PAL_FE_0158C0();
        } else {
            if (v < 4) {
                v = 0;
            } else if (v >= 0xD) {
                v = 0;
            } else if (v >= 0xB) {
                func_01B158();
                func_012A18(D_000309F0);
                break;
            } else {
                v = 0;
            }
            func_00E4A8(v, 0, 0x1E0, 0x110, 0xFF000000);
        }
        break;
    case 11:
    case 12:
    case 30:
        if (func_001B20(7) == 0) {
            func_01B158();
            func_012A18(D_000309F0);
        }
        break;
    case 22:
    case 28:
    case 34:
    case 35:
    case 36:
        func_01B158();
        func_012A18(D_000309F0);
        break;
    case 1:
    default:
        break;
    }
    func_00BC88();
}
