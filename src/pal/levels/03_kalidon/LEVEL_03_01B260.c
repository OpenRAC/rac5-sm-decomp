/* RAC5 role
 * Symbol: func_01B260
 * Name: AdvanceExitFade
 * Kind: descriptive
 * Subsystem: Front end
 * Confidence: medium
 * Behavior: Count down to a black fade and wait five ticks after it completes. Copy the
 *   pending state once and report completion.
 * Evidence: Mode 7 of func_026B40 polls this result. func_0A5D80 sets slot 4 to opaque
 *   black with both times at 38 and func_0A5DB8 checks it. The destination is unknown.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x01B2B8
 */
typedef struct {
    int w_00;
    int w_04;
} Blk;

extern int D_00207AAC;
extern unsigned int D_00207A80;
extern int D_00207A84;
extern int D_00207A78;
extern unsigned char D_00207AB0;
typedef struct {
    char *p;
} Hold;

extern Hold D_0020C62C;
extern Blk *D_0024C228;
extern void func_087188(int a, int b);
extern void func_0A5D80(int a, int b, int c, int d, int e, int f);
extern int func_0A5DB8(int a);

int func_01B260(void)
{
    int flag;

    flag = 0;
    func_087188(0x200, 0x168);
    D_00207AAC = D_00207AAC - 1;
    if (D_00207AAC < 0) {
        D_00207AAC = -1;
        flag = 1;
    }
    if (flag) {
        func_0A5D80(4, 0xFF000000, 0x26, 0x26, 2, 0);
    }
    switch (D_00207A80) {
    case 0:
        if (flag) {
            if (func_0A5DB8(4)) {
                D_00207A80 = 1;
                D_00207A84 = 5;
            }
        }
        break;
    case 1:
        D_00207A84 = D_00207A84 - 1;
        if (D_00207A84 == 0) {
            D_00207A80 = 2;
        }
        break;
    case 2:
        if (D_00207AB0 == 0) {
            D_00207AB0 = 1;
            D_0024C228->w_04 = D_00207A78;
            D_0020C62C.p[0x10513] = 0;
        }
        return 1;
    }
    return 0;
}
