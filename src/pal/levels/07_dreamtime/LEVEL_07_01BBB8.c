/* RAC5 role
 * Symbol: func_01BBB8
 * Name: AdvanceExitFade
 * Kind: descriptive
 * Subsystem: Front end
 * Confidence: medium
 * Behavior: Count down to a black fade and wait five ticks after it completes. Copy the
 *   pending state once and report completion.
 * Evidence: Mode 7 of func_027228 polls this result. func_0A8000 sets slot 4 to opaque
 *   black with both times at 38 and func_0A8038 checks it. The destination is unknown.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x01BC10
 */
typedef struct {
    int w_00;
    int w_04;
} Blk;

extern int D_0020372C;
extern unsigned int D_00203700;
extern int D_00203704;
extern int D_002036F8;
extern unsigned char D_00203730;
typedef struct {
    char *p;
} Hold;

extern Hold D_002082AC;
extern Blk *D_00246CA8;
extern void func_089400(int a, int b);
extern void func_0A8000(int a, int b, int c, int d, int e, int f);
extern int func_0A8038(int a);

int func_01BBB8(void)
{
    int flag;

    flag = 0;
    func_089400(0x200, 0x168);
    D_0020372C = D_0020372C - 1;
    if (D_0020372C < 0) {
        D_0020372C = -1;
        flag = 1;
    }
    if (flag) {
        func_0A8000(4, 0xFF000000, 0x26, 0x26, 2, 0);
    }
    switch (D_00203700) {
    case 0:
        if (flag) {
            if (func_0A8038(4)) {
                D_00203700 = 1;
                D_00203704 = 5;
            }
        }
        break;
    case 1:
        D_00203704 = D_00203704 - 1;
        if (D_00203704 == 0) {
            D_00203700 = 2;
        }
        break;
    case 2:
        if (D_00203730 == 0) {
            D_00203730 = 1;
            D_00246CA8->w_04 = D_002036F8;
            D_002082AC.p[0x10513] = 0;
        }
        return 1;
    }
    return 0;
}
