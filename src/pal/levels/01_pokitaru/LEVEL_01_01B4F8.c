/* RAC5 role
 * Symbol: func_01B4F8
 * Name: AdvanceExitFade
 * Kind: descriptive
 * Subsystem: Front end
 * Confidence: medium
 * Behavior: Count down to a black fade and wait five ticks after it completes. Copy the
 *   pending state once and report completion.
 * Evidence: Mode 7 of func_026C60 polls this result. func_0A6000 sets slot 4 to opaque
 *   black with both times at 38 and func_0A6038 checks it. The destination is unknown.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x01B550
 */
typedef struct {
    int w_00;
    int w_04;
} Blk;

extern int D_001EF42C;
extern unsigned int D_001EF400;
extern int D_001EF404;
extern int D_001EF3F8;
extern unsigned char D_001EF430;
typedef struct {
    char *p;
} Hold;

extern Hold D_001F3FAC;
extern Blk *D_002313A8;
extern void func_087330(int a, int b);
extern void func_0A6000(int a, int b, int c, int d, int e, int f);
extern int func_0A6038(int a);

int func_01B4F8(void)
{
    int flag;

    flag = 0;
    func_087330(0x200, 0x168);
    D_001EF42C = D_001EF42C - 1;
    if (D_001EF42C < 0) {
        D_001EF42C = -1;
        flag = 1;
    }
    if (flag) {
        func_0A6000(4, 0xFF000000, 0x26, 0x26, 2, 0);
    }
    switch (D_001EF400) {
    case 0:
        if (flag) {
            if (func_0A6038(4)) {
                D_001EF400 = 1;
                D_001EF404 = 5;
            }
        }
        break;
    case 1:
        D_001EF404 = D_001EF404 - 1;
        if (D_001EF404 == 0) {
            D_001EF400 = 2;
        }
        break;
    case 2:
        if (D_001EF430 == 0) {
            D_001EF430 = 1;
            D_002313A8->w_04 = D_001EF3F8;
            D_001F3FAC.p[0x10513] = 0;
        }
        return 1;
    }
    return 0;
}
