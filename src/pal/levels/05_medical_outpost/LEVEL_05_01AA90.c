/* RAC5 role
 * Symbol: func_01AA90
 * Name: AdvanceExitFade
 * Kind: descriptive
 * Subsystem: Front end
 * Confidence: medium
 * Behavior: Count down to a black fade and wait five ticks after it completes. Copy the
 *   pending state once and report completion.
 * Evidence: Mode 7 of func_025B70 polls this result. func_0A45C0 sets slot 4 to opaque
 *   black with both times at 38 and func_0A45F8 checks it. The destination is unknown.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x01AAE8
 */
typedef struct {
    int w_00;
    int w_04;
} Blk;

extern int D_001DE7AC;
extern unsigned int D_001DE780;
extern int D_001DE784;
extern int D_001DE778;
extern unsigned char D_001DE7B0;
typedef struct {
    char *p;
} Hold;

extern Hold D_001E332C;
extern Blk *D_0021D0A8;
extern void func_084C88(int a, int b);
extern void func_0A45C0(int a, int b, int c, int d, int e, int f);
extern int func_0A45F8(int a);

int func_01AA90(void)
{
    int flag;

    flag = 0;
    func_084C88(0x200, 0x168);
    D_001DE7AC = D_001DE7AC - 1;
    if (D_001DE7AC < 0) {
        D_001DE7AC = -1;
        flag = 1;
    }
    if (flag) {
        func_0A45C0(4, 0xFF000000, 0x26, 0x26, 2, 0);
    }
    switch (D_001DE780) {
    case 0:
        if (flag) {
            if (func_0A45F8(4)) {
                D_001DE780 = 1;
                D_001DE784 = 5;
            }
        }
        break;
    case 1:
        D_001DE784 = D_001DE784 - 1;
        if (D_001DE784 == 0) {
            D_001DE780 = 2;
        }
        break;
    case 2:
        if (D_001DE7B0 == 0) {
            D_001DE7B0 = 1;
            D_0021D0A8->w_04 = D_001DE778;
            D_001E332C.p[0x10513] = 0;
        }
        return 1;
    }
    return 0;
}
