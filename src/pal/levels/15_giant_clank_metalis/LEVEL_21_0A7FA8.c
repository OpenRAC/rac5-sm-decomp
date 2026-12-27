/* RAC5 role
 * Symbol: func_0A7FA8
 * Name: HandleSavePrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Checks card status before displaying message 0x1AA1 with choice 0x164B.
 *   Answer one can route through state 19 with a saved destination of 26, otherwise
 *   either answer leads to state 30.
 * Evidence: func_0F1AC0 checks for a busy card. D_00155830 selects the alternate route
 *   after func_0B7098 returns one.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x0A8C80
 */
extern unsigned char D_00155830;
extern int D_00155894;

extern int func_0F1AC0(int a);
extern int func_0F1CA8(int a);
extern void func_0F4590(void *o, int state);
extern void func_0F45A8(void *o, int state);
extern int func_0F1378(int id);
extern void func_0B7590(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0B75C8(int a);
extern int func_0B7098(void);
extern int func_0B70A8(void);
extern void func_0B7370(int a);

void func_0A7FA8(void *o)
{
    int a;
    int b;

    if (func_0F1AC0(1)) {
        func_0F4590(o, 0x1C);
        return;
    }
    if (func_0F1CA8(0)) {
        func_0F45A8(o, 0x1D);
        return;
    }
    a = func_0F1378(0x1AA1);
    b = func_0F1378(0x164B);
    func_0B7590(1, (const char *)a, (const char *)b, 0);
    func_0B75C8(0xA);
    a = func_0B7098();
    if (func_0B70A8() != 0) {
        switch (a) {
        case 1:
            func_0B7370(0);
            if (D_00155830 != 0) {
                D_00155894 = 0x1A;
                func_0F45A8(o, 0x13);
            } else {
                func_0F45A8(o, 0x1E);
            }
            break;
        case 2:
            func_0B7370(0);
            func_0F45A8(o, 0x1E);
            break;
        }
    }
}
