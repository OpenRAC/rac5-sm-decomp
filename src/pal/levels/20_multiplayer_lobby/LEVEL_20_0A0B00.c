/* RAC5 role
 * Symbol: func_0A0B00
 * Name: HandleSavePrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Checks card status before displaying message 0x1AA1 with choice 0x164B.
 *   Answer one can route through state 19 with a saved destination of 26, otherwise
 *   either answer leads to state 30.
 * Evidence: func_0E2860 checks for a busy card. D_00111308 selects the alternate route
 *   after func_0B0680 returns one.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A1788
 */
extern unsigned char D_00111308;
extern int D_0011136C;

extern int func_0E2860(int a);
extern int func_0E2A40(int a);
extern void func_0E4B80(void *o, int state);
extern void func_0E4B98(void *o, int state);
extern int func_0E2118(int id);
extern void func_0B0B78(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0B0BB0(int a);
extern int func_0B0680(void);
extern int func_0B0690(void);
extern void func_0B0958(int a);

void func_0A0B00(void *o)
{
    int a;
    int b;

    if (func_0E2860(1)) {
        func_0E4B80(o, 0x1C);
        return;
    }
    if (func_0E2A40(0)) {
        func_0E4B98(o, 0x1D);
        return;
    }
    a = func_0E2118(0x1AA1);
    b = func_0E2118(0x164B);
    func_0B0B78(1, (const char *)a, (const char *)b, 0);
    func_0B0BB0(0xA);
    a = func_0B0680();
    if (func_0B0690() != 0) {
        switch (a) {
        case 1:
            func_0B0958(0);
            if (D_00111308 != 0) {
                D_0011136C = 0x1A;
                func_0E4B98(o, 0x13);
            } else {
                func_0E4B98(o, 0x1E);
            }
            break;
        case 2:
            func_0B0958(0);
            func_0E4B98(o, 0x1E);
            break;
        }
    }
}
