/* RAC5 role
 * Symbol: func_019CF8
 * Name: AdvanceExitFade
 * Kind: descriptive
 * Subsystem: Front end
 * Confidence: medium
 * Behavior: Count down to a black fade and wait five ticks after it completes. Copy the
 *   pending state once and report completion.
 * Evidence: Mode 7 of func_0252E0 polls this result. func_0A07D0 sets slot 4 to opaque
 *   black with both times at 38 and func_0A0808 checks it. The destination is unknown.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x019D50
 */
typedef struct {
    int w_00;
    int w_04;
} Blk;

extern int D_001DE32C;
extern unsigned int D_001DE300;
extern int D_001DE304;
extern int D_001DE2F8;
extern unsigned char D_001DE330;
typedef struct {
    char *p;
} Hold;

extern Hold D_001E2EAC;
extern Blk *D_0021E128;
extern void func_0801A8(int a, int b);
extern void func_0A07D0(int a, int b, int c, int d, int e, int f);
extern int func_0A0808(int a);

int func_019CF8(void)
{
    int flag;

    flag = 0;
    func_0801A8(0x200, 0x168);
    D_001DE32C = D_001DE32C - 1;
    if (D_001DE32C < 0) {
        D_001DE32C = -1;
        flag = 1;
    }
    if (flag) {
        func_0A07D0(4, 0xFF000000, 0x26, 0x26, 2, 0);
    }
    switch (D_001DE300) {
    case 0:
        if (flag) {
            if (func_0A0808(4)) {
                D_001DE300 = 1;
                D_001DE304 = 5;
            }
        }
        break;
    case 1:
        D_001DE304 = D_001DE304 - 1;
        if (D_001DE304 == 0) {
            D_001DE300 = 2;
        }
        break;
    case 2:
        if (D_001DE330 == 0) {
            D_001DE330 = 1;
            D_0021E128->w_04 = D_001DE2F8;
            D_001E2EAC.p[0x10513] = 0;
        }
        return 1;
    }
    return 0;
}
