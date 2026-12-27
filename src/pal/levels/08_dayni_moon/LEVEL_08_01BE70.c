/* RAC5 role
 * Symbol: func_01BE70
 * Name: AdvanceExitFade
 * Kind: descriptive
 * Subsystem: Front end
 * Confidence: medium
 * Behavior: Count down to a black fade and wait five ticks after it completes. Copy the
 *   pending state once and report completion.
 * Evidence: Mode 7 of func_0274F0 polls this result. func_0B08F8 sets slot 4 to opaque
 *   black with both times at 38 and func_0B0930 checks it. The destination is unknown.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x01BEC8
 */
typedef struct {
    int w_00;
    int w_04;
} Blk;

extern int D_00237FAC;
extern unsigned int D_00237F80;
extern int D_00237F84;
extern int D_00237F78;
extern unsigned char D_00237FB0;
typedef struct {
    char *p;
} Hold;

extern Hold D_0023CB2C;
extern Blk *D_00280628;
extern void func_08F380(int a, int b);
extern void func_0B08F8(int a, int b, int c, int d, int e, int f);
extern int func_0B0930(int a);

int func_01BE70(void)
{
    int flag;

    flag = 0;
    func_08F380(0x200, 0x168);
    D_00237FAC = D_00237FAC - 1;
    if (D_00237FAC < 0) {
        D_00237FAC = -1;
        flag = 1;
    }
    if (flag) {
        func_0B08F8(4, 0xFF000000, 0x26, 0x26, 2, 0);
    }
    switch (D_00237F80) {
    case 0:
        if (flag) {
            if (func_0B0930(4)) {
                D_00237F80 = 1;
                D_00237F84 = 5;
            }
        }
        break;
    case 1:
        D_00237F84 = D_00237F84 - 1;
        if (D_00237F84 == 0) {
            D_00237F80 = 2;
        }
        break;
    case 2:
        if (D_00237FB0 == 0) {
            D_00237FB0 = 1;
            D_00280628->w_04 = D_00237F78;
            D_0023CB2C.p[0x10513] = 0;
        }
        return 1;
    }
    return 0;
}
