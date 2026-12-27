/* RAC5 role
 * Symbol: func_01BE58
 * Name: AdvanceExitFade
 * Kind: descriptive
 * Subsystem: Front end
 * Confidence: medium
 * Behavior: Count down to a black fade and wait five ticks after it completes. Copy the
 *   pending state once and report completion.
 * Evidence: Mode 7 of func_027538 polls this result. func_0AC910 sets slot 4 to opaque
 *   black with both times at 38 and func_0AC948 checks it. The destination is unknown.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x01BEB0
 */
typedef struct {
    int w_00;
    int w_04;
} Blk;

extern int D_002040AC;
extern unsigned int D_00204080;
extern int D_00204084;
extern int D_00204078;
extern unsigned char D_002040B0;
typedef struct {
    char *p;
} Hold;

extern Hold D_00208C2C;
extern Blk *D_002488A8;
extern void func_08DC60(int a, int b);
extern void func_0AC910(int a, int b, int c, int d, int e, int f);
extern int func_0AC948(int a);

int func_01BE58(void)
{
    int flag;

    flag = 0;
    func_08DC60(0x200, 0x168);
    D_002040AC = D_002040AC - 1;
    if (D_002040AC < 0) {
        D_002040AC = -1;
        flag = 1;
    }
    if (flag) {
        func_0AC910(4, 0xFF000000, 0x26, 0x26, 2, 0);
    }
    switch (D_00204080) {
    case 0:
        if (flag) {
            if (func_0AC948(4)) {
                D_00204080 = 1;
                D_00204084 = 5;
            }
        }
        break;
    case 1:
        D_00204084 = D_00204084 - 1;
        if (D_00204084 == 0) {
            D_00204080 = 2;
        }
        break;
    case 2:
        if (D_002040B0 == 0) {
            D_002040B0 = 1;
            D_002488A8->w_04 = D_00204078;
            D_00208C2C.p[0x10513] = 0;
        }
        return 1;
    }
    return 0;
}
