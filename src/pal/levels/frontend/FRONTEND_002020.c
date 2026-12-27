/* RAC5 role
 * Symbol: func_002020
 * Name: AdvanceExitFade
 * Kind: descriptive
 * Subsystem: Front end
 * Confidence: medium
 * Behavior: Count down to a black fade and wait five ticks after it completes. Copy the
 *   pending state once and report completion.
 * Evidence: Mode 7 of func_001878 polls this result. func_00AB70 sets slot 4 to opaque
 *   black with both times at 38 and func_00ABA8 checks it. The destination is unknown.
 * Scope: SCES_550.19, FRONTEND.REL + 0x002068
 */
typedef struct {
    int w_00;
    int w_04;
} Blk;

extern int D_00027E54;
extern unsigned int D_00027E38;
extern int D_00027E3C;
extern int D_00027E30;
extern unsigned char D_00027E58;
typedef struct {
    char *p;
} Hold;

extern Hold D_00027E9C;
extern Blk *D_0010BE50;
extern void func_004BA8(int a, int b);
extern void func_00AB70(int a, int b, int c, int d, int e, int f);
extern int func_00ABA8(int a);

int func_002020(void)
{
    int flag;

    flag = 0;
    func_004BA8(0x200, 0x168);
    D_00027E54 = D_00027E54 - 1;
    if (D_00027E54 < 0) {
        D_00027E54 = -1;
        flag = 1;
    }
    if (flag) {
        func_00AB70(4, 0xFF000000, 0x26, 0x26, 2, 0);
    }
    switch (D_00027E38) {
    case 0:
        if (flag) {
            if (func_00ABA8(4)) {
                D_00027E38 = 1;
                D_00027E3C = 5;
            }
        }
        break;
    case 1:
        D_00027E3C = D_00027E3C - 1;
        if (D_00027E3C == 0) {
            D_00027E38 = 2;
        }
        break;
    case 2:
        if (D_00027E58 == 0) {
            D_00027E58 = 1;
            D_0010BE50->w_04 = D_00027E30;
            D_00027E9C.p[0x10513] = 0;
        }
        return 1;
    }
    return 0;
}
