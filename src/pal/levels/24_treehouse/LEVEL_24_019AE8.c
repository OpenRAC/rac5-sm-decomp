/* RAC5 role
 * Symbol: func_019AE8
 * Name: AdvanceExitFade
 * Kind: descriptive
 * Subsystem: Front end
 * Confidence: medium
 * Behavior: Count down to a black fade and wait five ticks after it completes. Copy the
 *   pending state once and report completion.
 * Evidence: Mode 7 of func_024890 polls this result. func_09F878 sets slot 4 to opaque
 *   black with both times at 38 and func_09F8B0 checks it. The destination is unknown.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x019B40
 */
typedef struct {
    int w_00;
    int w_04;
} Blk;

extern int D_001C00AC;
extern unsigned int D_001C0080;
extern int D_001C0084;
extern int D_001C0078;
extern unsigned char D_001C00B0;
typedef struct {
    char *p;
} Hold;

extern Hold D_001C4C2C;
extern Blk *D_001FD2A8;
extern void func_0805D0(int a, int b);
extern void func_09F878(int a, int b, int c, int d, int e, int f);
extern int func_09F8B0(int a);

int func_019AE8(void)
{
    int flag;

    flag = 0;
    func_0805D0(0x200, 0x168);
    D_001C00AC = D_001C00AC - 1;
    if (D_001C00AC < 0) {
        D_001C00AC = -1;
        flag = 1;
    }
    if (flag) {
        func_09F878(4, 0xFF000000, 0x26, 0x26, 2, 0);
    }
    switch (D_001C0080) {
    case 0:
        if (flag) {
            if (func_09F8B0(4)) {
                D_001C0080 = 1;
                D_001C0084 = 5;
            }
        }
        break;
    case 1:
        D_001C0084 = D_001C0084 - 1;
        if (D_001C0084 == 0) {
            D_001C0080 = 2;
        }
        break;
    case 2:
        if (D_001C00B0 == 0) {
            D_001C00B0 = 1;
            D_001FD2A8->w_04 = D_001C0078;
            D_001C4C2C.p[0x10513] = 0;
        }
        return 1;
    }
    return 0;
}
