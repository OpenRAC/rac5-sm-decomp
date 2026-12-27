/* RAC5 role
 * Symbol: func_01A8E8
 * Name: AdvanceExitFade
 * Kind: descriptive
 * Subsystem: Front end
 * Confidence: medium
 * Behavior: Count down to a black fade and wait five ticks after it completes. Copy the
 *   pending state once and report completion.
 * Evidence: Mode 7 of func_025ED0 polls this result. func_0A32B0 sets slot 4 to opaque
 *   black with both times at 38 and func_0A32E8 checks it. The destination is unknown.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x01A940
 */
typedef struct {
    int w_00;
    int w_04;
} Blk;

extern int D_001D922C;
extern unsigned int D_001D9200;
extern int D_001D9204;
extern int D_001D91F8;
extern unsigned char D_001D9230;
typedef struct {
    char *p;
} Hold;

extern Hold D_001DDDAC;
extern Blk *D_00218B28;
extern void func_083CE8(int a, int b);
extern void func_0A32B0(int a, int b, int c, int d, int e, int f);
extern int func_0A32E8(int a);

int func_01A8E8(void)
{
    int flag;

    flag = 0;
    func_083CE8(0x200, 0x168);
    D_001D922C = D_001D922C - 1;
    if (D_001D922C < 0) {
        D_001D922C = -1;
        flag = 1;
    }
    if (flag) {
        func_0A32B0(4, 0xFF000000, 0x26, 0x26, 2, 0);
    }
    switch (D_001D9200) {
    case 0:
        if (flag) {
            if (func_0A32E8(4)) {
                D_001D9200 = 1;
                D_001D9204 = 5;
            }
        }
        break;
    case 1:
        D_001D9204 = D_001D9204 - 1;
        if (D_001D9204 == 0) {
            D_001D9200 = 2;
        }
        break;
    case 2:
        if (D_001D9230 == 0) {
            D_001D9230 = 1;
            D_00218B28->w_04 = D_001D91F8;
            D_001DDDAC.p[0x10513] = 0;
        }
        return 1;
    }
    return 0;
}
