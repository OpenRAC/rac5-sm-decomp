/* RAC5 role
 * Symbol: func_019868
 * Name: AdvanceExitFade
 * Kind: descriptive
 * Subsystem: Front end
 * Confidence: medium
 * Behavior: Count down to a black fade and wait five ticks after it completes. Copy the
 *   pending state once and report completion.
 * Evidence: Mode 7 of func_024338 polls this result. func_0949F8 sets slot 4 to opaque
 *   black with both times at 38 and func_094A30 checks it. The destination is unknown.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x019890
 */
typedef struct {
    int w_00;
    int w_04;
} Blk;

extern int D_0019C034;
extern unsigned int D_0019C008;
extern int D_0019C00C;
extern int D_0019C000;
extern unsigned char D_0019C038;
typedef struct {
    char *p;
} Hold;

extern Hold D_001A2C34;
extern Blk *D_001E0228;
extern void func_078D30(int a, int b);
extern void func_0949F8(int a, int b, int c, int d, int e, int f);
extern int func_094A30(int a);

int func_019868(void)
{
    int flag;

    flag = 0;
    func_078D30(0x200, 0x168);
    D_0019C034 = D_0019C034 - 1;
    if (D_0019C034 < 0) {
        D_0019C034 = -1;
        flag = 1;
    }
    if (flag) {
        func_0949F8(4, 0xFF000000, 0x26, 0x26, 2, 0);
    }
    switch (D_0019C008) {
    case 0:
        if (flag) {
            if (func_094A30(4)) {
                D_0019C008 = 1;
                D_0019C00C = 5;
            }
        }
        break;
    case 1:
        D_0019C00C = D_0019C00C - 1;
        if (D_0019C00C == 0) {
            D_0019C008 = 2;
        }
        break;
    case 2:
        if (D_0019C038 == 0) {
            D_0019C038 = 1;
            D_001E0228->w_04 = D_0019C000;
            D_001A2C34.p[0x10513] = 0;
        }
        return 1;
    }
    return 0;
}
